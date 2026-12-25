/*
 * Illusion of Gaia gameplay mods: trusted plugins selected by the packages in
 * mods/preloaded/packages (iog.enhancements, iog.cheats).
 *
 * Each one runs at the end of a guest frame (snes_mod_register_frame_callback)
 * and works on WRAM only, so the stock ROM and the recompiled code are
 * untouched and a disabled feature leaves the game exactly as shipped.
 *
 * WRAM layout used here (GaiaLabs' RAM map and patches, and the game's own
 * save routine at $0B:EDC2 for the stats):
 *   (buttons: the physical pad, g_snes->input1_currentState; during play the
 *   game rewrites its own copies at $0656/$0660 through the button type,
 *   so those do not name physical buttons)
 *   $09AA  player actor (0: none)       $09AE  player control flags
 *   $09B2  dash speed east/west         $09B4  dash speed north/south
 *   $09B8  dash brake counter
 *   $0ACE  HP   $0ACA  max HP   $0AD6  DP   $0ADC  DEF   $0ADE  STR
 *
 * The behaviour follows the GaiaLabs enhancement patches (RunButton.asm) as
 * documentation; the code is this project's own.
 */

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "common_cpu_infra.h"
#include "common_rtl.h"
#include "mod_runtime.h"
#include "snes/snes.h"
#include "snes/cart.h"
#include "present_filter.h"
#include "snes_ra.h"
#include "iog_cheat_rates.h"
#include "iog_randomizer.h"
#include "iog_ra.h"

static uint16_t Rd(uint32_t a) { return g_snes->ram[a] | g_snes->ram[a + 1] << 8; }
static void Wr(uint32_t a, uint16_t v) { g_snes->ram[a] = (uint8_t)v; g_snes->ram[a + 1] = (uint8_t)(v >> 8); }

static long OptionInt(const char *pkg, const char *feature, const char *option, long fallback)
{
    char v[32];
    if (snes_mod_runtime_feature_option_value_c(pkg, feature, option, v, sizeof(v)) > 0 && v[0])
        return strtol(v, NULL, 0);
    return fallback;
}

/* ---- run button ---------------------------------------------------------- */

/* Physical pad, in the controller's serial order (bit 0 = B). */
enum {
    kPadB = 0x001, kPadY = 0x002, kPadSelect = 0x004, kPadStart = 0x008,
    kPadUp = 0x010, kPadDown = 0x020, kPadLeft = 0x040, kPadRight = 0x080,
    kPadA = 0x100, kPadX = 0x200, kPadL = 0x400, kPadR = 0x800,
};
static uint16_t Pad(void) { return g_snes->input1_currentState & 0x0FFF; }

static uint16_t g_run_mask = kPadY;
static bool g_run_on;     /* iog.enhancements/run */
static bool g_auto_run;   /* run style "auto": Drewish's build-up auto-run */

/* Auto-run, after Drewish's Gaia and Time (RunButtonCore.patch.asm, used as
 * documentation; the code is this project's own). Each frame Will actually
 * moves with a direction held earns 1 point; holding the run button fills it
 * at once. At 120 he runs in that direction for as long as he keeps moving. A sideways
 * turn keeps the progress and redirects the run; reversing, stopping, a wall
 * or a lock resets it. Host-side state only: nothing is stored in the game. */
enum { kAutoRunFull = 120 };
static uint16_t g_ar_progress, g_ar_dir = 0xFFFF, g_ar_x, g_ar_y;
static bool g_ar_have_pos;

static void AutoRunReset(void) { g_ar_progress = 0; }

static void AutoRunTick(uint16_t pad)
{
    const uint16_t actor = Rd(0x09AA);
    const uint16_t dirs = pad & (kPadRight | kPadLeft | kPadDown | kPadUp);
    if (!actor || actor < 0x1000 || actor >= 0x1FC0) {
        g_ar_have_pos = false; AutoRunReset(); return;
    }
    const uint16_t x = Rd(actor + 0x14), y = Rd(actor + 0x16);
    const bool moved = g_ar_have_pos && (x != g_ar_x || y != g_ar_y);
    g_ar_x = x; g_ar_y = y; g_ar_have_pos = true;
    if (!dirs || !moved || (Rd(0x09AE) & 0x3A00)) {
        AutoRunReset(); return;
    }
    /* 0 east, 1 west, 2 south, 3 north: opposites differ in bit 0. The same
     * priority as the hold-to-run mode. */
    const uint16_t dir = (dirs & kPadRight) ? 0 : (dirs & kPadLeft) ? 1 : (dirs & kPadDown) ? 2 : 3;
    if (g_ar_dir != 0xFFFF && (dir ^ g_ar_dir) == 1) {
        if (g_ar_progress >= kAutoRunFull) {
            Wr(0x09B2, 0); Wr(0x09B4, 0); Wr(0x09B8, 0);
        }
        g_ar_progress = 0;
    }
    g_ar_dir = dir;
    /* Holding the run button runs at once, as in the hold style. */
    if (pad & g_run_mask)
        g_ar_progress = kAutoRunFull;
    if (g_ar_progress < kAutoRunFull) {
        g_ar_progress += 1;
        if (g_ar_progress < kAutoRunFull)
            return;
    }
    g_ar_progress = kAutoRunFull;
    /* Leave a dash the game already has going in this direction at run
     * speed or faster: the Incan Ruins and Diamond Mine ramp boosters raise
     * it from 3 to 4 once as Will reaches the ramp, and downhill slopes add
     * to it. Rewriting 3 every frame took that away and the ramps failed. */
    const uint16_t ew = Rd(0x09B2), ns = Rd(0x09B4);
    const uint16_t along = (dir & 2) ? ns : ew, across = (dir & 2) ? ew : ns;
    const int16_t v = (int16_t)along;
    const bool same = (dir & 1) ? v <= -3 : v >= 3;
    if (!(same && !across)) {
        const uint16_t speed = (dir & 1) ? 0xFFFD : 3;
        if (dir & 2) { Wr(0x09B2, 0); Wr(0x09B4, speed); }
        else         { Wr(0x09B4, 0); Wr(0x09B2, speed); }
    }
    Wr(0x09B8, 0);
}

