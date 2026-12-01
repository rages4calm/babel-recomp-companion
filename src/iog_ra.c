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
 * (game 945). EMPTY ON PURPOSE: it is filled once the set's memory logic
 * has been reviewed (SNESRECOMP_RA_DUMP_SET writes the definitions), and
 * then holds only the options that really change what an achievement reads
 * or expects. Presentation options and options the set never looks at stay
 * allowed. Entry: {"package", "feature", "<option> is on"}. The NULL row
 * ends the table. */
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
