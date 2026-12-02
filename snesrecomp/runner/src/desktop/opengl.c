/*
 * opengl.c â€” the shared desktop OpenGL presenter.
 *
 * util.h has declared `OpenGLRenderer_Create(struct RendererFuncs *)` for a
 * long time, and mmx23_host_main.inc calls it, but the framework shipped no
 * implementation: every port carried its own copy. Seven of them did, at
 * ~225 lines each, differing only in the name of a per-game viewport helper.
 *
 * That is the shape a shared fix cannot reach, and the cost was already on
 * the board: one port's copy computed
 *
 *     int viewport_y = (viewport_height - viewport_height) >> 1;
 *
 * which is zero for every window size, so its picture never centred
 * vertically. Six other copies had the line right. Nothing could tell them
 * apart because nothing compared them.
 *
 * Presentation policy comes from the framework's own config (`display_aspect`,
 * `ignore_aspect_ratio`, `linear_filtering`, `shader`) via
 * SnesDisplayAspect_ComputeViewport, which already handles all three pixel
 * aspects, integer scaling and seam suppression â€” the per-game helpers this
 * replaces mostly hardcoded 7:6.
 *
 * Vendored originally from snesrev/smw's src/opengl.c (MIT, (c) 2023 snesrev,
 * (c) 2021 elzo_d); see THIRD_PARTY_ATTRIBUTION.md.
 */

#include "gl_core_3_1.h"
#include "sdl_compat.h"

#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "types.h"
#include "util.h"
#include "glsl_shader.h"
#if SNESRECOMP_TOUCH_PAD
#include "touch_pad.h"
#endif
#include "config.h"
#include "display_aspect.h"
#include "present_filter.h"
#include "hd_gpu.h"
#include "headless_capture.h"
#include "host_report.h"
#include "present_shader.h"
#include "snes_overlay_draw.h"
#if SNESRECOMP_SDL3
#define DeleteGlContext SDL_GL_DestroyContext
#else
#define DeleteGlContext SDL_GL_DeleteContext
#endif

#define CODE(...) #__VA_ARGS__

static SDL_Window *g_window;
static uint8 *g_screen_buffer;
static size_t g_screen_buffer_size;
static uint8 *g_capture_pixels;
static size_t g_capture_pixels_size;
static uint32_t g_capture_frame;
static int g_draw_width, g_draw_height;
static int g_horizontal_scale = 1;
void snesrecomp_opengl_set_horizontal_scale(int scale) {
  g_horizontal_scale = scale == 2 ? 2 : 1;
}
static unsigned int g_program, g_flash_program, g_VAO;
/* PresentFilter programs (0 if they failed to build: plain program). */
static unsigned int g_sharp_program, g_smooth_program, g_soft_program;
static unsigned int g_layer_texture;   /* the frame layer, see DrawFrameLayer */
static int g_layer_tw, g_layer_th;
static int FrameLayerUsable(void);

/* Sharp: solid SNES pixels at any scale. Sample at the texel centre except
 * within one output pixel of a texel edge, where bilinear filtering blends
 * the two texels across exactly that pixel (needs GL_LINEAR). */
static const char *kSharpFs =
    "precision highp float;\n"
    "out vec4 FragColor;\n"
    "in vec2 TexCoord;\n"
    "uniform sampler2D texture1;\n"
    "uniform vec2 uSrc;\n"
    "void main(void) {\n"
    "  vec2 px = TexCoord * uSrc;\n"
    "  vec2 seam = floor(px + 0.5);\n"
    "  vec2 d = max(fwidth(px), vec2(1e-5));\n"
    "  px = seam + clamp((px - seam) / d, -0.5, 0.5);\n"
    "  FragColor = texture(texture1, px / uSrc).SWZ;\n"
    "}\n";

/* Soft: bicubic over the 4x4 texels around each output pixel, with the
 * Mitchell-Netravali kernel (B = C = 1/3), whose weights sum to one: soft
 * without bilinear's blur or ringing on hard pixel edges. Needs GL_NEAREST
 * (texelFetch). Written for this project, not taken from a GPL shader. */
static const char *kSoftFs =
    "precision highp float;\n"
    "out vec4 FragColor;\n"
    "in vec2 TexCoord;\n"
    "uniform sampler2D texture1;\n"
    "uniform vec2 uSrc;\n"
    "float W(float x) {\n"
    "  x = abs(x);\n"
    "  if (x < 1.0) return (7.0 * x * x * x - 12.0 * x * x + 16.0 / 3.0) / 6.0;\n"
    "  if (x < 2.0) return (-7.0 / 3.0 * x * x * x + 12.0 * x * x - 20.0 * x + 32.0 / 3.0) / 6.0;\n"
    "  return 0.0;\n"
    "}\n"
    "void main(void) {\n"
    "  vec2 px = TexCoord * uSrc - 0.5;\n"
    "  ivec2 b = ivec2(floor(px));\n"
    "  vec2 f = px - floor(px);\n"
    "  ivec2 hi = ivec2(uSrc) - 1;\n"
    "  vec4 sum = vec4(0.0);\n"
    "  for (int j = -1; j <= 2; j++) {\n"
    "    float wy = W(float(j) - f.y);\n"
    "    for (int i = -1; i <= 2; i++)\n"
    "      sum += W(float(i) - f.x) * wy * texelFetch(texture1, clamp(b + ivec2(i, j), ivec2(0), hi), 0).SWZ;\n"
    "  }\n"
    "  FragColor = clamp(sum, 0.0, 1.0);\n"
    "}\n";