/* Holding the run button with a direction starts the game's own dash (the
 * one Will uses after a charged step), in that direction, whenever the game
 * would let the player move. The dash ends by itself like any other. */
static void RunFrame(void)
{
    if (!g_snes || !g_run_on)
        return;
    const uint16_t pad = Pad();
    /* The host callback also runs in the inventory and during text.
     * Those paths can retain a player actor and unlocked09AE. Checking only
     * those fields is insufficient here. Never queue a dash to leak out
     * of a menu or let a held run button move the player during dialogue. */
    if (Rd(0x0644) == 0x00FF || (Rd(0x09EC) & 0x2000)) {
        AutoRunReset(); g_ar_have_pos = false;
        return;
    }
    if (g_auto_run) {
        AutoRunTick(pad);
        return;
    }
    if (!(pad & g_run_mask))
        return;
    if (!Rd(0x09AA) || Rd(0x09B2) || Rd(0x09B4) || (Rd(0x09AE) & 0x3800))
        return;   /* no player, dashing already, or movement locked/ladder */
    const uint16_t dir = pad;
    if (dir & kPadRight)
        Wr(0x09B2, 3);
    else if (dir & kPadLeft)
        Wr(0x09B2, 0xFFFD);
    else if (dir & kPadDown)
        Wr(0x09B4, 3);
    else if (dir & kPadUp)
        Wr(0x09B4, 0xFFFD);
    else
        return;
    Wr(0x09B8, 0);
}

static void ActivateRun(void)
{
    char v[16] = "Y";
    snes_mod_runtime_feature_option_value_c("iog.enhancements", "run", "button", v, sizeof(v));
    /* L and R are the game's guard, which locks the dash; they are not offered. */
    g_run_mask = !strcmp(v, "X") ? kPadX : kPadY;
    char style[16] = "auto";
    snes_mod_runtime_feature_option_value_c("iog.enhancements", "run", "style", style, sizeof(style));
    g_auto_run = strcmp(style, "hold") != 0;
    AutoRunReset(); g_ar_dir = 0xFFFF; g_ar_have_pos = false;
    g_run_on = true;
}

/* In-game settings: 0 off, 1 hold to run, 2 auto-run. */
int IogRunGet(void) { return !g_run_on ? 0 : g_auto_run ? 2 : 1; }
void IogRunSet(int v)
{
    g_run_on = v != 0;
    if (v) g_auto_run = v == 2;
    AutoRunReset(); g_ar_dir = 0xFFFF;
    snes_mod_runtime_persist_feature_c("iog.enhancements", "run", v != 0,
                                       v ? "style" : NULL, v == 2 ? "auto" : "hold");
}

/* ---- text speed ------------------------------------------------------------ */

/* After Drewish's Gaia and Time (TextSpeedOption.patch.asm, as documentation).
 * The game's per-letter wait ($03:E7BA) waits $7E frames for each letter;
 * scripts set $7E for paced lines and leave 0 for the usual instant text.
 * While a message is up this keeps what the script asked for and writes the
 * delay for the chosen speed instead, and puts the script's value back when
 * the message closes:
 *   normal     the script's pace; holding the run button halves it
 *   cinematic  one frame per letter where the script sets no pace (held run:
 *              none), the script's pace otherwise (held run: half)
 *   instant    no waits at all
 * Works the same in native code and the interpreter: it only touches $7E. */
enum { kTextNormal, kTextCinematic, kTextInstant };
static int g_text_speed = -1;   /* -1: feature off, the game's own pacing */
static bool g_text_active;
static uint8_t g_text_authored, g_text_written;

static void TextSpeedFrame(void)
{
    if (!g_snes)
        return;
    uint8_t *delay = &g_snes->ram[0x7E];
    const bool up = (Rd(0x09EC) & 0x2000) != 0;
    if (g_text_speed < 0 || !up) {
        if (g_text_active && *delay == g_text_written)
            *delay = g_text_authored;
        g_text_active = false;
        return;
    }
    if (!g_text_active || *delay != g_text_written)
        g_text_authored = *delay;   /* the script set a new pace */
    g_text_active = true;
    const bool hurry = (Pad() & g_run_mask) != 0;
    uint8_t want;
    if (g_text_speed == kTextInstant)
        want = 0;
    else if (g_text_speed == kTextCinematic && !g_text_authored)
        want = hurry ? 0 : 1;
    else
        want = hurry ? (uint8_t)((g_text_authored + 1) >> 1) : g_text_authored;
    *delay = want;
    g_text_written = want;
}

/* Saved with the game state (game_rtl.c GameTextTail): while a message is up
 * $7E holds the written delay, and only this remembers the script's own. */
uint32_t IogTextSpeedStateSave(void)
{
    return (g_text_active ? 0x10000u : 0) | (uint32_t)g_text_written << 8 | g_text_authored;
}
void IogTextSpeedStateLoad(uint32_t text)
{
    g_text_active = (text & 0x10000u) != 0;
    g_text_written = (uint8_t)(text >> 8);
    g_text_authored = (uint8_t)text;
}

static int TextSpeedFromName(const char *v)
{
    return !strcmp(v, "cinematic") ? kTextCinematic : !strcmp(v, "instant") ? kTextInstant : kTextNormal;
}

