/*
 * ROM-patch mods (trusted plugin "iog.apocalypse"): apply an IPS patch to
 * the ROM image in memory, for hacks that change game code, such as
 * Apocalypse Gaia (the restored, unfinished final boss). The patch is not
 * distributed with this project: the player downloads it and picks it on the
 * Mods page (or drops it in the package's patch/ folder).
 *
 * Compiled (AOT) code was generated from the stock ROM, so a patch to code
 * only takes effect where the guest runs through the interpreter. With a
 * code patch active the frame driver is therefore told not to bounce into
 * compiled bodies at all (interp_bridge_set_interpret_all(1)): every
 * instruction is fetched from the patched image, exactly as on hardware.
 *
 * The stock ROM file is never modified; the patch lives only in memory.
 */

#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "common_cpu_infra.h"
#include "common_rtl.h"
#include "mod_runtime.h"
#include "iog_randomizer.h"
#include "iog_world_renderer.h"
#include "snes/cart.h"
#include "snes/interp_bridge.h"
#include "snes/snes.h"
#include "iog_ra.h"
#include "snes_osd.h"
#include "iog_notice.h"
void SnesRa_SetBlocked(const char *why);
bool IogGaiaLabsSkippedForRussian(void);   /* snes_ra.h (runner achievements) */

/* Apply an IPS file to the cartridge image. A patch that writes past the end
 * grows the image (zero-filled, up to 4 MB, as the Russian translation's
 * 2.5 MB does); anything malformed refuses the whole patch, checked before
 * anything is written. */
enum { kMaxRom = 4 << 20 };
static bool ApplyIps(const char *path, Cart *cart, int *records)
{
    uint8_t *rom = cart->rom;
    uint32_t size = (uint32_t)cart->romSize, need = size;
    FILE *f = fopen(path, "rb");
    if (!f)
        return false;
    fseek(f, 0, SEEK_END);
    long n = ftell(f);
    fseek(f, 0, SEEK_SET);
    uint8_t *d = n > 8 && n < (16 << 20) ? malloc((size_t)n) : NULL;
    bool ok = d && fread(d, 1, (size_t)n, f) == (size_t)n && !memcmp(d, "PATCH", 5);
    fclose(f);
    for (int pass = 0; ok && pass < 2; pass++) {
        long o = 5;
        *records = 0;
        for (;;) {
            if (o + 3 > n) {
                ok = false;
                break;
            }
            if (!memcmp(d + o, "EOF", 3))
                break;
            if (o + 5 > n) {
                ok = false;
                break;
            }
            const uint32_t off = d[o] << 16 | d[o + 1] << 8 | d[o + 2];
            uint32_t len = d[o + 3] << 8 | d[o + 4];
            o += 5;
            const bool rle = len == 0;
            if (rle) {
                if (o + 3 > n) {
                    ok = false;
                    break;
                }
                len = d[o] << 8 | d[o + 1];
            } else if (o + (long)len > n) {
                ok = false;
                break;
            }
            if ((uint64_t)off + len > kMaxRom) {
                ok = false;
                break;
            }
            if (pass == 0 && off + len > need)
                need = off + len;
            if (pass == 1) {
                if (rle)
                    memset(rom + off, d[o + 2], len);
                else
                    memcpy(rom + off, d + o, len);
            }
            o += rle ? 3 : (long)len;
            ++*records;
        }
        if (ok && pass == 0 && need > size) {
            uint8_t *grown = realloc(cart->rom, need);
            if (!grown) {
                ok = false;
                break;
            }
            memset(grown + size, 0, need - size);
            cart->rom = rom = grown;
            g_rom = grown;   /* the runner's copy: HDMA tables in ROM are checked against it */
            cart->romSize = cart->romImageSize = (int)need;
            g_cart_map_generation++;
        }
    }
    free(d);
    return ok;
}

/* The wide view only draws the unpatched game (IogWorldInitialize refuses a
 * changed ROM), so a player who chose Wide view gets the 4:3 picture with a
 * patch on (issue 12); a notice says so (iog_notice.c). */

typedef struct PatchMod {
    const char *package, *feature, *name, *shipped_file, *download_hint, *ra_reason;
} PatchMod;