/* Smooth: xBR level 2 (after Hyllian's xBR), one pass at any scale. Each
 * output pixel looks at the quadrant of its SNES pixel it falls in; the
 * neighbourhood is mirrored so that quadrant is always the bottom-right
 * one, and the bottom-right corner rule decides whether an edge (45, 30 or
 * 60 degrees) crosses it. Edges are antialiased over one output pixel.
 * Needs GL_NEAREST (texelFetch). */
static const char *kSmoothFs =
    "precision highp float;\n"
    "out vec4 FragColor;\n"
    "in vec2 TexCoord;\n"
    "uniform sampler2D texture1;\n"
    "uniform vec2 uSrc;\n"
    "ivec2 gC, gS;\n"
    "vec3 P(int x, int y) {\n"
    "  ivec2 p = clamp(gC + ivec2(x, y) * gS, ivec2(0), ivec2(uSrc) - 1);\n"
    "  return texelFetch(texture1, p, 0).SWZ.rgb;\n"
    "}\n"
    "float df(vec3 a, vec3 b) {\n"   /* luma difference, x48 as in xBR */
    "  return abs(dot(a - b, vec3(14.352, 28.176, 5.472)));\n"
    "}\n"
    "bool eq(vec3 a, vec3 b) { return df(a, b) < 15.0; }\n"
    "bool ne(vec3 a, vec3 b) { return any(greaterThan(abs(a - b), vec3(1.0 / 512.0))); }\n"
    "void main(void) {\n"
    "  vec2 px = TexCoord * uSrc;\n"
    "  gC = ivec2(floor(px));\n"
    "  vec2 fp = fract(px);\n"
    "  gS = ivec2(fp.x < 0.5 ? -1 : 1, fp.y < 0.5 ? -1 : 1);\n"
    "  vec2 f = vec2(gS.x > 0 ? fp.x : 1.0 - fp.x, gS.y > 0 ? fp.y : 1.0 - fp.y);\n"
    "  vec3 E = P(0, 0), B = P(0, -1), D = P(-1, 0), F = P(1, 0), H = P(0, 1);\n"
    "  vec3 C = P(1, -1), G = P(-1, 1), I = P(1, 1);\n"
    "  vec3 F4 = P(2, 0), I4 = P(2, 1), H5 = P(0, 2), I5 = P(1, 2);\n"
    "  float e = df(E, C) + df(E, G) + df(I, H5) + df(I, F4) + 4.0 * df(H, F);\n"
    "  float i = df(H, D) + df(H, I5) + df(F, I4) + df(F, B) + 4.0 * df(E, I);\n"
    "  bool rst = ne(E, F) && ne(E, H) &&\n"
    "             ((!eq(F, B) && !eq(H, D)) || (eq(E, I) && !eq(F, I4) && !eq(H, I5)) ||\n"
    "              eq(E, G) || eq(E, C));\n"
    "  bool edr = e < i && rst;\n"
    "  bool edrL = edr && 2.0 * df(F, G) <= df(H, C) && ne(E, G) && ne(D, G);\n"
    "  bool edrU = edr && df(F, G) >= 2.0 * df(H, C) && ne(E, C) && ne(B, C);\n"
    "  vec3 nc = df(E, F) <= df(E, H) ? F : H;\n"
    "  float aa = max(max(fwidth(px.x), fwidth(px.y)), 1e-4);\n"
    "  float w = 0.0;\n"
    "  if (edr)  w = smoothstep(1.5 - aa, 1.5 + aa, f.x + f.y);\n"
    "  if (edrL) w = max(w, smoothstep(1.0 - aa, 1.0 + aa, f.y + 0.5 * f.x));\n"
    "  if (edrU) w = max(w, smoothstep(1.0 - aa, 1.0 + aa, f.x + 0.5 * f.y));\n"
    "  FragColor = vec4(mix(E, nc, w), 1.0);\n"
    "}\n";

/* Builds vs + one of the filter fragment shaders; 0 on failure. */
static unsigned int BuildFilterProgram(unsigned int vs, const char *head, const char *body) {
  unsigned int fs = glCreateShader(GL_FRAGMENT_SHADER);
  const GLchar *code[2] = {head, body};
  glShaderSource(fs, 2, code, NULL);
  glCompileShader(fs);
  int ok = 0;
  char log[1024];
  glGetShaderiv(fs, GL_COMPILE_STATUS, &ok);
  if (!ok) {
    glGetShaderInfoLog(fs, sizeof(log), NULL, log);
    fprintf(stderr, "[gl] scaling filter shader: %s\n", log);
    glDeleteShader(fs);
    return 0;
  }
  unsigned int prog = glCreateProgram();
  glAttachShader(prog, vs);
  glAttachShader(prog, fs);
  glLinkProgram(prog);
  glDeleteShader(fs);
  glGetProgramiv(prog, GL_LINK_STATUS, &ok);
  if (!ok) {
    glGetProgramInfoLog(prog, sizeof(log), NULL, log);
    fprintf(stderr, "[gl] scaling filter program: %s\n", log);
    glDeleteProgram(prog);
    return 0;
  }
  return prog;
}
static GlTextureWithSize g_texture;
static GlslShader *g_glsl_shader;
static SnesHdGpu *g_hd_gpu;
static bool g_hd_tried;
static const SnesHdFrame *g_hd_frame;
static const uint32_t *g_hd_overlay;
static size_t g_hd_overlay_pitch;
static bool g_hd_refused;   /* a published frame the GPU presenter could not draw */
bool snesrecomp_opengl_hd_refused(void) { return g_hd_refused; }
void snesrecomp_opengl_set_hd(const SnesHdFrame *frame,
                            const uint32_t *overlay, size_t pitch) {
  g_hd_frame = frame; g_hd_overlay = overlay; g_hd_overlay_pitch = pitch;
}
static bool g_want_screenshot;
static double g_screenshot_flash_start_time = -1.0;
static const double kScreenshotFlashSeconds = 0.15;