static void ActivateTextSpeed(void)
{
    char v[16] = "normal";
    snes_mod_runtime_feature_option_value_c("iog.enhancements", "text_speed", "speed", v, sizeof(v));
    g_text_speed = TextSpeedFromName(v);
    /* The run button that hurries text is the run feature's choice. */
    char b[16] = "Y";
    snes_mod_runtime_feature_option_value_c("iog.enhancements", "run", "button", b, sizeof(b));
    g_run_mask = !strcmp(b, "X") ? kPadX : kPadY;
}

/* In-game settings: 0 off (the game's pacing), 1 normal, 2 cinematic, 3 instant. */
int IogTextSpeedGet(void) { return g_text_speed + 1; }
void IogTextSpeedSet(int v)
{
    static const char *const kNames[] = {"normal", "normal", "cinematic", "instant"};
    g_text_speed = (v & 3) - 1;
    snes_mod_runtime_persist_feature_c("iog.enhancements", "text_speed", v != 0,
                                       v ? "speed" : NULL, kNames[v & 3]);
}

/* ---- item hotswapping ---------------------------------------------------- */

/* Holding the modifier, L/R step the equipped item through the inventory
 * ($0AB4, 16 slots) in either direction; past either end nothing is
 * equipped. The game's item-select sound confirms it (COP 07 #$10 just
 * stores the effect in $06F8 for the next NMI). */
static uint16_t g_swap_mod = kPadX, g_swap_prev;

static bool SwapBlocked(void);

/* Select as the modifier: Select opens the game's inventory, so every swap
 * opened it too. While Select is held it is kept from the game; released
 * without L or R in between, it is handed over as a press then (the menu
 * opens on release). SwapFrame reads the pad as it was before this. */
static uint16_t g_swap_raw;
static bool g_swap_select_held, g_swap_chord;
static int g_swap_select_tap;

static uint32_t SwapFilter(uint32_t in)
{
    if (!g_snes || g_swap_mod != kPadSelect)
        return in;
    g_swap_raw = (uint16_t)(in & 0x0FFF);
    if (in & kPadSelect) {
        if (!g_swap_select_held && SwapBlocked())
            return in;   /* a menu or message: Select is the game's own */
        g_swap_select_held = true;
        if (in & (kPadL | kPadR)) g_swap_chord = true;
        return in & ~(uint32_t)kPadSelect;
    }
    if (g_swap_select_held) {
        g_swap_select_held = false;
        if (!g_swap_chord) g_swap_select_tap = 3;
        g_swap_chord = false;
    }
    if (g_swap_select_tap > 0) {
        g_swap_select_tap--;
        in |= kPadSelect;
    }
    return in;
}

static void SwapFrame(void)
{
    if (!g_snes)
        return;
    const uint16_t pad = g_swap_mod == kPadSelect ? g_swap_raw : Pad(), pressed = pad & ~g_swap_prev;
    g_swap_prev = pad;
    if (!(pad & g_swap_mod) || !(pressed & (kPadL | kPadR)))
        return;
    if (SwapBlocked())
        return;
    const uint8_t *slots = &g_snes->ram[0x0AB4];
    int slot = (int16_t)Rd(0x0AC4);
    if (pressed & kPadR) {
        do slot++; while (slot < 16 && !slots[slot]);
    } else {
        if (slot < 0) slot = 16;
        do slot--; while (slot >= 0 && !slots[slot]);
    }
    if (slot < 0 || slot >= 16) {
        Wr(0x0AC4, 0xFFFF);
        Wr(0x0AC6, 0);
    } else {
        Wr(0x0AC4, (uint16_t)slot);
        Wr(0x0AC6, slots[slot]);
    }
    g_snes->ram[0x06F8] = 0x10;
}

static bool SwapBlocked(void)
{
    /* No player, the pause menu (scene $FF), a message or choice ($09EC bit
     * $2000, dialogue mode) or the HUD switched off (bit $4000). Bit $4000
     * alone let the swap change the equipped item under an open inventory
     * and during dialogue. */
    return !Rd(0x09AA) || Rd(0x0644) == 0x00FF || (Rd(0x09EC) & 0x6000);
}

static void ActivateSwap(void)
{
    char v[16] = "X";
    snes_mod_runtime_feature_option_value_c("iog.enhancements", "hotswap", "modifier", v, sizeof(v));
    g_swap_mod = !strcmp(v, "Y") ? kPadY : !strcmp(v, "Select") ? kPadSelect : kPadX;
    g_swap_prev = g_swap_raw = 0;
    g_swap_select_held = g_swap_chord = false;
    g_swap_select_tap = 0;
    snes_mod_register_frame_callback(SwapFrame);
    if (g_swap_mod == kPadSelect)
        snes_mod_register_input_filter(SwapFilter);
}

/* ---- test-only boss hunter (IOG_TEST_HUNT=1; never set in play) ------------
 * For automated boss passes: every enemy is kept at 1 HP ($7F:actor+$26), and
 * once a second Will is placed just below the nearest live enemy, so the
 * next attack lands and the game's own defeat sequence runs. */
