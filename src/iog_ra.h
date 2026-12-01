/*
 * RetroAchievements for Illusion of Gaia: what turns it off for a session.
 *
 * The framework (snesrecomp runner/src/achievements) runs the rcheevos
 * client in Casual (softcore) only. This game says, in one plain line, when
 * a session is not the game the RetroAchievements set was written for:
 * cheats, a randomizer seed, New Game+, Apocalypse Gaia, the European
 * language ROM text (Illusion of Time), or a GaiaLabs gameplay option that
 * conflicts with the set. A block lasts for the rest of the session.
 */
#ifndef IOG_RA_H
#define IOG_RA_H

#include <stdbool.h>
#include <stdint.h>

/* The reasons, as shown after "RetroAchievements off: ". */
#define IOG_RA_CHEATS     "cheats are on"
#define IOG_RA_RANDOMIZER "a randomizer seed is loaded"
#define IOG_RA_NGPLUS     "New Game+ is on"
#define IOG_RA_APOCALYPSE "Apocalypse Gaia is on"
#define IOG_RA_EURO_TEXT  "a European language ROM is in use (Illusion of Time)"

/* A GaiaLabs gameplay option that changes what the RetroAchievements set
 * reads or expects. */
typedef struct IogRaConflict {
    const char *package, *feature, *reason;
} IogRaConflict;

/* What one session looks like to the decision. */
typedef struct IogRaSession {
    bool cheats;            /* IogCheatsSessionTainted() */
    bool randomizer;        /* IogRandomizerActive() */
    bool apocalypse;        /* iog.apocalypse/apocalypse_gaia enabled */
    uint8_t ngplus_flags;   /* WRAM $0B54: bit 7 finished, low bits New Game+ count */
    const char *language;   /* IogI18nLanguage(): "original", "gaia" or a European code */
    const char *conflict;   /* IogRaConflictingOption()'s reason, or NULL */
} IogRaSession;

/* The reason RetroAchievements must be off for this session, or NULL. */
const char *IogRaBlockReason(const IogRaSession *s);

/* The first enabled option of the conflict table, by `enabled(package,
 * feature) > 0`; NULL when none is. */
const char *IogRaConflictingOption(int (*enabled)(const char *package, const char *feature));

/* The mod activation (each launch decides again): clears any block. */
void IogRaReset(void);
/* After every real frame: blocks the session once a reason appears. */
void IogRaFrame(void);

#endif