void snesrecomp_opengl_capture_frame(uint32_t frame) {
  g_capture_frame = frame;
}

extern void MkDir(const char *s);

/* SNESRECOMP_GL_SCREENSHOT=<path.ppm> [SNESRECOMP_GL_SCREENSHOT_FRAME=<n>]:
 * the presented picture as the GPU drew it, for headless
 * checks with SDL_VIDEODRIVER=offscreen. */
extern int snes_frame_counter;
/* SNESRECOMP_GL_SCREENSHOT_TRIGGER=<file>: whenever <file> exists, the next
 * present is saved to the path written inside it and the file is removed. */
static void MaybeGpuScreenshot(int w, int h) {
  static int done;
  char trig_path[1024];
  const char *path = NULL;
  const char *trig = getenv("SNESRECOMP_GL_SCREENSHOT_TRIGGER");
  if (trig && *trig) {
    FILE *t = fopen(trig, "rb");
    if (!t) return;
    size_t n = fread(trig_path, 1, sizeof(trig_path) - 1, t);
    fclose(t);
    remove(trig);
    while (n && (trig_path[n - 1] == '\n' || trig_path[n - 1] == '\r' || trig_path[n - 1] == ' ')) n--;
    trig_path[n] = 0;
    path = trig_path;
  } else {
    if (done) return;
    path = getenv("SNESRECOMP_GL_SCREENSHOT");
    if (!path || !*path) { done = 1; return; }
    const char *fr = getenv("SNESRECOMP_GL_SCREENSHOT_FRAME");
    if (fr && snes_frame_counter < atoi(fr)) return;
    done = 1;
  }
  uint8 *px = (uint8 *)malloc((size_t)w * h * 4);
  if (!px) return;
  glPixelStorei(GL_PACK_ALIGNMENT, 4);
  glReadPixels(0, 0, w, h, GL_RGBA, GL_UNSIGNED_BYTE, px);   /* valid in GL and GLES */
  for (size_t i = 0, n = (size_t)w * h; i < n; i++) {
    px[i * 3] = px[i * 4]; px[i * 3 + 1] = px[i * 4 + 1]; px[i * 3 + 2] = px[i * 4 + 2];
  }
  FILE *f = fopen(path, "wb");
  if (f) {
    fprintf(f, "P6\n%d %d\n255\n", w, h);
    for (int y = h - 1; y >= 0; y--)
      fwrite(px + (size_t)y * w * 3, 1, (size_t)w * 3, f);
    fclose(f);
    fprintf(stderr, "[gl] screenshot %dx%d -> %s (frame %d)\n", w, h, path, snes_frame_counter);
  }
  free(px);
}

/* -1 = decide from config at init. A host that paces presentation itself
 * (an FPS cap, a simulation/presentation split) sets 0 so the swap does not
 * also block; one that wants the driver to pace it sets 1. */
/* -1 is a legal interval (adaptive), so "did the host say anything?" needs
 * its own flag rather than a sentinel value. */
static int g_vsync_override;
static bool g_vsync_set;
static void (*g_compute_viewport)(int, int, int, int, SnesDisplayViewport *);

void snesrecomp_opengl_set_viewport(void (*compute)(int, int, int, int,
                                                   SnesDisplayViewport *)) {
  g_compute_viewport = compute;
}

/* interval: 0 immediate, 1 wait for the panel, -1 late-swap-tearing
 * ("Adaptive"). Stored as-is; OpenGLRenderer_Init applies it. */
void snesrecomp_opengl_set_vsync(int interval) {
  g_vsync_override = interval;
  g_vsync_set = true;
}

static void GL_APIENTRY MessageCallback(GLenum source,
                GLenum type,
                GLuint id,
                GLenum severity,
                GLsizei length,
                const GLchar *message,
                const void *userParam) {
  (void)source; (void)id; (void)length; (void)userParam;
  if (type == GL_DEBUG_TYPE_OTHER)
    return;

  fprintf(stderr, "GL CALLBACK: %s type = 0x%x, severity = 0x%x, message = %s\n",
          (type == GL_DEBUG_TYPE_ERROR ? "** GL ERROR **" : ""),
          type, severity, message);
  if (type == GL_DEBUG_TYPE_ERROR)
    Die("OpenGL error!\n");
}

/* GLES 3.0 mode: no BGRA upload or readback, no debug output, shader
 * presets off; the built-in shaders get an ES header and swizzle the ARGB
 * frame themselves. */
static bool g_gles;
#ifndef GL_TEXTURE_SWIZZLE_R
#define GL_TEXTURE_SWIZZLE_R 0x8E42
#define GL_TEXTURE_SWIZZLE_G 0x8E43
#define GL_TEXTURE_SWIZZLE_B 0x8E44
#define GL_TEXTURE_SWIZZLE_A 0x8E45
#endif
/* The frame texture as every shader expects it: RGB in order and opaque.
 * GLES uploads the ARGB words as RGBA bytes, so red and blue come in
 * swapped; and the frame's alpha byte is 0 on every platform. Set on each
 * upload because a preset with frame history swaps textures around. */