static bool g_test_hunt;
static void TestHuntFrame(void)
{
    if (!g_test_hunt || !g_snes) return;
    uint8_t *ram = g_snes->ram;
    const unsigned player = Rd(0x09AA);
    if (!player) return;
    unsigned a = Rd(0x56), n = 0, best = 0;
    int best_d = 0x7FFFFFFF;
    const int px = (int16_t)Rd(player + 0x14), py = (int16_t)Rd(player + 0x16);
    while (a >= 0x1000 && a < 0x1FC0 && n++ < 84) {
        const unsigned hp_at = 0x10000 + a + 0x26;
        const uint16_t hp = (uint16_t)(ram[hp_at] | ram[hp_at + 1] << 8);
        const uint16_t flags = Rd(a + 0x10);
        if (a != player && hp && hp < 0x8000 && !(flags & 0x8000)) {
            if (hp > 1) { ram[hp_at] = 1; ram[hp_at + 1] = 0; }
            const int dx = (int16_t)Rd(a + 0x14) - px, dy = (int16_t)Rd(a + 0x16) - py;
            if (dx * dx + dy * dy < best_d) { best_d = dx * dx + dy * dy; best = a; }
        }
        a = Rd(a + 6);
    }
    if (best && (ram[0x36] % 60) == 0 && !(Rd(0x09EC) & 0x6000)) {
        const int x = (int16_t)Rd(best + 0x14), y = (int16_t)Rd(best + 0x16) + 20;
        Wr(player + 0x14, (uint16_t)x); Wr(player + 0x16, (uint16_t)y);
        Wr(player + 0x22, (uint16_t)(x * 4)); Wr(player + 0x26, (uint16_t)(y * 4));
    }
}

/* ---- cheats -------------------------------------------------------------- */

/* Live switches (the in-game settings): the frame callbacks are always
 * installed (ResetHd) and do nothing while off. */
static int g_cheat_hp, g_cheat_dp, g_cheat_stats;
static int g_room_reward_multiplier=1;
static bool g_cheat_session_tainted;
static IogCheatRateTracker g_room_reward_tracker;

void IogCheatsMarkUsed(void) { g_cheat_session_tainted=true; }
bool IogCheatsSessionTainted(void) { return g_cheat_session_tainted; }
void IogCheatRatesInvalidate(void)
{ IogCheatRateTrackerInvalidate(&g_room_reward_tracker); }
int IogRoomRewardMultiplierGet(void) { return g_room_reward_multiplier; }
void IogRoomRewardMultiplierSet(int value)
{
    char text[8];
    g_room_reward_multiplier=IogCheatRateClampMultiplier(value);
    IogCheatRatesInvalidate();
    if(g_room_reward_multiplier>1) IogCheatsMarkUsed();
    snprintf(text,sizeof text,"%d",g_room_reward_multiplier);
    snes_mod_runtime_persist_feature_c("iog.cheats","room_rewards",
        g_room_reward_multiplier>1,"multiplier",text);
}

/* The framework excludes speculative run-ahead frames from mod callbacks.
 * Only exact observed original stat awards may produce bounded extra points. */
static void RoomRewardFrame(void)
{
    IogCheatRateSample sample={0};
    if(g_room_reward_multiplier==1||!g_snes||!g_snes->cart) {
        IogCheatRatesInvalidate();return;
    }
    sample.generation=RtlStateGeneration();
    sample.scene=Rd(0x0644);sample.player=Rd(0x09AA);sample.hp=Rd(0x0ACE);
    sample.stats[0]=Rd(0x0ACA);sample.stats[1]=Rd(0x0ADE);sample.stats[2]=Rd(0x0ADC);
    memcpy(sample.cleared,g_snes->ram+0x0A60,sizeof sample.cleared);
    sample.supported=IogCheatRateSourceSupported(g_snes->cart->rom,g_snes->cart->romSize);
    sample.blocked=g_cheat_stats||IogRandomizerActive()||
        snes_mod_runtime_feature_enabled_c("iog.apocalypse","apocalypse_gaia")>0||
        (g_snes->ram[0x0B54]&0x7F)!=0;
    if(sample.scene<256&&sample.supported)
        sample.reward_kind=g_snes->cart->rom[0x01AADE + sample.scene];
    /* The whole table: a boss clear grants the dungeon's untaken rooms. */
    if(sample.supported) sample.tiers=g_snes->cart->rom+0x01AADE;
    IogCheatRateAward award=IogCheatRateStep(&g_room_reward_tracker,&sample,g_room_reward_multiplier);
    if(!award.extra) return;
    static const uint16_t stat_at[]={0x0ACA,0x0ADE,0x0ADC};
    for(unsigned i=0;i<3;i++)
        if(award.extras[i]) Wr(stat_at[i],sample.stats[i]+award.extras[i]);
    if(award.extras[0]) {
        unsigned hp=(unsigned)sample.hp+award.extras[0];
        unsigned maximum=(unsigned)sample.stats[0]+award.extras[0];
        Wr(0x0ACE,(uint16_t)(hp>maximum?maximum:hp));
    }
}

static void InfiniteHpFrame(void)
{
    if (!g_cheat_hp) return;
    /* $0ACE current HP, $0ACA max (the regen at $00:8206 compares them).
     * Zero is left alone so a death already under way is not undone. */
    if (g_snes && Rd(0x09AA) && Rd(0x0ACE) && Rd(0x0ACE) < Rd(0x0ACA))
        Wr(0x0ACE, Rd(0x0ACA));
}

static uint16_t g_min_dp;
static void DpFrame(void)
{
    if (!g_cheat_dp) return;
    if (g_snes && Rd(0x0AD6) < g_min_dp)
        Wr(0x0AD6, g_min_dp);
}

static uint16_t g_min_str, g_min_def, g_min_maxhp;
static void StatsFrame(void)
{
    if (!g_cheat_stats) return;
    if (!g_snes || !Rd(0x09AA))
        return;   /* only in play: the title and file select use the same RAM */
    if (Rd(0x0ADE) < g_min_str)
        Wr(0x0ADE, g_min_str);
    if (Rd(0x0ADC) < g_min_def)
        Wr(0x0ADC, g_min_def);
    if (Rd(0x0ACA) < g_min_maxhp) {   /* max HP; current HP follows */
        Wr(0x0ACA, g_min_maxhp);
        Wr(0x0ACE, g_min_maxhp);
    }
}