static const PatchMod kApocalypse = {
    "iog.apocalypse", "apocalypse_gaia", "Apocalypse Gaia", "IOG_ApocalypseGaia_12.ips",
    "Download IOG_ApocalypseGaia .ips (IOGR community)", IOG_RA_APOCALYPSE};
static const PatchMod kRussian = {
    "iog.russian", "russian", "the Russian translation", "Illusion of Gaia 0.9.ips",
    "Download the Chief-Net Russian translation (chief-net.ru) and unpack its .rar", IOG_RA_RUSSIAN};

bool IogRussianEnabled(void)
{
    return snes_mod_runtime_feature_enabled_c(kRussian.package, kRussian.feature) > 0;
}

static void ActivatePatch(const PatchMod *mod)
{
    char path[1024];
    Cart *cart = g_snes ? g_snes->cart : NULL;
    if (!cart || IogRandomizerActive())
        return;   /* IoGR seeds carry their own (optional) Apocalypse Gaia */
    /* Headless checks: IOG_IPS_PATCH names any IPS to run in its place. */
    const char *forced = getenv("IOG_IPS_PATCH");
    if (forced && *forced)
        snprintf(path, sizeof(path), "%s", forced);
    else if (!snes_mod_runtime_feature_resource_path_c(mod->package, mod->feature, "patch",
                                                       path, sizeof(path))) {
        /* A file the player chose, else one dropped in the package's patch/. */
        char root[900];
        if (!snes_mod_runtime_package_root_c(mod->package, NULL, root, sizeof(root))) {
            fprintf(stderr, "[ips] %s: package not found\n", mod->name);
            return;
        }
        snprintf(path, sizeof(path), "%s/patch/%s", root, mod->shipped_file);
        FILE *probe = fopen(path, "rb");
        if (!probe) {
            fprintf(stderr, "[ips] %s: no patch chosen. %s, then pick it on the "
                            "Mods page, or put it at %s\n", mod->name, mod->download_hint, path);
            char notice[96];
            snprintf(notice, sizeof(notice), "%s is ticked but no .ips is chosen",
                     mod == &kRussian ? "Russian" : "Apocalypse Gaia");
            IogNoticePush(notice);
            return;
        }
        fclose(probe);
    }
    int records = 0;
    if (!ApplyIps(path, cart, &records)) {
        fprintf(stderr, "[ips] %s: not a usable IPS patch for this ROM\n", path);
        return;
    }
    interp_bridge_set_interpret_all(1);
    SnesRa_SetBlocked(mod->ra_reason);   /* not the game the set was written for */
    /* Activation runs after GameInitialize verified the original image.
     * Revalidate the now-patched cartridge and discard pending pictures;
     * stock-only visual metadata must not survive a successful late patch. */
    IogWorldInitialize();
    fprintf(stderr, "[ips] %s: %d records applied; running the patched code interpreted\n",
            path, records);
    if (IogWorldEnabled() && !IogWorldStockVerified()) {   /* Wide view chosen, now refused */
        char notice[96];
        snprintf(notice, sizeof(notice), "Wide view is off while %s is on",
                 mod == &kRussian ? "Russian" : "Apocalypse Gaia");
        IogNoticePush(notice);
        IogNoticePush("Untick it on the Mods page to get it back");
    }
    if (mod == &kRussian && IogGaiaLabsSkippedForRussian())
        IogNoticePush("GaiaLabs options are off while Russian is on");
}

static void ActivateApocalypse(void)
{
    /* Two code patches cannot share one ROM: the translation wins. */
    if (IogRussianEnabled()) {
        fprintf(stderr, "[ips] Apocalypse Gaia: off while the Russian translation is on\n");
        IogNoticePush("Apocalypse Gaia is off while Russian is on");
        return;
    }
    ActivatePatch(&kApocalypse);
}

static void ActivateRussian(void) { ActivatePatch(&kRussian); }

SNES_MOD_CONSTRUCTOR(register_iog_ips)
{
    snes_mod_register_activation_plugin("iog.apocalypse", ActivateApocalypse);
    snes_mod_register_activation_plugin("iog.russian", ActivateRussian);
}