static void SetFrameSwizzle(void) {
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_SWIZZLE_R, g_gles ? GL_BLUE : GL_RED);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_SWIZZLE_G, GL_GREEN);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_SWIZZLE_B, g_gles ? GL_RED : GL_BLUE);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_SWIZZLE_A, GL_ONE);
}

static GLenum UploadFormat(void) { return g_gles ? GL_RGBA : GL_BGRA; }
static GLenum UploadType(void) { return g_gles ? GL_UNSIGNED_BYTE : GL_UNSIGNED_INT_8_8_8_8_REV; }

static SDL_GLContext g_context;
/* The shader path that is loaded (or that failed to load), so Reconfigure
 * reloads only when the setting actually changed. */
static char g_shader_path[1024];
static bool g_shader_resolved;

static void ApplySwapInterval(void) {
  int interval = g_vsync_set ? g_vsync_override
                             : (g_config.disable_frame_delay ? 0 : 1);
  /* Not every driver has EXT_swap_control_tear; fall back to an ordinary
   * wait rather than to immediate, which is what the player did not ask
   * for. SDL2 returns 0 on success, SDL3 returns true. */
#if SNESRECOMP_SDL3
  bool ok = SDL_GL_SetSwapInterval(interval);
#else
  bool ok = SDL_GL_SetSwapInterval(interval) == 0;
#endif
  if (!ok && interval < 0) SDL_GL_SetSwapInterval(1);
}

static void LogGlContext(SDL_Window *window) {
  const char *vendor = (const char *)glGetString(GL_VENDOR);
  const char *renderer = (const char *)glGetString(GL_RENDERER);
  const char *version = (const char *)glGetString(GL_VERSION);
  int interval = 0;
#if SNESRECOMP_SDL3
  const char *query = SDL_GL_GetSwapInterval(&interval) ? "ok" : "failed";
#else
  interval = SDL_GL_GetSwapInterval();
  const char *query = "sdl2-value";
#endif
#if SNESRECOMP_SDL3
  SDL_DisplayID display = SDL_GetDisplayForWindow(window);
  const SDL_DisplayMode *mode = SDL_GetCurrentDisplayMode(display);
#else
  int display = SDL_GetWindowDisplayIndex(window);
  SDL_DisplayMode current_mode;
  const SDL_DisplayMode *mode = SDL_GetCurrentDisplayMode(display, &current_mode) == 0
      ? &current_mode : NULL;
#endif
  const char *display_name = SDL_GetDisplayName(display);
  host_report_breadcrumb("video GL display: %s width=%d height=%d refresh_hz=%.3f",
      display_name ? display_name : "<unavailable>", mode ? mode->w : 0,
      mode ? mode->h : 0, mode ? (double)mode->refresh_rate : 0.0);
  unsigned long long flags = (unsigned long long)SDL_GetWindowFlags(window);
  host_report_breadcrumb("video GL vendor: %s", vendor ? vendor : "<unavailable>");
  host_report_breadcrumb("video GL renderer: %s", renderer ? renderer : "<unavailable>");
  host_report_breadcrumb("video GL version: %s", version ? version : "<unavailable>");
  host_report_breadcrumb("video GL window: swap_interval=%d swap_query=%s "
      "window_flags=0x%llx visible=%u minimized=%u focused=%u",
      interval, query, flags,
      (flags & SDL_WINDOW_HIDDEN) ? 0u : 1u,
      (flags & SDL_WINDOW_MINIMIZED) ? 1u : 0u,
      (flags & SDL_WINDOW_INPUT_FOCUS) ? 1u : 0u);
}

static void LoadShaderFromConfig(void) {
  const char *want = g_config.shader ? g_config.shader : "";
  if (g_shader_resolved && strcmp(want, g_shader_path) == 0)
    return;
  if (g_glsl_shader) {
    GlslShader_Destroy(g_glsl_shader);
    g_glsl_shader = NULL;
  }
  snprintf(g_shader_path, sizeof(g_shader_path), "%s", want);
  g_shader_resolved = true;
  if (want[0])
    g_glsl_shader = GlslShader_CreateFromFile(want);
}

