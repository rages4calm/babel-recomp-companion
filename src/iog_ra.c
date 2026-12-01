/* iog_ra.c -- see iog_ra.h. */

#include "iog_ra.h"

#include <stddef.h>
#include <string.h>

#include "common_cpu_infra.h"
#include "common_rtl.h"
#include "mod_runtime.h"
#include "snes/snes.h"
#include "snes_ra.h"

#include "iog_cheat_rates.h"
#include "iog_i18n.h"
#include "iog_randomizer.h"

/* GaiaLabs gameplay options that conflict with the RetroAchievements set
 * (game 945). Reviewed December 1, 2026 against the set's 45 definitions
 * (SNESRECOMP_RA_DUMP_SET): none conflicts, so the table is empty.
 * - The no-hit dungeon runs and the boss/scene ones follow $00D4, the scene's
 *   warp-list pointer from scene_warps (ROM $01:8000-$01:A72A); no
 *   gaialabs-mods.bin record writes there, so the shortcuts, South Cape,
 *   Thankful Flower, Blue Journal and slave return leave it unchanged (the
 *   shortcuts are only offered after a dungeon's last room).
 * - Herbs heal fully only raises HP ($0ACE): the runs reset on HP going down.
 * - Pyramid portals move the arrival point and 2x floors only speed; Seven
 *   Wonders reads the room ($0644) and boss HP, not either.
 * - Item stacking: the Jeweler still sets one reward bit per tier ($0A1D)
 *   with the delivered count in $0AB0, which is what his achievements read.
 * Re-check if the set changes. Entry: {"package", "feature", "<option> is
 * on"}; the NULL row ends the table. */
static const IogRaConflict kConflicts[] = {
    {NULL, NULL, NULL},
};

const char *IogRaConflictingOption(int (*enabled)(const char *package, const char *feature))
{
    if (!enabled)
        return NULL;
    for (const IogRaConflict *c = kConflicts; c->package; c++)
        if (enabled(c->package, c->feature) > 0)
            return c->reason;
    return NULL;
}

/* Text is the one language the set was written against: English, the
 * original script or the GaiaLabs Retranslation (both run on the USA ROM).
 * A European ROM's text replaces it with another release's. */
static bool EuropeanText(const char *language)
{
    return language && language[0] && strcmp(language, "original") && strcmp(language, "gaia");
}

const char *IogRaBlockReason(const IogRaSession *s)
{
    if (!s)
        return NULL;
    if (s->cheats) return IOG_RA_CHEATS;
    if (s->randomizer) return IOG_RA_RANDOMIZER;
    if (s->apocalypse) return IOG_RA_APOCALYPSE;
    if (s->ngplus_flags & 0x7F) return IOG_RA_NGPLUS;   /* bit 7 alone: a finished file */
    if (EuropeanText(s->language)) return IOG_RA_EURO_TEXT;
    return s->conflict;
}

static const char *s_said;   /* the block this session reported, if any */

void IogRaReset(void)
{
    s_said = NULL;
    SnesRa_SetBlocked(NULL);
}

void IogRaFrame(void)
{
    if (s_said || !g_snes || !g_snes->ram || RtlSpeculativeFrame())
        return;
    const IogRaSession s = {
        .cheats = IogCheatsSessionTainted(),
        .randomizer = IogRandomizerActive(),
        .apocalypse = snes_mod_runtime_feature_enabled_c("iog.apocalypse", "apocalypse_gaia") > 0,
        .ngplus_flags = g_snes->ram[0x0B54],
        .language = IogI18nLanguage(),
        .conflict = IogRaConflictingOption(snes_mod_runtime_feature_enabled_c),
    };
    const char *why = IogRaBlockReason(&s);
    if (!why)
        return;
    s_said = why;
    SnesRa_SetBlocked(why);
}

/* The User-Agent's product name: IllusionOfGaiaCompanion/<VERSION> (<OS>). */
SNES_MOD_CONSTRUCTOR(register_iog_ra)
{
    SnesRa_SetClientName("IllusionOfGaiaCompanion");
}