/* Cheats make a session unfair for RetroAchievements: not loaded then. */
static const char kRaCheats[] = IOG_RA_CHEATS;

static void ActivateInfiniteHp(void)
{
    IogCheatsMarkUsed();
    SnesRa_SetBlocked(kRaCheats);
    g_cheat_hp = 1;
}

static void ActivateDp(void)
{
    IogCheatsMarkUsed();
    SnesRa_SetBlocked(kRaCheats);
    g_min_dp = (uint16_t)OptionInt("iog.cheats", "dp", "amount", 99);
    if (g_min_dp > 999) g_min_dp = 999;   /* the game's own ceiling */
    g_cheat_dp = 1;
}

static void ActivateStats(void)
{
    IogCheatsMarkUsed();
    SnesRa_SetBlocked(kRaCheats);
    g_min_str = (uint16_t)OptionInt("iog.cheats", "stats", "strength", 0);
    if (g_min_str > 99) g_min_str = 99;   /* the game's own ceiling */
    g_min_def = (uint16_t)OptionInt("iog.cheats", "stats", "defense", 0);
    if (g_min_def > 99) g_min_def = 99;   /* the game's own ceiling */
    g_min_maxhp = (uint16_t)OptionInt("iog.cheats", "stats", "max_hp", 0);
    if (g_min_maxhp > 40) g_min_maxhp = 40;   /* the game's own ceiling */
    g_cheat_stats = 1;
}

static void ActivateRoomRewards(void)
{
    long value=OptionInt("iog.cheats","room_rewards","multiplier",1);
    g_room_reward_multiplier=value<1?1:value>8?8:(int)value;
    IogCheatRatesInvalidate();
    if(g_room_reward_multiplier>1) IogCheatsMarkUsed();
}

/* ---- hold to advance dialogue --------------------------------------------- */

/* Text waits ([FIN] / [WAI], $03:E6A4 / $03:E6D2) act on a NEW press: the
 * edge in $0656, so a held button counts once. While a message is up
 * ($09EC & $2000) and no choice is being asked (COP BE sets $065C = $0F00
 * for its menu and clears it after), the held confirm buttons are let go for
 * one frame in every `g_advance_period`, timed by the NMI counter $36: the
 * next frame is a fresh press and the page turns.
 *
 * Those generated presses belong to the paging, and nothing else. A button
 * whose hold produced one is latched: once the message closes or a choice
 * menu arrives, it is hidden from the game until it is physically released.
 * Otherwise the press that closes a page carries on as a gameplay press (the
 * item button reopens "You're not equipped." or uses the next herb) or
 * confirms a question nobody read. A deliberate tap never crosses a release
 * frame while held, so it is never latched and passes through as before.
 * The pad word here is the game's, after the configured button mapping.
 *
 * A real state load, rewind or reset cannot know what the hands were doing,
 * so after one, every advance button already down is hidden from the game, in
 * play, in a message and in a question alike, until it is physically
 * released: a hand still on A from before the load must not turn the page it
 * lands on or start the paging. This jump mask is kept apart from the paging
 * latch above, which deliberately lets a held button go on paging.
 *
 * Both are saved with the game state (game_rtl.c), so run-ahead and netplay
 * rollbacks restore them exactly; a rollback is not a jump. */
static uint8_t g_advance_period;   /* 0: off */
static uint16_t g_adv_latched;     /* buttons held since a generated press */
/* Bit 15: an advance button is down; low byte: the game's frame counter ($36)
 * when it went down or at the last generated press. */
static uint16_t g_adv_held;
static uint16_t g_adv_jumped;      /* held across a timeline jump: hidden until released */
static bool g_adv_rearm;           /* a timeline jump: take what is held on the next frame */

/* Each page stays up a whole period: the next generated press comes a full
 * period after the button went down or after the previous generated press,
 * counted on the game's own frame counter. A tap (often 4-8 frames) never
 * lasts a period, so it turns one page, as on the console. */
static uint32_t HoldAdvanceFilter(uint32_t in)
{
    if (!g_advance_period || !g_snes) {
        g_adv_latched = 0;
        g_adv_held = 0;
        g_adv_jumped = 0;
        g_adv_rearm = false;
        return in;
    }
    if (g_adv_rearm) {
        g_adv_jumped = (uint16_t)(in & (kPadA | kPadB | kPadY));
        g_adv_rearm = false;
    }
    g_adv_jumped &= (uint16_t)in;              /* released: free again */
    in &= ~(uint32_t)g_adv_jumped;             /* not down, as far as anything below knows */
    const uint32_t adv = in & (kPadA | kPadB | kPadY);
    g_adv_latched &= (uint16_t)adv;
    const uint8_t now = g_snes->ram[0x36];
    if (!adv)
        g_adv_held = 0;
    else if (!(g_adv_held & 0x8000))
        g_adv_held = (uint16_t)(0x8000 | now);  /* just went down */
    const bool paging = Rd(0x09AA) && (Rd(0x09EC) & 0x2000) && Rd(0x065C) == 0;
    if (!paging)
        return in & ~(uint32_t)g_adv_latched;
    if (adv && (uint8_t)(now - (uint8_t)g_adv_held) >= g_advance_period) {
        in &= ~adv;                            /* next frame is a generated press */
        g_adv_latched |= (uint16_t)adv;
        g_adv_held = (uint16_t)(0x8000 | now);
    }
    return in;
}