static bool OpenGLRenderer_Init(SDL_Window *window) {
  g_window = window;
  if (!g_gles) {
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 4);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 0);
  }
  g_context = SDL_GL_CreateContext(window);
  if (!g_context && !g_gles) {
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 3);
    g_context = SDL_GL_CreateContext(window);
  }
  if (!g_context) return false;

  ApplySwapInterval();
  ogl_LoadFunctions();

  fprintf(stderr, "[gl] context: %s (%s)\n", (const char *)glGetString(GL_VERSION),
          (const char *)glGetString(GL_RENDERER));
  if (!g_gles && !ogl_IsVersionGEQ(3, 3)) {
    DeleteGlContext(g_context); g_context = NULL;
    return false;
  }
  LogGlContext(window);

  if (kDebugFlag && !g_gles) {
    glEnable(GL_DEBUG_OUTPUT);
    glEnable(GL_DEBUG_OUTPUT_SYNCHRONOUS);
    glDebugMessageCallback(MessageCallback, 0);
  }

  glGenTextures(1, &g_texture.gl_texture);

  static const float kVertices[] = {
    // positions          // texture coords
    -1.0f,  1.0f, 0.0f,   0.0f, 0.0f, // top left
    -1.0f, -1.0f, 0.0f,   0.0f, 1.0f, // bottom left
     1.0f,  1.0f, 0.0f,   1.0f, 0.0f, // top right
     1.0f, -1.0f, 0.0f,   1.0f, 1.0f, // bottom right
  };

  // create a vertex buffer object
  unsigned int vbo;
  glGenBuffers(1, &vbo);

  // vertex array object
  glGenVertexArrays(1, &g_VAO);
  // 1. bind Vertex Array Object
  glBindVertexArray(g_VAO);
  // 2. copy our vertices array in a buffer for OpenGL to use
  glBindBuffer(GL_ARRAY_BUFFER, vbo);
  glBufferData(GL_ARRAY_BUFFER, sizeof(kVertices), kVertices, GL_STATIC_DRAW);
  // position attribute
  glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void *)0);
  glEnableVertexAttribArray(0);
  // texture coord attribute
  glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void *)(3 * sizeof(float)));
  glEnableVertexAttribArray(1);

  // vertex shader
  const GLchar *vs_code_body = CODE(
  layout(location = 0) in vec3 aPos;
  layout(location = 1) in vec2 aTexCoord;
  out vec2 TexCoord;
  void main(void) {
    gl_Position = vec4(aPos, 1.0);
    TexCoord = vec2(aTexCoord.x, aTexCoord.y);
  }
);

  const GLchar *head = g_gles ? "#version 300 es\nprecision mediump float;\nprecision highp int;\n#define SWZ rgba\n"
                              : "#version 330 core\n#define SWZ rgba\n";
  const GLchar *vs_code[2] = {head, vs_code_body};
  unsigned int vs = glCreateShader(GL_VERTEX_SHADER);
  glShaderSource(vs, 2, vs_code, NULL);
  glCompileShader(vs);

  int success;
  char infolog[512];
  glGetShaderiv(vs, GL_COMPILE_STATUS, &success);
  if (!success) {
    glGetShaderInfoLog(vs, 512, NULL, infolog);
    printf("%s\n", infolog);
  }

  // fragment shader
  /* Keep the shared exact-nearest resolve body with Babel's desktop/GLES
   * version preamble and texture-swizzle upload path. */
  const GLchar *fs_code_body = strchr(SnesGlPresentFragmentShader(), '\n') + 1;

  unsigned int fs = glCreateShader(GL_FRAGMENT_SHADER);
  const GLchar *fs_code[2] = {head, fs_code_body};
  glShaderSource(fs, 2, fs_code, NULL);
  glCompileShader(fs);

  glGetShaderiv(fs, GL_COMPILE_STATUS, &success);
  if (!success) {
    glGetShaderInfoLog(fs, 512, NULL, infolog);
    printf("%s\n", infolog);
  }

  // create program
  int program = g_program = glCreateProgram();
  glAttachShader(program, vs);
  glAttachShader(program, fs);
  glLinkProgram(program);
  glGetProgramiv(program, GL_LINK_STATUS, &success);

  if (!success) {
    glGetProgramInfoLog(program, 512, NULL, infolog);
    printf("%s\n", infolog);
  }

  const GLchar *flash_fs_code_body = CODE(
  out vec4 FragColor;
  uniform vec4 color;
  void main(void) {
    FragColor = color;
  }
);
  unsigned int flash_fs = glCreateShader(GL_FRAGMENT_SHADER);
  const GLchar *flash_fs_code[2] = {head, flash_fs_code_body};
  glShaderSource(flash_fs, 2, flash_fs_code, NULL);
  glCompileShader(flash_fs);
  glGetShaderiv(flash_fs, GL_COMPILE_STATUS, &success);
  if (!success) {
    glGetShaderInfoLog(flash_fs, 512, NULL, infolog);
    printf("%s\n", infolog);
  }
  g_flash_program = glCreateProgram();
  glAttachShader(g_flash_program, vs);
  glAttachShader(g_flash_program, flash_fs);
  glLinkProgram(g_flash_program);
  glGetProgramiv(g_flash_program, GL_LINK_STATUS, &success);
  if (!success) {
    glGetProgramInfoLog(g_flash_program, 512, NULL, infolog);
    printf("%s\n", infolog);
  }

  g_sharp_program = BuildFilterProgram(vs, head, kSharpFs);
  g_smooth_program = BuildFilterProgram(vs, head, kSmoothFs);
  g_soft_program = BuildFilterProgram(vs, head, kSoftFs);

  GlslShader_SetGles(g_gles);
  LoadShaderFromConfig();
  snes_ovl_frame_layer_enable(FrameLayerUsable());

  return true;
}

/* After another GL context was current (the in-game launcher's), or a
 * presentation setting changed under the live window. Filtering and aspect
 * are read every frame and need nothing here. */
static void OpenGLRenderer_Reconfigure(void) {
  if (g_context) SDL_GL_MakeCurrent(g_window, g_context);
  ApplySwapInterval();
  LoadShaderFromConfig();
}

static void OpenGLRenderer_Destroy(void) {
  SnesHdGpuDestroy(g_hd_gpu); g_hd_gpu = NULL; g_hd_tried = false;
  if (g_glsl_shader) GlslShader_Destroy(g_glsl_shader);
  g_glsl_shader = NULL; g_shader_resolved = false;
  glDeleteTextures(1, &g_texture.gl_texture); memset(&g_texture, 0, sizeof(g_texture));
  glDeleteProgram(g_program); glDeleteProgram(g_flash_program);
  glDeleteVertexArrays(1, &g_VAO);
  snes_ovl_frame_layer_enable(0);
  if (g_layer_texture) { glDeleteTextures(1, &g_layer_texture); g_layer_texture = 0; }
  free(g_screen_buffer); g_screen_buffer = NULL; g_screen_buffer_size = 0;
  free(g_capture_pixels); g_capture_pixels = NULL; g_capture_pixels_size = 0;
  DeleteGlContext(g_context); g_context = NULL;
}

