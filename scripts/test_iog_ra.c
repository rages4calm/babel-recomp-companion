/* ROM-free fixture for the RetroAchievements blocks. Includes the ACTUAL
 * src/iog_ra.c (the decision, the conflict table, the per-frame check and
 * the User-Agent name); host services are stubs. SnesRa_SetBlocked calls
 * are recorded, nothing reaches the network. */
#include <stdio.h>
#include <stdlib.h>
#include "iog_ra.c"

static uint8_t test_ram[0x20000];
static Snes test_snes = {test_ram, 0, 0};
Snes *g_snes = &test_snes;
static unsigned assertions, block_calls;
static const char *blocked, *client_name;
static bool speculative, cheats, randomizer, apocalypse;
static const char *language = "original";
#define CHECK(v) do { assertions++; if (!(v)) { fprintf(stderr, "FAIL %s:%d: %s\n", __FILE__, __LINE__, #v); exit(1); } } while (0)

bool RtlSpeculativeFrame(void) { return speculative; }
bool IogCheatsSessionTainted(void) { return cheats; }
bool IogRandomizerActive(void) { return randomizer; }
const char *IogI18nLanguage(void) { return language; }
int snes_mod_runtime_feature_enabled_c(const char *p, const char *f)
{
    return apocalypse && !strcmp(p, "iog.apocalypse") && !strcmp(f, "apocalypse_gaia");
}
void SnesRa_SetBlocked(const char *why) { blocked = why; block_calls++; }
void SnesRa_SetClientName(const char *name) { client_name = name; }

static int all_enabled(const char *p, const char *f) { (void)p; (void)f; return 1; }

static void fresh(void)
{
    memset(test_ram, 0, sizeof test_ram);
    speculative = cheats = randomizer = apocalypse = false;
    language = "original";
    IogRaReset();
    block_calls = 0;
}

static bool is(const char *a, const char *b) { return a && b && !strcmp(a, b); }

int main(int argc, char **argv)
{
    const char *which = argc > 1 ? argv[1] : "";
    if (!strcmp(which, "decision")) {
        /* The pure decision: one plain reason per case, first one wins. */
        IogRaSession s = {0};
        s.language = "original";
        CHECK(IogRaBlockReason(&s) == NULL);
        CHECK(IogRaBlockReason(NULL) == NULL);
        s.language = "gaia"; CHECK(IogRaBlockReason(&s) == NULL);   /* GaiaLabs Retranslation: USA ROM */
        s.language = NULL; CHECK(IogRaBlockReason(&s) == NULL);
        s.language = ""; CHECK(IogRaBlockReason(&s) == NULL);
        const char *euro[] = {"es", "fr", "de", "it"};
        for (int i = 0; i < 4; i++) { s.language = euro[i]; CHECK(is(IogRaBlockReason(&s), IOG_RA_EURO_TEXT)); }
        s.language = "original";
        s.ngplus_flags = 0x80; CHECK(IogRaBlockReason(&s) == NULL);   /* a finished file is not New Game+ */
        s.ngplus_flags = 0x81; CHECK(is(IogRaBlockReason(&s), IOG_RA_NGPLUS));
        s.ngplus_flags = 0x01; CHECK(is(IogRaBlockReason(&s), IOG_RA_NGPLUS));
        s.ngplus_flags = 0x7F; CHECK(is(IogRaBlockReason(&s), IOG_RA_NGPLUS));
        s.ngplus_flags = 0;
        s.apocalypse = true; CHECK(is(IogRaBlockReason(&s), IOG_RA_APOCALYPSE)); s.apocalypse = false;
        s.randomizer = true; CHECK(is(IogRaBlockReason(&s), IOG_RA_RANDOMIZER)); s.randomizer = false;
        s.cheats = true; CHECK(is(IogRaBlockReason(&s), IOG_RA_CHEATS)); s.cheats = false;
        s.conflict = "an option is on"; CHECK(is(IogRaBlockReason(&s), "an option is on")); s.conflict = NULL;
        s.cheats = s.randomizer = s.apocalypse = true; s.ngplus_flags = 1; s.language = "es";
        CHECK(is(IogRaBlockReason(&s), IOG_RA_CHEATS));
        /* Every reason is one short plain line. */
        const char *all[] = {IOG_RA_CHEATS, IOG_RA_RANDOMIZER, IOG_RA_NGPLUS, IOG_RA_APOCALYPSE, IOG_RA_EURO_TEXT};
        for (int i = 0; i < 5; i++) CHECK(strlen(all[i]) < 100 && !strchr(all[i], '\n'));
    } else if (!strcmp(which, "conflicts")) {
        /* The GaiaLabs conflict table is empty until the set is reviewed:
         * no option blocks, whatever is enabled. */
        CHECK(IogRaConflictingOption(all_enabled) == NULL);
        CHECK(IogRaConflictingOption(NULL) == NULL);
        CHECK(kConflicts[0].package == NULL);
    } else if (!strcmp(which, "frame")) {
        /* Clean session: nothing is said. */
        fresh();
        for (int i = 0; i < 10; i++) IogRaFrame();
        CHECK(block_calls == 0 && blocked == NULL);
        /* New Game+ appears in WRAM (a continued NG+ file): blocked once,
         * and it stays blocked even if the byte changes back. */
        test_ram[0x0B54] = 0x81; IogRaFrame();
        CHECK(block_calls == 1 && is(blocked, IOG_RA_NGPLUS));
        test_ram[0x0B54] = 0; IogRaFrame(); IogRaFrame();
        CHECK(block_calls == 1 && is(blocked, IOG_RA_NGPLUS));
        /* A finished file alone is not a block. */
        fresh(); test_ram[0x0B54] = 0x80; IogRaFrame(); CHECK(block_calls == 0);
        /* Each reason, live. */
        fresh(); cheats = true; IogRaFrame(); CHECK(is(blocked, IOG_RA_CHEATS));
        fresh(); randomizer = true; IogRaFrame(); CHECK(is(blocked, IOG_RA_RANDOMIZER));
        fresh(); apocalypse = true; IogRaFrame(); CHECK(is(blocked, IOG_RA_APOCALYPSE));
        /* Switching to a European ROM's text mid-session (Ctrl+L). */
        fresh(); IogRaFrame(); CHECK(block_calls == 0);
        language = "fr"; IogRaFrame(); CHECK(is(blocked, IOG_RA_EURO_TEXT));
        fresh(); language = "gaia"; IogRaFrame(); CHECK(block_calls == 0);
        /* Run-ahead's speculative frames never decide. */
        fresh(); cheats = true; speculative = true; IogRaFrame(); CHECK(block_calls == 0);
        speculative = false; IogRaFrame(); CHECK(block_calls == 1);
        /* No game memory yet: nothing read. */
        fresh(); cheats = true; g_snes = NULL; IogRaFrame(); CHECK(block_calls == 0); g_snes = &test_snes;
        /* The mod activation (a new launch) clears the block. */
        IogRaReset(); CHECK(blocked == NULL);
    } else if (!strcmp(which, "user-agent")) {
        register_iog_ra();
        CHECK(is(client_name, "IllusionOfGaiaCompanion"));
    } else {
        CHECK(false);
    }
    printf("PASS %u iog_ra assertions: %s\n", assertions, which);
    return 0;
}