/* Saved with the game state (game_rtl.c GameStateTail). The first word keeps
 * the paging latch in the A|B|Y bits, where beta 19 and 20 wrote and read it
 * (they load it masked to those bits, so they ignore the rest); the jump mask
 * rides in bits no pad layout of A|B|Y uses, shifted left by 4 (B $0010,
 * Y $0020, A $1000), and bit 15 is a jump taken but not yet applied. Tails
 * from beta 19/20 have those bits clear. The second word is the hold time. */
enum { kAdvJumpShift = 4, kAdvRearmBit = 0x8000 };
uint16_t IogHoldAdvanceStateSave(void)
{
    return (uint16_t)(g_adv_latched | g_adv_jumped << kAdvJumpShift | (g_adv_rearm ? kAdvRearmBit : 0));
}
uint16_t IogHoldAdvanceHeldSave(void) { return g_adv_held; }
void IogHoldAdvanceStateLoad(uint16_t latched, uint16_t held)
{
    g_adv_latched = latched & (kPadA | kPadB | kPadY);
    g_adv_jumped = (latched >> kAdvJumpShift) & (kPadA | kPadB | kPadY);
    g_adv_rearm = (latched & kAdvRearmBit) != 0;
    g_adv_held = held;
}
void IogHoldAdvanceTimelineJump(void) { g_adv_rearm = true; }

static void ActivateHoldAdvance(void)
{
    char v[16] = "normal";
    snes_mod_runtime_feature_option_value_c("iog.enhancements", "hold_advance", "speed", v, sizeof(v));
    g_advance_period = !strcmp(v, "fast") ? 8 : !strcmp(v, "slow") ? 32 : 16;
}

/* In-game settings (iog_settings.c): 0 off, 1 slow, 2 normal, 3 fast. */
int IogHoldAdvanceGet(void)
{
    return g_advance_period == 0 ? 0 : g_advance_period == 32 ? 1 : g_advance_period == 16 ? 2 : 3;
}
void IogHoldAdvanceSet(int v)
{
    static const uint8_t kPeriods[] = {0, 32, 16, 8};
    g_advance_period = kPeriods[v & 3];
}

/* ---- auto-use key items ------------------------------------------------------ */

/* After andrewclunn's Gaia and Time (the auto-use-items patches, the GaiaLabs
 * line of work), done differently: no actor or code is added to the game.
 * Pressing the talk button (A) where a key item you carry does something
 * hands the game an item-button press (B) with that item equipped, for the
 * frames A stays held. The game's own item code ($03:843F table) then runs
 * exactly as if you had equipped it and pressed B, natively; afterwards the
 * item you had equipped is equipped again.
 *
 * The spots are the game's own checks, read from each item's handler: the
 * room ($0644) and the player's tile ($09A6 x, $09A8 y), start inclusive and
 * end exclusive (a subset of the game's area where it is inclusive). The
 * melodies and the hieroglyphs are left out: those are played or chosen on
 * purpose. The talk and item buttons are the ones the game's button type
 * maps (PadForLogical): A and B with Type 1, B and Y with Type 2. */
typedef struct AutoUseSpot { uint8_t item, scene, x0, y0, x1, y1; } AutoUseSpot;
static const AutoUseSpot kAutoUse[] = {
    {0x02, 0x0B, 14, 16, 16, 17}, {0x02, 0x0B, 10, 23, 12, 24},   /* Prison Key, Edward's Castle */
    {0x03, 0x1E, 0x37, 0x12, 0x39, 0x14},                         /* Incan Statue A */
    {0x04, 0x1E, 0x26, 0x15, 0x28, 0x17},                         /* Incan Statue B */
    {0x07, 0x25, 0x0E, 0x19, 0x10, 0x1B},                         /* Diamond Block */
    {0x0A, 0x2F, 0, 0, 255, 255},                                 /* Meat, on the raft */
    {0x0B, 0x44, 15, 22, 17, 25}, {0x0C, 0x44, 15, 22, 17, 25},   /* Mine Keys A and B */
    {0x0E, 0x4C, 22, 12, 24, 15}, {0x0E, 0x4C, 22, 16, 24, 19},   /* Crystal Ball */
    {0x0E, 0x4C, 8, 10, 11, 13}, {0x0E, 0x4C, 8, 14, 11, 17},
    {0x0F, 0x3F, 24, 52, 26, 55},                                 /* Lift Key */
    {0x10, 0x5A, 8, 7, 10, 8},                                    /* Palace Key */
    {0x11, 0x5D, 10, 17, 23, 26},                                 /* Purification Stone */
    {0x12, 0x63, 6, 6, 10, 8}, {0x12, 0x63, 22, 6, 26, 8},        /* Prayer Statue */
    {0x13, 0x66, 35, 8, 38, 10}, {0x13, 0x66, 42, 8, 45, 10},     /* Rama's Statue */
    {0x14, 0x74, 7, 8, 9, 10},                                    /* Magic Powder */
    {0x19, 0x95, 40, 9, 45, 13},                                  /* Tearpot */
    {0x1A, 0xA2, 20, 8, 22, 9}, {0x1A, 0xA2, 46, 18, 48, 19},     /* Mushroom Drops */
    {0x1A, 0xA2, 40, 36, 42, 37},
    {0x1D, 0xAE, 6, 6, 7, 8}, {0x1D, 0xAE, 8, 6, 9, 8},           /* Gorgon Flower */
    {0x1D, 0xAE, 10, 6, 11, 8},
};
static bool g_auto_use;
static bool g_au_latched;          /* talk held since a press was handed over as the item button */
static int16_t g_au_prev_slot = -1; /* what was equipped before, to restore */
static uint8_t g_au_prev_item, g_au_item;
static bool g_au_restore;