static void OpenGLRenderer_GetOutputSize(int *width, int *height) {
  snesrecomp_sdl_get_drawable_size(g_window, width, height);
}

void OpenGLRenderer_RequestScreenshot(void) {
  g_want_screenshot = true;
}

static double MonotonicSeconds(void) {
  return (double)SDL_GetPerformanceCounter() / SDL_GetPerformanceFrequency();
}

static void SaveScreenshotBmp(int width, int height) {
  size_t pixel_size = (size_t)width * (size_t)height * 4;
  uint8 *pixels = (uint8 *)malloc(pixel_size);
  if (!pixels)
    return;

  if (g_gles) {
    glReadPixels(0, 0, width, height, GL_RGBA, GL_UNSIGNED_BYTE, pixels);
    for (size_t i = 0; i < pixel_size; i += 4) {
      uint8 t = pixels[i]; pixels[i] = pixels[i + 2]; pixels[i + 2] = t;
    }
  } else {
    glReadPixels(0, 0, width, height, GL_BGRA, GL_UNSIGNED_BYTE, pixels);
  }

  MkDir("screenshots");

  time_t t = time(NULL);
  struct tm tm_snapshot;
  struct tm *local = localtime(&t);
  if (local)
    tm_snapshot = *local;
  else
    memset(&tm_snapshot, 0, sizeof(tm_snapshot));

  char path[256];
  snprintf(path, sizeof(path),
           "screenshots/screenshot_%04d%02d%02d_%02d%02d%02d.bmp",
           tm_snapshot.tm_year + 1900, tm_snapshot.tm_mon + 1,
           tm_snapshot.tm_mday, tm_snapshot.tm_hour, tm_snapshot.tm_min,
           tm_snapshot.tm_sec);

  FILE *f = fopen(path, "wb");
  if (f) {
    uint32 pixel_data_size = (uint32)pixel_size;
    uint32 file_size = 14 + 40 + pixel_data_size;
    uint32 pixel_offset = 14 + 40;
    uint32 dib_size = 40;
    int32 w = width;
    int32 h = height;
    uint16 planes = 1;
    uint16 bits = 32;
    uint32 zero = 0;

    fwrite("BM", 1, 2, f);
    fwrite(&file_size, 4, 1, f);
    fwrite(&zero, 4, 1, f);
    fwrite(&pixel_offset, 4, 1, f);
    fwrite(&dib_size, 4, 1, f);
    fwrite(&w, 4, 1, f);
    fwrite(&h, 4, 1, f);
    fwrite(&planes, 2, 1, f);
    fwrite(&bits, 2, 1, f);
    fwrite(&zero, 4, 1, f);
    fwrite(&pixel_data_size, 4, 1, f);
    fwrite(&zero, 4, 1, f);
    fwrite(&zero, 4, 1, f);
    fwrite(&zero, 4, 1, f);
    fwrite(&zero, 4, 1, f);
    fwrite(pixels, 1, pixel_size, f);
    fclose(f);
    printf("Screenshot saved: %s\n", path);
    g_screenshot_flash_start_time = MonotonicSeconds();
  } else {
    fprintf(stderr, "Screenshot: couldn't open '%s' for writing\n", path);
  }

  free(pixels);
}

static bool DrawScreenshotFlash(double elapsed_seconds) {
  if (elapsed_seconds >= kScreenshotFlashSeconds)
    return false;

  float alpha = 0.5f * (float)(1.0 - elapsed_seconds / kScreenshotFlashSeconds);
  glEnable(GL_BLEND);
  glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
  glUseProgram(g_flash_program);
  glUniform4f(glGetUniformLocation(g_flash_program, "color"), 1.0f, 1.0f, 1.0f, alpha);
  glBindVertexArray(g_VAO);
  glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);
  glDisable(GL_BLEND);
  return true;
}

#if SNESRECOMP_TOUCH_PAD
/* The on-screen pad (touch_pad.c) over the whole drawable, with its alpha.
 * Uploaded only when its picture changes. */
static void DrawTouchPad(int drawable_w, int drawable_h) {
  static GLuint tex;
  static unsigned uploaded = ~0u;
  int w, h;
  unsigned serial;
  const uint32_t *img = TouchPad_Image(drawable_w, drawable_h, &w, &h, &serial);
  if (!img) return;
  if (!tex) glGenTextures(1, &tex);
  glBindTexture(GL_TEXTURE_2D, tex);
  if (serial != uploaded) {
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, w, h, 0, UploadFormat(), UploadType(), img);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_SWIZZLE_R, g_gles ? GL_BLUE : GL_RED);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_SWIZZLE_G, GL_GREEN);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_SWIZZLE_B, g_gles ? GL_RED : GL_BLUE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_SWIZZLE_A, GL_ALPHA);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    uploaded = serial;
  }
  glViewport(0, 0, drawable_w, drawable_h);
  glEnable(GL_BLEND);
  glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
  glUseProgram(g_program);
  glBindVertexArray(g_VAO);
  glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);
  glDisable(GL_BLEND);
}
#endif

/* The game's frame layer (snes_overlay_draw.h): drawn over the scaled frame
 * with the sharp filter, so its pixels have even widths at any scale. */
/* Not under a shader preset, which takes the whole picture, and not in the
 * Dual / Flip Grip layouts, where the frame is only part of the buffer. */
static int FrameLayerUsable(void) {
  return g_glsl_shader == NULL && g_sharp_program != 0 && g_config.companion_layout <= 0;
}

static void DrawFrameLayer(const SnesDisplayViewport *viewport) {
  const uint32_t *pixels;
  int w, h, rect[4];
  if (!snes_ovl_frame_layer_take(&pixels, &w, &h, rect)) return;
  if (!g_sharp_program || g_draw_width <= 0 || g_draw_height <= 0) return;
  if (!g_layer_texture) {
    glGenTextures(1, &g_layer_texture);
    g_layer_tw = g_layer_th = 0;
  }
  glActiveTexture(GL_TEXTURE0);
  glBindTexture(GL_TEXTURE_2D, g_layer_texture);
  SetFrameSwizzle();
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_SWIZZLE_A, GL_ALPHA);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
  if (w == g_layer_tw && h == g_layer_th) {
    glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, w, h, UploadFormat(), UploadType(), pixels);
  } else {
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, w, h, 0, UploadFormat(), UploadType(), pixels);
    g_layer_tw = w; g_layer_th = h;
  }
  const int x0 = viewport->x + (int)((long long)viewport->width * rect[0] / g_draw_width);
  const int x1 = viewport->x + (int)((long long)viewport->width * (rect[0] + rect[2]) / g_draw_width);
  const int top = (int)((long long)viewport->height * rect[1] / g_draw_height);
  const int bottom = (int)((long long)viewport->height * (rect[1] + rect[3]) / g_draw_height);
  glViewport(x0, viewport->y + viewport->height - bottom, x1 - x0, bottom - top);
  glEnable(GL_BLEND);
  glBlendFunc(GL_ONE, GL_ONE_MINUS_SRC_ALPHA);   /* premultiplied */
  glUseProgram(g_sharp_program);
  glUniform1i(glGetUniformLocation(g_sharp_program, "texture1"), 0);
  glUniform2f(glGetUniformLocation(g_sharp_program, "uSrc"), (float)w, (float)h);
  glBindVertexArray(g_VAO);
  glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);
  glDisable(GL_BLEND);
  glBindTexture(GL_TEXTURE_2D, g_texture.gl_texture);
}

static void OpenGLRenderer_BeginDraw(int width, int height, uint8 **pixels, int *pitch) {
  g_hd_frame = NULL; g_hd_overlay = NULL; g_hd_overlay_pitch = 0;
  size_t size = (size_t)width * (size_t)height;

  if (size > g_screen_buffer_size) {
    g_screen_buffer_size = size;
    free(g_screen_buffer);
    g_screen_buffer = (uint8 *)malloc(size * 4);
  }

  g_draw_width = width;
  g_draw_height = height;
  *pixels = g_screen_buffer;
  *pitch = width * 4;
}

static void CaptureBackBuffer(int width, int height, uint32_t frame) {
  int wanted_width, wanted_height;
  HeadlessCapture_OutputSize(&wanted_width, &wanted_height);
  if (width == wanted_width && height == wanted_height) {
    const size_t bytes = (size_t)width * (size_t)height * 4;
    if (bytes > g_capture_pixels_size) {
      uint8 *grown = realloc(g_capture_pixels, bytes);
      if (grown) {
        g_capture_pixels = grown;
        g_capture_pixels_size = bytes;
      }
    }
    if (g_capture_pixels_size >= bytes) {
      glReadPixels(0, 0, width, height, GL_BGRA, GL_UNSIGNED_BYTE, g_capture_pixels);
      if (glGetError() == GL_NO_ERROR) {
        const int pitch = width * 4;
        HeadlessCapture_Present(g_capture_pixels + bytes - pitch, -pitch,
                               width, height, 0, 0, width, height, frame);
        return;
      }
    }
  }
  HeadlessCapture_Present(NULL, 0, 0, 0, 0, 0, 0, 0, frame);
}