static int AutoUseSlot(void)
{
    const unsigned scene = Rd(0x0644), tx = Rd(0x09A6), ty = Rd(0x09A8);
    const uint8_t *slots = &g_snes->ram[0x0AB4];
    for (size_t i = 0; i < sizeof(kAutoUse) / sizeof(kAutoUse[0]); i++) {
        const AutoUseSpot *s = &kAutoUse[i];
        if (s->scene != scene || tx < s->x0 || tx >= s->x1 || ty < s->y0 || ty >= s->y1)
            continue;
        /* Meat only once the villagers on the raft are hungry (flag 02)
         * and not yet fed (flag 03), as Gaia and Time does. */
        if (s->item == 0x0A && ((g_snes->ram[0x0A00] & 0x0C) != 0x04))
            continue;
        for (int k = 0; k < 16; k++)
            if (slots[k] == s->item)
                return k;
    }
    return -1;
}

/* The physical button the game's button type makes produce a logical bit:
 * the remap words at $0DA6 (R, L, B, A, Y, X; the diary's Snd/Buttons tab
 * sets them). Logical $8000 is attack/talk, $4000 item/cancel. Type 1 gives
 * A = $8000 and B = $4000; Type 2 (after a boot) B = $8000, Y = $4000 and A
 * nothing, so a fixed A-to-B swap attacked instead of using the item. */
static uint32_t PadForLogical(uint16_t bit)
{
    static const struct { uint16_t at; uint32_t pad; } kRemap[] = {
        {0x0DAC, kPadA}, {0x0DAA, kPadB}, {0x0DAE, kPadY}, {0x0DB0, kPadX},
        {0x0DA8, kPadL}, {0x0DA6, kPadR},
    };
    for (size_t i = 0; i < sizeof(kRemap) / sizeof(kRemap[0]); i++)
        if (Rd(kRemap[i].at) & bit)
            return kRemap[i].pad;
    return 0;
}
static uint32_t g_au_talk = kPadA, g_au_use = kPadB;   /* the latched pair */

/* A state load, rewind or reset brings its own equipped item: what is noted
 * here belongs to it only while the handed-over item is still equipped. */
static void AutoUseTimeline(void)
{
    static uint64_t generation;
    if (generation == RtlStateGeneration())
        return;
    generation = RtlStateGeneration();
    if (Rd(0x0AC6) != g_au_item)
        g_au_latched = g_au_restore = false;
}

static uint32_t AutoUseFilter(uint32_t in)
{
    if (!g_auto_use || !g_snes)
        return in;
    AutoUseTimeline();
    /* Run-ahead undoes this frame's RAM but not these variables: only follow
     * what the real frame decided. */
    if (RtlSpeculativeFrame())
        return g_au_latched && (in & g_au_talk) ? (in & ~g_au_talk) | g_au_use : in;
    if (g_au_latched) {
        if (!(in & g_au_talk)) {
            g_au_latched = false;
            return in;
        }
        return (in & ~g_au_talk) | g_au_use;
    }
    const uint32_t talk = PadForLogical(0x8000), use = PadForLogical(0x4000);
    if (!talk || !use || talk == use || !(in & talk))
        return in;
    /* Free to act: a player, no menu, no message, movement not locked. */
    if (!Rd(0x09AA) || Rd(0x0644) == 0x00FF || (Rd(0x09EC) & 0x6000) || (Rd(0x09AE) & 0x3800))
        return in;
    const int slot = AutoUseSlot();
    if (slot < 0)
        return in;
    g_au_talk = talk;
    g_au_use = use;
    if (!g_au_restore) {
        g_au_prev_slot = (int16_t)Rd(0x0AC4);
        g_au_prev_item = (uint8_t)Rd(0x0AC6);
    }
    g_au_item = g_snes->ram[0x0AB4 + slot];
    Wr(0x0AC4, (uint16_t)slot);
    Wr(0x0AC6, g_au_item);
    g_au_latched = true;
    g_au_restore = true;
    return (in & ~talk) | use;
}

/* Once the item's message has closed, equip again what was equipped before
 * (if it is still in its slot). */
static void AutoUseFrame(void)
{
    if (!g_snes)
        return;
    AutoUseTimeline();
    if (!g_au_restore || g_au_latched)
        return;
    if ((Rd(0x09EC) & 0x6000) || Rd(0x0644) == 0x00FF)
        return;
    g_au_restore = false;
    const uint8_t *slots = &g_snes->ram[0x0AB4];
    if (g_au_prev_slot >= 0 && g_au_prev_slot < 16 && slots[g_au_prev_slot] == g_au_prev_item &&
        g_au_prev_item) {
        Wr(0x0AC4, (uint16_t)g_au_prev_slot);
        Wr(0x0AC6, g_au_prev_item);
    } else if ((int16_t)Rd(0x0AC4) >= 0 && Rd(0x0AC6) == g_au_item) {
        Wr(0x0AC4, 0xFFFF);   /* nothing was equipped before */
        Wr(0x0AC6, 0);
    }
}

static void ActivateAutoUse(void) { g_auto_use = true; }
int IogAutoUseGet(void) { return g_auto_use; }
void IogAutoUseSet(int on)
{
    g_auto_use = on != 0;
    snes_mod_runtime_persist_feature_c("iog.enhancements", "auto_use", on != 0, NULL, NULL);
}

/* ---- Enhanced world map ---------------------------------------------------- */

/* One switch for everything added to the walkable world map: the filtered
 * plane, the higher camera, destination markers, the minimap, the horizon and
 * the prompt plate. Off is the stock walking view. iog_walkable_world.c reads
 * it every frame, so the in-game settings can change it mid-session. */
static int g_world_map_enhanced;
static int g_edge_hud;   /* iog.graphics/edge_hud, below */