static void OpenGLRenderer_EndDraw(void) {
  int drawable_width, drawable_height;

  snesrecomp_sdl_get_drawable_size(g_window, &drawable_width, &drawable_height);

  /* The framework's own aspect maths, rather than a per-game copy: it knows
   * all three pixel aspects the config offers, and centres on both axes. */
  SnesDisplayViewport viewport;
  SnesDisplayAspect_ComputeViewport(
      g_draw_width / g_horizontal_scale, g_draw_height, drawable_width, drawable_height,
      SnesDisplayAspect_ForPresent(g_config.display_aspect),
      (g_config.ignore_aspect_ratio && !g_present_square_pixels) || g_present_square_pixels == 2,
      false, &viewport);

  if (g_compute_viewport)
    g_compute_viewport(g_draw_width / g_horizontal_scale, g_draw_height,
                       drawable_width, drawable_height, &viewport);

  GlTextureWithSize image = g_texture;
  SnesHdGpuImage hd_image;
  bool enhanced = false;
  if (g_hd_frame) {   /* the host decides which frames are offered */
    if (!g_hd_tried) { g_hd_gpu = SnesHdGpuCreate(); g_hd_tried = true; }
    enhanced = SnesHdGpuRender(g_hd_gpu, g_hd_frame, g_config.mode7.scale,
        (unsigned)viewport.width, (unsigned)viewport.height,
        !g_config.linear_filtering && !g_glsl_shader, 128u * 1024u * 1024u,
        (const uint32_t *)g_screen_buffer, g_draw_width * 4,
        g_hd_overlay, g_hd_overlay_pitch, &hd_image);
    if (enhanced) image = (GlTextureWithSize){hd_image.texture, hd_image.width, hd_image.height};
    else g_hd_refused = true;
  }
  glActiveTexture(GL_TEXTURE0);
  glBindTexture(GL_TEXTURE_2D, enhanced ? image.gl_texture : g_texture.gl_texture);
  if (!enhanced) {
    SetFrameSwizzle();
  if (g_draw_width == g_texture.width && g_draw_height == g_texture.height) {
    glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, g_draw_width, g_draw_height, UploadFormat(), UploadType(), g_screen_buffer);
  } else {
    g_texture.width = g_draw_width;
    g_texture.height = g_draw_height;
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, g_draw_width, g_draw_height, 0, UploadFormat(), UploadType(), g_screen_buffer);
  }
    image = g_texture;
  }

  glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
  glClear(GL_COLOR_BUFFER_BIT);

  if (g_glsl_shader == NULL) {
    glViewport(viewport.x, viewport.y, viewport.width, viewport.height);
    /* HD scaling (present_filter.h). Smooth only redraws the 1x art: a 4x
     * frame (HD pack, Mode 7 at 4x) is already high resolution. */
    int mode = enhanced ? kPresentFilter_Config : PresentFilter_Get();
    if (mode == kPresentFilter_Smooth && (g_draw_width > 640 || !g_smooth_program))
      mode = kPresentFilter_Sharp;
    if (mode == kPresentFilter_Sharp && !g_sharp_program)
      mode = kPresentFilter_Config;
    if (mode == kPresentFilter_Soft && !g_soft_program)
      mode = kPresentFilter_Config;
    unsigned int prog = mode == kPresentFilter_Sharp ? g_sharp_program :
                        mode == kPresentFilter_Smooth ? g_smooth_program :
                        mode == kPresentFilter_Soft ? g_soft_program : g_program;
    glUseProgram(prog);
    if (prog != g_program) {
      glUniform1i(glGetUniformLocation(prog, "texture1"), 0);
      glUniform2f(glGetUniformLocation(prog, "uSrc"), (float)g_draw_width, (float)g_draw_height);
    }
    if (prog == g_program) {
      glUniform1i(glGetUniformLocation(prog, "exactNearest"), enhanced && !g_config.linear_filtering);
      glUniform4i(glGetUniformLocation(prog, "nearestViewport"), viewport.x, viewport.y, viewport.width, viewport.height);
    }
    int filter = mode == kPresentFilter_Sharp ? GL_LINEAR :
                 mode == kPresentFilter_Smooth || mode == kPresentFilter_Soft ? GL_NEAREST :
                 g_config.linear_filtering ? GL_LINEAR : GL_NEAREST;
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, filter);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, filter);
    glBindVertexArray(g_VAO);
    glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);
    DrawFrameLayer(&viewport);
  } else {
    GlslShader_Render(g_glsl_shader, &image, viewport.x, viewport.y,
                      viewport.width, viewport.height);
  }
  /* A shader preset takes the whole picture, so the game composes the
   * layer into the frame itself while one is loaded. */
  snes_ovl_frame_layer_enable(FrameLayerUsable());
  { const uint32_t *unused; int w, h, rect[4]; snes_ovl_frame_layer_take(&unused, &w, &h, rect); }

  if (g_capture_frame) {
    const uint32_t frame = g_capture_frame;
    g_capture_frame = 0;
    if (HeadlessCapture_FrameWanted(frame))
      CaptureBackBuffer(drawable_width, drawable_height, frame);
  }

#if SNESRECOMP_TOUCH_PAD
  DrawTouchPad(drawable_width, drawable_height);
#endif
  MaybeGpuScreenshot(drawable_width, drawable_height);
  if (g_want_screenshot) {
    g_want_screenshot = false;
    SaveScreenshotBmp(drawable_width, drawable_height);
  }
  if (g_screenshot_flash_start_time >= 0.0) {
    double now = MonotonicSeconds();
    glViewport(0, 0, drawable_width, drawable_height);
    if (!DrawScreenshotFlash(now - g_screenshot_flash_start_time))
      g_screenshot_flash_start_time = -1.0;
  }

  SDL_GL_SwapWindow(g_window);
}

static const struct RendererFuncs kOpenGLRendererFuncs = {
  &OpenGLRenderer_Init,
  &OpenGLRenderer_Destroy,
  &OpenGLRenderer_GetOutputSize,
  &OpenGLRenderer_BeginDraw,
  &OpenGLRenderer_EndDraw,
  &OpenGLRenderer_Reconfigure,
};

static bool g_core_attempt;   /* asked for desktop GL in place of the configured ES */

static void SetContextAttributes(void) {
  SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK,
                      g_gles ? SDL_GL_CONTEXT_PROFILE_ES : SDL_GL_CONTEXT_PROFILE_CORE);
  SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
  SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, g_gles ? 0 : 3);
}

void OpenGLRenderer_Create(struct RendererFuncs *funcs) {
  g_gles = g_config.opengl_es;
#if defined(__SWITCH__)
  /* RetroArch's GLSL presets are written for desktop GL; under GLSL ES many
   * fail (no '##' in macros, non-constant global initializers). The Switch's
   * Mesa has desktop GL too, as RetroArch itself uses there: ask for it when
   * a preset is chosen, and fall back to ES if it is not available
   * (OpenGLRenderer_FallbackToGles). */
  if (g_gles && g_config.shader) {
    g_gles = false;
    g_core_attempt = true;
  }
#endif
  SetContextAttributes();
  *funcs = kOpenGLRendererFuncs;
}

bool OpenGLRenderer_FallbackToGles(void) {
  if (!g_core_attempt)
    return false;
  g_core_attempt = false;
  g_gles = true;
  SetContextAttributes();
  fprintf(stderr, "[gl] desktop OpenGL unavailable; retrying with OpenGL ES 3.0\n");
  return true;
}