static void ActivateWorldMap(void) { g_world_map_enhanced = 1; }
int IogWorldMapEnhancedGet(void) { return g_world_map_enhanced; }
void IogWorldMapEnhancedSet(int on)
{
    g_world_map_enhanced = on != 0;
    snes_mod_runtime_persist_feature_c("iog.enhancements", "world_map", on != 0, NULL, NULL);
}

/* ---- HD scaling (presentation only) -------------------------------------- */

/* How the picture is scaled up to the screen: crisp square pixels, or the
 * art's edges redrawn smooth, or soft bicubic (present_filter.h). Off: the [Graphics]
 * LinearFiltering setting, as without mods. */
static void ActivateHd(void)
{
    char v[16] = "";
    snes_mod_runtime_feature_option_value_c("iog.graphics", "hd", "filter", v, sizeof(v));
    PresentFilter_Set(strcmp(v, "smooth") == 0 ? kPresentFilter_Smooth :
                      strcmp(v, "soft") == 0 ? kPresentFilter_Soft : kPresentFilter_Sharp);
}

/* A frame callback that must see each frame before anything here writes HP
 * (the HP refill cheat): controller rumble (iog_rumble.c) sets it. */
static SNESModFrameCallback g_hp_observer;
void IogModsSetHpObserver(SNESModFrameCallback callback) { g_hp_observer = callback; }

static void ResetHd(void)
{
    /* The filter is always installed; it does nothing while the period is 0,
     * so the in-game settings can turn it on mid-session. */
    g_advance_period = 0;
    g_run_on = g_auto_run = false;
    g_run_mask = kPadY;
    g_text_speed = -1;
    g_text_active = false;
    snes_mod_register_frame_callback(RunFrame);
    snes_mod_register_frame_callback(TextSpeedFrame);
    g_test_hunt = getenv("IOG_TEST_HUNT") != NULL;
    snes_mod_register_frame_callback(TestHuntFrame);
    g_auto_use = g_au_latched = g_au_restore = false;
    snes_mod_register_input_filter(AutoUseFilter);
    snes_mod_register_frame_callback(AutoUseFrame);
    g_world_map_enhanced = 0;
    g_edge_hud = 0;
    snes_mod_register_input_filter(HoldAdvanceFilter);
    g_cheat_hp = g_cheat_dp = g_cheat_stats = 0;
    g_room_reward_multiplier=1;
    IogCheatRatesInvalidate();
    g_min_dp = 99;
    if (g_hp_observer) snes_mod_register_frame_callback(g_hp_observer);
    snes_mod_register_frame_callback(InfiniteHpFrame);
    snes_mod_register_frame_callback(DpFrame);
    snes_mod_register_frame_callback(StatsFrame);
    snes_mod_register_frame_callback(RoomRewardFrame);
    IogRaReset();   /* RetroAchievements: each launch decides again (plugins follow) */
    PresentFilter_Set(kPresentFilter_Config);
}

/* ---- status display at the screen edges (iog.graphics/edge_hud) ----------- */
static void ActivateEdgeHud(void) { g_edge_hud = 1; }
int IogEdgeHudGet(void) { return g_edge_hud; }
void IogEdgeHudSet(int on)
{
    g_edge_hud = on != 0;
    snes_mod_runtime_persist_feature_c("iog.graphics", "edge_hud", on != 0, NULL, NULL);
}

/* Read at start by the world renderer (IogWorldEnabled); nothing to switch here. */
static void ActivateWideView(void) {}

SNES_MOD_CONSTRUCTOR(register_iog_mods)
{
    snes_mod_register_reset_callback(ResetHd);
    snes_mod_register_presentation_plugin("iog.hd", ActivateHd);
    snes_mod_register_presentation_plugin("iog.wide_view", ActivateWideView);
    snes_mod_register_presentation_plugin("iog.edge_hud", ActivateEdgeHud);
    snes_mod_register_activation_plugin("iog.run", ActivateRun);
    snes_mod_register_activation_plugin("iog.hold_advance", ActivateHoldAdvance);
    snes_mod_register_activation_plugin("iog.text_speed", ActivateTextSpeed);
    snes_mod_register_activation_plugin("iog.auto_use", ActivateAutoUse);
    snes_mod_register_activation_plugin("iog.hotswap", ActivateSwap);
    snes_mod_register_activation_plugin("iog.world_map", ActivateWorldMap);
    snes_mod_register_activation_plugin("iog.cheat.hp", ActivateInfiniteHp);
    snes_mod_register_activation_plugin("iog.cheat.dp", ActivateDp);
    snes_mod_register_activation_plugin("iog.cheat.stats", ActivateStats);
    snes_mod_register_activation_plugin("iog.cheat.room_rewards", ActivateRoomRewards);
}

/* In-game settings (iog_settings.c): 0 infinite HP, 1 DP, 2 stats. */
int IogCheatGet(int which)
{
    return which == 0 ? g_cheat_hp : which == 1 ? g_cheat_dp : g_cheat_stats;
}

void IogCheatSet(int which, int on)
{
    static const char *const kFeat[] = {"infinite_hp", "dp", "stats"};
    if (which < 0 || which > 2) return;
    /* A feature that was disabled at launch did not run its activation
     * plugin. Live enable must use the same authoritative option loading:
     * otherwise Stats silently retains zero minima and DP uses stale99. */
    if (on) {
        if (which == 0) ActivateInfiniteHp();
        else if (which == 1) ActivateDp();
        else ActivateStats();
    } else {
        if (which == 0) g_cheat_hp = 0;
        else if (which == 1) g_cheat_dp = 0;
        else g_cheat_stats = 0;
    }
    snes_mod_runtime_persist_feature_c("iog.cheats", kFeat[which], on != 0, NULL, NULL);
}
