# Illusion of Gaia Companion — handoff

> **November 26, 2026:** the private scratch under `.local` was cut from 141 GB to 5 GB at the owner's request. Most `.local/batch-001/...` evidence paths named below no longer exist. `OPEN-WORK.md` ("Scratch cleanup") lists what was kept and why. The same day the repository dropped the Codex process files: the per-batch logs (`docs/NATIVE-*`, `docs/FRAMEWORK-*`, `docs/VISUAL-FULLGAME-*` and a few others), the cleanup scripts and `.cmd` files, and `contributions/`. They remain in the git history; links to them below no longer resolve.

> **December 1, 2026:** the local achievement system (`src/companion_achievements/`, its browser, launcher page and `docs/ACHIEVEMENTS-INTEGRATION.md`) was removed; achievements are now RetroAchievements, Casual only ([guide](docs/RETROACHIEVEMENTS.md), vendor deltas under "Local deltas to the vendored runner for RetroAchievements" below). Older sections that describe the local system, its audit and `IOG_ACHIEVEMENT_TEST_INPUT` are history.

Updated November 25, 2026. Development version `0.1.0-dev.1`.
Read this first; the completed source audit is [here](docs/BASELINE-AUDIT.md).

Owner priority changed November 13: fix presentation across EVERY zone before
returning to native gaps. Cover widescreen/1.5x, scrolling, Mode1/Mode7,
floor/room bounds, menus and transitions; integrate approved GaiaLabs maps with
Retranslation as built-in main content. Stock USA is the internal reference.
Keep performance checks focused on visible smoothness, not repeated benchmarks.

## Test harness notes (November 27)

The game-driving harness is `.local/batch-001/owner-playtest-4/mark.py`
(one run from a state, with the owner's config and mods) and
`.local/batch-001/latesweep/sweep.py` (staging and checked runs on top of
it). Learned the hard way; each of these once produced a false result:

- `stage_script` writes a preset's story flags exactly: 0x000-0x1FF and
  0x500-0x57F (boss defeats, abilities) set and cleared, 0x200-0x4FF (chests,
  rewards, kills) kept from the base save. It used to only add flags, so a
  boss already beaten in the owner's save stayed beaten. It dumps `staged`;
  check it with `check_staged`.
- A script line is at most 255 characters; a longer `poke` is dropped whole
  without an error. `stage_script` writes in 32-byte pieces.
- `SNESRECOMP_CLASSROOM_PAD_ROUTE` is no longer read: hold buttons with script
  `hold` lines. `dump` takes no frame, so `held_timeline` holds a button
  while dumping every 4 frames.
- `mark.py` strips every `IOG_*`, `SDL_*` and `SNESRECOMP_*` variable from the
  environment; pass them with `--env` (`sweep.mark(env_extra=...)`).
- `sweep.mark` raises on a failed run or a missing snapshot, starts from an
  empty run folder, and `SWEEP_BUILD` picks the build (`frozen-agents` is a
  frozen copy for parallel agents). `not_wide(label)` counts renderer
  fallback from frame 0, entry and exit included.
- Warping straight into a cutscene room can leave the camera somewhere the
  scene never shows (Shira's dream rendered black); enter as the game does
  and walk, or compare with the original 4:3 picture before calling a
  renderer bug.
- The owner's install has Refill HP on: turn `infinite_hp` off with
  `STATESUB` (several edits joined by `||`) when HP matters.

## ACTIVE: Original-based Companion and selected GaiaLabs features

The Original-based Companion is the game build. Integrate the approved
Retranslation, world map and individually selected QoL features into it.
The private received build is a compatibility fixture for testing GaiaLabs
behavior and extracting requirements feature by feature. Its experimental
town maps and warp coordinates are specific to that preview.

[Original integration status](docs/GAIALABS-ORIGINAL-INTEGRATION.md) records
the first dialogue import, walkable world travel, the wider stock Mode 7
destination menu and the Freejia scrolling fix. Private exact-build receipts
are in `.local/batch-001/visual-fullgame-009` and `visual-fullgame-010`.
Batch 011 extends the [ship and Freejia renderer coverage](docs/VISUAL-COVERAGE.md#original-ship-and-freejia-routes)
and raises the Retranslation import to 696 dialogue entries. Its private
receipts are in `.local/batch-001/visual-fullgame-011`. Continue with
unsupported chapter commands and unverified rooms.
Batch 012 verifies the [Diamond Mine elevator, foyer and rescue chamber](docs/VISUAL-COVERAGE.md#diamond-mine)
and extends the Retranslation import to 728 entries with their stock sound
cue. Private receipts are in `.local/batch-001/visual-fullgame-012`.
Batch 013 combines 35 new [Nazca through Watermia visual admissions](docs/VISUAL-COVERAGE.md#nazca-through-watermia),
including Sky Garden backdrop alignment, Palace and Mu water effects,
active Viper and Vampire phases, and Angel Village and Watermia doors.
Its exact receipts and inspected captures are in
`.local/batch-001/visual-fullgame-013`.
Batch 014 adds 52 [Euro through Pyramid visual admissions](docs/VISUAL-COVERAGE.md#euro-through-pyramid)
and tests Sand Fanger's victory and statue ceremony. It also handles Dao's
heat window, Native Village's vertical heat effect and the Pyramid's
one-background layouts. See the visual coverage notes for open issues in
the tested rooms. Private receipts are in `.local/batch-001/visual-fullgame-014`.
Batch 015 adds 40 [widescreen scene admissions](docs/VISUAL-COVERAGE.md#early-rooms-pyramid-and-late-story),
plus the Sky Garden crash's Mode 7 color effect. It also fixes the reported
blue strips beside Babel's rooftop and the fog seam in the Jeweler's Mansion.
Private receipts are in `.local/batch-001/visual-fullgame-015`.
Batch 016 covers the [Babel rematches, Great Wall ceremony and ending](docs/VISUAL-COVERAGE.md#babel-rematches-great-wall-ceremony-and-ending).
It fixes the Great Wall post-ceremony alignment and widens the sea around
the Adrift raft. Private receipts are in `.local/batch-001/visual-fullgame-016`.
Batch 017 extends the [opening and dream presentation](docs/VISUAL-COVERAGE.md#opening-dream-and-great-wall).
It also fixes the original-field parallax mismatch in the upper Great Wall.
Private receipts are in `.local/batch-001/visual-fullgame-017`.
Batch 018 separates [radar and scenery-map rendering](docs/VISUAL-COVERAGE.md#radar-inventory-and-connected-routes)
and verifies remaining connected routes and boss returns. Private receipts
are in `.local/batch-001/visual-fullgame-018`.
Batch 019 adds [explored exit markers, extended travel verification and boss clears](docs/VISUAL-COVERAGE.md#explored-exits-travel-and-boss-returns).
The Pyramid puzzle room also keeps its glyph storage out of the expanded
field. Private receipts are in `.local/batch-001/visual-fullgame-019`.
Batch 020 [verifies 15 travel replays](docs/VISUAL-COVERAGE.md#world-travel-and-connected-story),
fixes the Itory gate and the [clubhouse music restart](docs/MSU1.md#native-selection-and-fallback),
and brings the [GaiaLabs import](docs/GAIALABS-ORIGINAL-INTEGRATION.md#retranslated-dialogue)
to 757 replacements. Private receipts are in `.local/batch-001/visual-fullgame-020`.
Batch 021 [extends the connected routes](docs/VISUAL-COVERAGE.md#angel-village-and-linked-story-routes)
through Angel Village, Watermia, Diamond Mine and the Pyramid-to-Babel story.
The Angel Village entrance clips the green strip below the visible floor.
Private receipts are in `.local/batch-001/visual-fullgame-021`.
Batch 022 adds [discovered chest markers](docs/MAP-SYSTEM-DIRECTION.md#implemented-first-runtime)
to the full local map and extends
[prison, Watermia and Babel routes](docs/VISUAL-COVERAGE.md#prison-watermia-and-babel-continuation).
Private receipts are in
`.local/batch-001/visual-fullgame-022`.
Batch 023 [extends the Great Wall and Babel routes](docs/VISUAL-COVERAGE.md#sand-fanger-babel-and-solid-arm)
through Sand Fanger, the remaining Babel rematches and Gem's Solid Arm
quest. The upper Great Wall sky now stays aligned after the west exit
from the boss area. Private receipts are in
`.local/batch-001/visual-fullgame-023`.
Batch 024 [continues Solid Arm through the ending](docs/VISUAL-COVERAGE.md#solid-arm-through-the-ending)
on Original v27. Private controller replays, pictures and fallback comparisons
are in `.local/batch-001/visual-fullgame-024`.
Batch 025 [fixes the Great Wall approach and stock destination menu](docs/VISUAL-COVERAGE.md#great-wall-approach-and-mode-7-destination-menu)
on Original v28. Controller routes, renderer comparisons and the production
launcher smoke are in `.local/batch-001/visual-fullgame-025`.
Batch 026 [fixes bottom-edge sprites, the lower Great Wall gallery and the
destination-menu closing frame](docs/VISUAL-COVERAGE.md#bottom-edges-lower-great-wall-and-map-dismissal)
on Original v29. Private captures and exact-build receipts are in
`.local/batch-001/visual-fullgame-026`.
Batch 027 [keeps the prison, Babel and Angkor vision transitions at
scale](docs/VISUAL-COVERAGE.md#prison-babel-victory-waves-and-angkor-vision)
on Original v30. Private comparisons and controller receipts are in
`.local/batch-001/visual-fullgame-027`.
Batch 028 [stabilizes the Babel rematches, Ship Dream and Sky Garden
flight](docs/VISUAL-COVERAGE.md#babel-victory-waves-ship-dream-and-sky-garden-flight)
on Original v31. Private controller comparisons and exact-build receipts are in
`.local/batch-001/visual-fullgame-028`.
Batch 029 fixes the [Babel victory setup and the Dao and Solid Arm
mosaics](docs/VISUAL-COVERAGE.md#babel-victory-setup-dao-and-solid-arm)
on Original v32. It also verifies Mode 7 departures to the Mountain Temple,
Dao and South Cape. Private evidence is in
`.local/batch-001/visual-fullgame-029`.
The interrupted video download and superseded test executables were
removed in [visual batch 029 cleanup](docs/PROJECT-CLEANUP.md#visual-batch-029).
Batch 030 repairs [Dark Castoth's defeat, Dao's mosaic window and nearby
transitions](docs/VISUAL-COVERAGE.md#dark-castoth-defeat-and-neighboring-mosaics)
on Original v33. The [GaiaLabs dialogue import](docs/GAIALABS-ORIGINAL-INTEGRATION.md#retranslated-dialogue)
now installs 793 replacements, including returning prompts and fragments.
Private build and replay receipts are in
`.local/batch-001/visual-fullgame-030`.
Batch 031 fixes [four more widescreen intervals](docs/VISUAL-COVERAGE.md#prison-letter-crystal-ring-diamond-mine-and-south-cape-house)
and qualifies a fresh classroom-to-South-Cape route on Original v34. The
[GaiaLabs dialogue import](docs/GAIALABS-ORIGINAL-INTEGRATION.md#retranslated-dialogue)
now installs 821 replacements. Private build, pack and replay receipts
are in `.local/batch-001/visual-fullgame-031`.
Batch 032 fixes [save-resume framing](docs/VISUAL-COVERAGE.md#save-resume-framing-and-connected-route-regression)
and qualifies the cold classroom-to-South-Cape round trip on Original v35.
The [GaiaLabs dialogue import](docs/GAIALABS-ORIGINAL-INTEGRATION.md#retranslated-dialogue)
now installs 833 replacements. Private evidence is in
`.local/batch-001/visual-fullgame-032`.
Batch 033 extends [save-resume framing to nine more rooms and tests both
classroom doors from cold boot](docs/VISUAL-COVERAGE.md#nine-more-restore-layouts-and-both-classroom-doors)
on Original v36. The [GaiaLabs dialogue import](docs/GAIALABS-ORIGINAL-INTEGRATION.md#retranslated-dialogue)
now installs 837 replacements. Private evidence is in
`.local/batch-001/visual-fullgame-033`.
Batch 034 adds [seven save-resume layouts](docs/VISUAL-COVERAGE.md#save-resume-framing-from-diamond-mine-to-babel)
and 14 GaiaLabs dialogue replacements on Original v37. Watermia's birthday
route earned Lance's Letter; the cold route through both classroom doors
matched v36 in its pictures, position and transition timing. The
[read-only achievement audit](docs/ACHIEVEMENTS-INTEGRATION.md) checks forward
state restoration and cheat exclusion. Exact receipts are in
`.local/batch-001/visual-fullgame-034`.
The same checkpoint advances native Mt. Kress actor execution. The isolated
build adds 274 verified Skulker and acid spider contexts with 112 precise COP
frame permissions. The assisted Mushroom Water bridge and wrong-region
control match forced-interpreter gameplay, CPU and device state. The new paths
executed 118,463 instructions across the two replays, displacing 817,866 guest
cycles previously spent in the interpreter. Both earned saves also pass
movement and the inventory round trip at 1.5× with virtual controller input.
The generated selection, build and displacement receipts are private under
`visual-fullgame-034/native-design`. Interpreter fallback remains available.

Original v38 [holds 1.5× scale through the inventory and Sand Fanger's
ceremony](docs/VISUAL-COVERAGE.md#inventory-and-sand-fanger-ceremony-framing)
and raises the GaiaLabs import to 876 chapter replacements. A continuous
v37 replay from the final Dark Gaia form through END also qualified the
story achievement signal with exactly one read-only diagnostic event.

The optional SPC700 pilot adds a narrow Gaia-specific hook to the pinned
SNESRecomp `runner/src/snes/spc.c`, with a private header setting in the
project's CMake build. Standard builds retain the stock SPC interpreter.
The private trial qualified four live timer opcodes during cold startup
and a restored Mt. Kress route with MSU-1 disabled. Paired captures matched
the APU state, scheduler state, and sampled game and graphics data. The
forced-interpreter control retired zero pilot instructions. The ROM-free test
is `scripts/test_iog_native_spc.py`. The private trial and header are in
`visual-fullgame-034/native-design/spc`. The SDK pin
matched upstream main at `22c01ef1`. A separate scheduler mismatch is tracked
in [SNESRecomp #293](https://github.com/RetroPortingToolKit/snesrecomp/issues/293).

Batch 035 uses Original v39. [The new GaiaLabs pack](docs/GAIALABS-ORIGINAL-INTEGRATION.md#inventory-room-titles-and-map-lettering)
adds menu, room and world-map text without relocating the earlier 876 chapter
payloads. [Larai Cliff and the ending](docs/VISUAL-COVERAGE.md#larai-cliff-mist-and-ending-framing)
now hold their intended 1.5× framing across the tested transitions.
The desktop achievement writer passes durable progress and lock tests. A
position-assisted Red Jewel and a prepared Aqueduct fight/revisit verified real
item and room-clear signals in read-only mode. Browser, launcher provider and
notification work remain in [achievements integration](docs/ACHIEVEMENTS-INTEGRATION.md).

The private Kress build adds 101 verified 65816 contexts and retains the
earlier ones. It displaces 149,262 interpreter cycles across the bridge and
wrong-region controls while keeping full guest and device parity. The expanded
optional SPC700 experiment keeps all four original sites and adds 56 guarded
sites across DSP register and voice updates. Bounded cold and Kress tests with
MSU-1 disabled matched the same executable's interpreter for sampled APU and
game state. The private receipts and generated inputs are in
`visual-fullgame-035/native`. Standard builds still select SPC fallback.

Batch 036 uses Original v40. The Companion Status page opens the achievement
browser with a separate detail pane, focused rows, secret ending text and
committed unlock notifications. The launcher reads the native profile.
Controller navigation passed in three window configurations. Progress stays
opt-in during internal QA. v40 also adds five chapter translations, two menu
descriptions and ten prologue cards, and fixes the opening and Dark Space
save presentation. The optional SPC700 pilot covers 886 guarded sites in
the private `visual-fullgame-036/native` build. Cold, Kress and Aqueduct tests
matched sampled interpreter state. Standard builds still use SPC fallback.

Batch 037 integrates 82 additional GaiaLabs chapter declarations for 963 of
1,138, all 124 approved console menu strings, and all 64 named room titles.
Older v40 addresses and payloads remain valid. The timed dialogue keeps
stock wait and choice control. The renderer fixes the first restored frame
in the tested Mode 1 rooms, including the Itory departure, Dao and Dark
Gaia. The private receipts are under `visual-fullgame-037`. This is an
internal candidate. There are 175 chapter declarations still using stock
behavior, and the linked 1.5× controller checks do not qualify a continuous
campaign. Keep the owner playtest selector on the prior build until the
remaining text and full campaign checks are complete.

The follow-up Original v42 candidate adds 19 more chapter declarations
for 982 of 1,138. Its validated callers preserve the Itory ability tutorial
and the Native Village and Angkor choice branches. It also scales the
original Mode 7 destination menu at 1.5×. See the batch 037
`census/combined-v42-residual.json` for the 156 remaining declarations.

Original v43 adds the Jeweler's reward list and three inherited replies
for 990 of 1,138 chapter declarations. The candidate remains internal.
There are 148 chapter declarations outstanding. Exact source, receipts and
the `census/combined-v43-residual.json` remaining-entry list are under
`visual-fullgame-037`.

Batch 038's Original v44 candidate adds 28 chapter declarations, bringing
coverage to 1,018 of 1,138, with all 124 menu entries and 64 named room
titles installed. It fixes the first restored Watermia frame and small
Mode 1 room-edge seams. Keep the owner playtest on hold while the 120
remaining chapter declarations and continuous campaign verification are
open. Exact remaining entries are recorded under
`visual-fullgame-038/dialogue/v44-residual.json`.

The follow-up v45 candidate covers 1,021 of 1,138 chapter declarations.
Three extended ending scripts preserve the original pauses and use
verified on-screen bounds. The earlier Angel Village portrait uses the
same stock backdrop through its separate blend profile. The owner
playtest remains on hold. The current list of 117 outstanding declarations
is in `visual-fullgame-038/dialogue/v45-residual.json`.

Batch 039's v46 adds 11 chapter declarations for 1,032 of 1,138 and fixes
the verified Dark Space, Adrift and Coast mosaic transitions. The renderer
comparison used 7,250 controller frames and retained the original fallback.
The route evidence includes a cold opening, linked play to the Coastal Cave,
six separate chapter connectors and the Dark Gaia-to-credits replay.
Checkpoint-assisted segments remain labelled in the private route receipts.
Continuous campaign qualification is still open. Keep the owner playtest
selector on the previous build. The 106 remaining entries are listed in
`visual-fullgame-039/dialogue/v46-residual.json`.

The v47 follow-up integrates both arrival narrations and the Kara and
Neil branch replies. It covers 1,036 of 1,138 chapter declarations. The
remaining 102 are listed in `visual-fullgame-039/dialogue/v47-residual.json`.
The current candidate stays internal while the remaining localization
and continuous campaign check are open.

Batch 040 added 76 chapter declarations with a new path:
`scripts/gaia_authored_dialogue.py` transcribes the pages, rows and box
sizes GaiaLabs authored and checks each string against a model of the
stock renderer and its script, and `src/iog_authored_dialogue.inc` applies
the rows after every earlier pass. Batch 041 replayed those 76 strings in
their own scenes (61 confirmed; receipts in `visual-fullgame-041/group1`
to `group4`), corrected the five defects the replays found, and moved 563
earlier strings to the authored layout because the stock-window passes had
paged them differently from the source. [The method, the defects and the
limits](docs/GAIALABS-ORIGINAL-INTEGRATION.md#retranslated-dialogue) are in
the integration notes. 1,127 of 1,138 declarations are installed, which
is every one that has text, and 669 rows are authored.

v52 lays the overlay out again: virtual addresses are no longer those of
v47, and a save state made with dialogue open on an older pack will not
resume its text. All 669 authored rows passed the in-game page check
(`visual-fullgame-040/dialogue/engine-pages.py`) on
`visual-fullgame-040/cb-v58a` with `visual-fullgame-041/v60.tsv`. The 593
rows new to batch 041 have not been replayed in their scenes, and
continuous campaign qualification is still open. Keep the owner playtest
selector on the previous build until that is done.

Pack v65 makes the authored layout the first choice for every declaration:
1,098 of 1,133 rows are authored, with GaiaLabs' speaker colours, and the
epilogue and ending cards were replayed in their own scenes
(`visual-fullgame-041/ending`). About 166 stock strings have no GaiaLabs
declaration and stay in the original English. The walkable world map has
one "Enhanced world map" setting (launcher and in-game, on by default);
off is the stock view.

Local delta to the vendored runner (November 25): a frame layer the
OpenGL presenter draws over the scaled frame, used for the status display
and dialogue (`snes_overlay_draw.c/.h`, `desktop/opengl.c`). Carry it
across any SNESRecomp update; upstream's host-overlay extraction may
replace it.

Second local delta (same day): a game-published `hd_frame` no longer needs
the HD MODE 7 setting or a raster-sized presentation
(`desktop/host_main.c`, the gate before the HD capture; four lines in
`desktop/opengl.c`: `g_hd_refused`, `snesrecomp_opengl_hd_refused`, the
`if (g_hd_frame)` test and the refusal flag). The walkable world map's
ground uses it. The smooth (xBR) present filter in
`runner/src/present_filter.*` and `desktop/opengl.c` is also local and
absent upstream.

The current public build is `v0.4.7` (December 12: with the Apocalypse Gaia patch on, the game says on screen that the wide view is off, and the option description says so; issue 12). 0.4.6 (December 7: GaiaLabs' Sky Delivery Man as option iog.gaialabs/sky_delivery, so the runaway laborer's Red Jewel can be collected after Watermia; scripts/build_gaialabs_mods.py sky_delivery, MODS.md). 0.4.5 (December 7: recomplauncher.json adds config and settings, so Window Mode, VSync, HD Mode 7, Volume and RetroAchievements show on RecompLauncher's settings screen; its `new` list is a freshly generated config.ini). 0.4.4 (December 6: recomplauncher.json declares RetroAchievements support and adds a RetroAchievements Sign-In folder button; docs/RETROACHIEVEMENTS.md "Playing through RecompLauncher"). 0.4.3 (December 2: Update replaces the release files inside the same folder instead of installing a `v<version>` folder beside it, issue 11; companion/README.md "Install is in place"). 0.4.2 (December 1: Scaling Soft is a built-in bicubic filter instead of bilinear LinearFiltering; macOS packages are .zip with Unix modes, which RecompLauncher requires). 0.4.1 (December 1: every package, Linux and macOS too, carries recomplauncher.json; 0.4.0's only had it in the Windows zip and RecompLauncher's check showed 0 of 6). 0.4.0 (December 1: RetroAchievements (Casual, game 945) replaces the local achievements, see docs/RETROACHIEVEMENTS.md and src/iog_ra.c; Linux and macOS interpreter packages from `.github/workflows/platforms.yml` and `publish-platforms.yml`, see docs/PLATFORMS.md). 0.3.5 (December 1: controllers only drive the game while its window is in front). 0.3.4 (November 30: RecompLauncher Easy Setup: the player's ROM is a `game` input checked by `rom_identity.txt`'s CRC32 and size, and Play starts `babel-recomp.exe --no-launcher --rom`; a Companion opened by hand inside a RecompLauncher install, which has a `recompdata` folder, does not update itself either). 0.3.3 (November 30: RecompLauncher support: `recomplauncher.json` at the top of every release zip, copied by `scripts/package_release.py`; the launcher's self-update is off when `RECOMPLAUNCHER=1`). 0.3.2 (November 28: auto-run keeps the game's ramp boost, so the Incan Ruins and Diamond Mine ramps work with auto-run on, and holding the run button runs at once). 0.3.1 (November 28: the status display at the screen edges now works at 32:9, HudWideMax 640 -> 800, tested at every supported width and view extent; README links the display showcase). 0.3.0 (November 27) was the first full release, marked Latest; version numbers no longer say beta; 0.3.0 adds controller rumble (hit, death, screen shake; Off/Low/Normal/Strong), the launcher Language choice with README instructions, the Kress spirit ride and comet flight in wide view, the area-map save moved off the frame (no more hitches), and per-frame timers behind -DIOG_PERF_TIMERS; beta 23 closes the open-gap list (see OPEN-WORK "Beta 23"): state-load crash and 4:3 frames fixed, Great Wall/Itory/world-map/castle-floor picture fixes, boss-clear room-reward multiplier, quick-item and auto-use and NG+ fixes, launcher Play fallback and DPI fixes, and the native set ext8 from the continuous campaign; beta 22 adds nine secret achievements (one flag each, set only by that secret; Solid Arm by leaving his lair after seeing him standing), the launcher's Update button (GitHub releases, digest-checked, side-by-side install carrying player data, shortcut retarget, old folder removed) and Controls window (keyboard, controller and shortcut remapping onto keybinds.ini and config.ini [KeyMap]/[GamepadMap]), the Euro arrival ring strip and the HUD following fixed-colour math (Dark Gaia's white-out), Minimal HUD keeping guest writes, the Kress spirit hiding during the inventory close (no lost frame), and the Freejia crash fix also re-uploaded into beta 21; beta 21 adds the GaiaLabs Freejia laborer return (actor records pointed at code in bank $07), the Mt. Kress shortcut (its spirit draws from OBJ name table 1 and copies its own tiles in that combat room) and Minimal HUD (presentation only, off by default), a held button masked across state loads, rewinds and resets, the Angkor shortcut and vision mosaics in the wide view, achievement pause reasons in the view, and stricter continuation and host test runners; beta 20 adds five GaiaLabs script options (Freejia and Angkor shortcuts, South Cape welcome back, Thankful Flower, Blue Journal) assembled by `scripts/gaialabs_asm.py` into free space and reached by moving the stock script's data pointer, so they run in the interpreter, and the hold-to-advance per-page timing; beta 19 adds the GaiaLabs JP Viper, Crystal Ring palette, Pyramid moving floors 2x and Shira's dream without the spotlight (the first option run as relocated script code in the interpreter), the hold-to-advance release latch saved in the state's game chunk, the achievement audit's block of automated runs (`IOG_ACHIEVEMENT_TEST_INPUT` for developer test builds only), the All Red Jewels cheat that never passes 50, three dialogue corrections, and the Classic 16:9, Dark Gaia white-out and Castoth defeat renderer fixes; beta 18 adds the GaiaLabs options package `iog.gaialabs` (JP backgrounds and palettes as in-place ROM data from `i18n/gaialabs-mods.bin`, built by `scripts/build_gaialabs_mods.py`; full-heal herbs; Pyramid portal exit); beta 17 builds with the ext6 native set from the late-game sweep, `sdk-update/ext6/effects/native_continuations.c`, and fixes Native Village falling back while running; beta 16 lets the Jeweler take every stacked Red Jewel at once; beta 15 adds Red Jewel sparkles drawn by the host; beta 14 adds using key items on the spot with A; beta 13 adds auto-run and a text speed setting after andrewclunn's Gaia and Time, with his permission; beta 12 fixes the owner's beta 11 marks: the plane at the 4:3 edges, black blocks on stairs entered mid-pan, stale edge columns under Mu's water wave and the item counter's font; beta 11 fixes the owner's beta 10 marks, listed in OPEN-WORK.md, and its dialogue pack was regenerated from a fresh clone of the pinned Retranslation revision in `.local/iogr-src`; beta 10 makes MSU-1 off by default; beta 9 fixed the sliding basement floor in Edward's Castle and adds the passive diagnostics; beta 8 added interrupt grants for the Mode 7 scroll routine; beta 7 was the first download with the compiled native game code, by the owner's decision, packaged with `--native` from `sdk-update/build`; beta 6 added the optional status display at the screen edges, `iog.graphics/edge_hud`; beta 5 removed the paused Companion menu: Start opens the map, achievements open from the settings; it carries the fixes from the owner's first playtest,
Windows x64). It is the interpreter-only build from
`.local/batch-001/release/build`, packaged by `scripts/package_release.py`
with `--companion` and `--gaialabs`: the Companion launcher, the generated
GaiaLabs dialogue pack and walkable-map data (GPL-3.0, with
`res/release/GAIALABS-NOTICE.md`) and `res/release/START HERE.txt`. No ROM
and no ROM-derived code are in it. For that build the wide view became a
setting, `iog.graphics/wide_view`, on by default and read from
`mods/preloaded/state.toml` at start (`IOG_WORLD_RENDERER` still overrides
it); the walkable-map data is found at `i18n/gaialabs-world-map.bin` beside
the executable; and an automatic window size becomes 1280x720 while the wide
view is on. `.local/batch-001/release/rt.py` runs a staged or unzipped
build on the hidden desktop with no developer variables.

One more local delta to the vendored runner (November 26): `SNESRECOMP_INTERP_RESIDUAL=<file>`
in `runner/src/snes/interp_bridge.c` logs each instruction the interpreter itself runs.
Off unless set; carry it across SDK updates.

Local delta to the vendored runner (November 27, beta 22): the VRAM write-log
hook (`ppu_note_vram_write_log()` in `runner/src/snes/ppu.c`/`ppu.h`) now also
fires for `WriteVramWord`'s 16-bit stores in `runner/src/common_rtl.c` (the
hook's own comment promised every CPU write through $2118/$2119). Minimal HUD
uses it to keep the game's own writes to the hidden HUD rows. Carry it across
SDK updates.

Local delta to the vendored runner (November 27, picture batch): `SnesHdLine`
gained `outside` (`runner/src/snes/hd_jobs.h`); `desktop/hd_gpu.c` passes it
as metadata `m[23]` and the shader's `fetch_index` returns palette index
`outside - 1` for a texel past the edge of a non-repeating map (M7SEL
transparent outside). `src/main.c` sets it to the walkable map's sea index
instead of recolouring palette entry 0, which had also turned the map's own
index-0 texels (the black columns at the east edge, Angel Village) into sea
on the GPU ground only. Carry it across SDK updates. The same batch moved the
frame's HDMA set-up to the frame start in the game's own frame driver
(`src/game_rtl.c`: `GameLatchHdmaChannels` after the NMI, used by
`GameDrawPpuFrame`; `IOG_HDMA_LIVE=1` restores the old reading for
comparisons) and made a state load reset the interpreter bridge's resume PC
(`GameStateLoad`); neither is a vendor change.

Local deltas to the vendored runner from the owner's first playtest
(November 26); carry them across any SNESRecomp update:

- `desktop/host_main.c`: quick save and load slots ask first
  (`RequestStateSlot`, `StateSlotDo`, `StateSlotAnswered`,
  `StateConfirmWanted`; `HandleCommand` routes the slots through it, Autosave
  calls `StateSlotDo` directly; scripts, `SNESRECOMP_RUN_FRAMES` runs and the
  debug server are never asked; `SNESRECOMP_STATE_CONFIRM=1/0` forces it).
  The yes/no prompt gained a hint line, a 250 ms guard (`PromptArmed`), Y/N
  keys and "same key again" (`g_prompt.again`, `opened_ms`, `PromptKey`,
  `SetPadButtonOrFallthrough`). `SramAutoFlush` writes a pending battery save
  before a state load or reset re-baselines.
- `snes_savestate_menu.c`: the browser asks before Load or Save (`s_arm`,
  `confirm_wanted`, `menu_ask`).
- `snes_overlay_draw.c/.h`: `snes_ovl_set_button_draw` (`SnesOvlButtonFn`)
  lets the game draw the overlay's button glyphs, and
  `snes_ovl_frame_layer_peek` lets it edit the frame layer.
- Input editor (November 27, the launcher's Controls window):
  `desktop/mmx_config.c` sets `has_pad_keynameid` when `[GamepadMap]` names a
  controller shortcut (it was declared and read but never set, so
  `SettingsMenu = R3` added R3 and kept LT+R3, and a built-in LT shortcut
  could not be moved or cleared; files that name none behave as before) and
  adds `ConfigCommandName` (declared in `desktop/config.h`).
  `desktop/host_main.c` adds the diagnostic `SNESRECOMP_PAD_PROBE=<frame>[,seat]`
  (`PadProbeKeys`, `PadProbeTick`, `g_pad_probe*`; off unless set): it prints
  each keybinds.ini binding and the guest bits it makes, every `[KeyMap]`
  shortcut, then presses each control of the self-test virtual pad seated as
  that player and prints what reached the guest and which command it resolved
  to, never running a shortcut. ROM-free check of the parsers:
  `scripts/test_input_bindings.py`.
- `desktop/host_main.c` (December 1): `SDL_HINT_JOYSTICK_ALLOW_BACKGROUND_EVENTS`
  is "0" (SDL's default) instead of the inherited "1", so a controller only
  drives the game while its window is in front (a player from RecompLauncher
  reported janky controls; RecompLauncher's guide asks for this). SDL 3.4
  still delivers releases in the background, so no button sticks.
- `desktop/host_main.c`: `snesrecomp_host_seat_gamepad_id(seat)` returns the
  SDL joystick id seated as that player (-1: none, raw joystick); the game's
  controller rumble (`src/iog_rumble.c`) addresses player 1's pad with it.

Local deltas to the vendored runner for the bicubic Soft filter (December 1;
carry them across any SNESRecomp update). Scaling "Soft" was HD scaling off plus
`LinearFiltering` (bilinear), which also turned the GPU world renderer off; it is
now an HD filter of its own:

- `present_filter.h/.c`: `kPresentFilter_Soft = 3` (Set accepts it).
- `desktop/opengl.c`: `kSoftFs`, a 4x4 bicubic (Mitchell-Netravali, B = C = 1/3,
  texelFetch, GL_NEAREST) written for this project (libretro's bicubic is GPL,
  so none of it is used); `g_soft_program`, falling back to the plain program if
  it fails to build. Like Sharp and Smooth it filters 1x frames; frames from the
  GPU world renderer are drawn exactly as before.
- `desktop/host_main.c`: the SDL presenter shows Soft as bilinear.

Game side: `iog.graphics/hd` option `filter = "soft"` (manifest choice), in-game
HD SCALING gains SOFT (BICUBIC) / DIFUSO (BICÚBICO), and the launcher writes
Soft as HD on + `filter = "soft"` + `LinearFiltering = 0`. A Soft stored the
0.4.1 way still reads as Soft and is moved over on the next Apply (tests in
`companion/tests/Program.cs`). Headless captures of South Cape (Wide view and
Original, 1920x1080) gave distinct pictures for Sharp, Smooth, Soft and old
Soft; evidence under ignored `.local/batch-001/soft-filter/`.

Local deltas to the vendored runner for RetroAchievements (December 1; carry
them across any SNESRecomp update). The game now builds the framework's
rcheevos client instead of the Gaia-local opt-out, and the local achievement
system is gone (`docs/RETROACHIEVEMENTS.md`, OPEN-WORK "RetroAchievements
replaces the local achievements"):

- Removed Gaia-local deltas that kept RA compiled out: the top-level
  `set(SNESRECOMP_DISABLE_RETROACHIEVEMENTS ON)`; in `desktop/host_main.c` the
  forced `g_config.retroachievements = false` after the config is read and the
  `gi->achievements = NULL` after `configure_launcher`. The launcher card's
  assignment is now guarded by `RECOMP_LAUNCHER && !SNESRECOMP_DISABLE_RETROACHIEVEMENTS`,
  so an opt-out build (`-DSNESRECOMP_DISABLE_RETROACHIEVEMENTS=ON`, which links
  `snes_ra_disabled.c`) still builds.
- `achievements/snes_ra.c`: triggers with ID 101000001 or higher (the service's
  Hardcore placeholder) are an OSD note, not an unlock; the User-Agent is
  `<name>/<version> (<OS>) <rcheevos clause>` with the name set by
  `SnesRa_SetClientName` (Gaia: `IllusionOfGaiaCompanion`, from `src/iog_ra.c`)
  and filtered to a product token; `SnesRa_Quit(ms)` waits for queued requests
  at exit; a set that finishes loading after `SnesRa_SetBlocked` is unloaded by
  `SnesRa_Frame` before it evaluates a frame; `SNESRECOMP_RA_DUMP_SET=<file>`
  (developers, off unless set) writes the `r=achievementsets`/`r=patch` answer.
- `achievements/ra_http.c/.h`: `RaHttp_Pending` and `RaHttp_ShutdownWithin(ms)`
  (monotonic-clock wait; a request still running is abandoned with its
  completion suppressed under `s_cb_mu`, the worker detached, never joined).
  `desktop/host_main.c` calls `SnesRa_Quit(3000)` at exit instead of
  `SnesRa_Shutdown()`. `snes_ra_disabled.c` gained the two stubs and new status
  text.

The game side of the same fixes: `GameSnapshotPreflight`, `GameStateLoaded`
and `GameHardwareReset` in `src/game_rtl.c` keep the live battery save across
state loads and rewinds (a blank battery adopts the state's copy) and make
Reset boot from the reset vector; `IogToastAboveStatus` in `src/main.c`;
`OverlayButton` in `src/iog_settings.c`.

SNESRecomp was updated on November 25 from `22c01ef1` to upstream main
`627b2f27` (96 commits) by a three-way merge of the vendored tree against
the old pin: 57 files taken from upstream, 37 added, 22 merged textually and
14 merged by hand (`runner/src/desktop/host_main.c` had 25 hunks). Every
local runner change listed above was carried: the frame layer, the
`hd_frame` gate (now also skipped while upstream's hi-res dot scale is 2),
the xBR present filter, the settings menu and companion keys, the live
layouts and the controller defaults. `framework_pins.txt` records the new
pin. `pre-snesrecomp-update-e70229f` is a local tag on the last commit
before the merge.

Three things to know after the update:

- Upstream added a true hi-res (512-dot) surface under names the Babel 4x
  Mode 7 buffer already used. The local ones are renamed: `m7hdBuffer`,
  `m7hdPitch`, `m7hdLine` in the PPU, `g_m7hd_pixels` and
  `ComposeM7HdFrame` in the host. `hiresBuffer`, `hiresPitch`,
  `hiresLines` and `ComposeHiresFrame` are upstream's.
- `runner.cmake` now refuses generated dispatch files without
  `g_aot_resume_count`, so native graphs made before the update no longer
  configure. The graph was regenerated with the recorded command of
  `native-016/graph-world-v1` into `.local/batch-001/sdk-update/graph`
  (415 roots, 1,339 variants, 1,229 AOT-eligible; before: 1,333 and 1,248).
  November 26: four `exit_mx_variant` lines in `recomp/bank03.cfg` (and in
  the graph's prepared cfg) restore return proofs the updated analyzer lost;
  the graph now has 1,358 variants, 1,262 AOT-eligible. `graph-pre-declare`
  is the graph before that, `sdk-update/declare.py` the script that found
  the four. `OPEN-WORK.md` has the measurements.
  The same day the native step set grew by 8,494 contexts: the build
  directory's `IOG_NATIVE_EFFECTS_SOURCE` is now
  `sdk-update/ext5/effects/native_continuations.c` (`ext4`, which had the interrupt grants from `grant.py`, plus 996 contexts from the owner's first diagnostics; before:
  `visual-fullgame-035/native/kress-next-effects`). `sdk-update/extend.py
  RESIDUAL.json OUTDIR [BASE-CONTEXTS]` makes the next one.
  The build directory is `.local/batch-001/sdk-update/build`;
  `sdk-update/mk.py LABEL [--play]` builds the working tree there and links
  `visual-fullgame-041/cb-LABEL`. The older `build-tree.py` and
  `build-play.py` link against the pre-update graph and must not be used
  for new builds.
- Save states written by the pre-update builds still load.

Checked against a pre-update build of the same source (`cb-wsl2` against
`cb-sdk0`): the 198-scene entry survey is identical frame for frame; of 142
route and staging replays (288,480 frames, including three cold boots, game
over, the raft, the ending and the credits) 133 are identical and nine differ
only by a scene finishing its load one or two frames earlier or later, with
the same sequence of states, scene changes and end positions; 1080p GPU
captures of a room with the status display and of the play build are
pixel-identical; the walkable world map draws its ground on the GPU; the
in-game dialogue page check gives the same result for 27 sampled strings.
Native code still carries about 99.9 percent of CPU cycles. The ROM-free
tests pass except `test_native_continuations` and `test_iog_map_controller`,
which fail the same way before the update; four more need a ROM or a build
directory and were not run. v42 has not been played by a person.

The current Original test launcher is `Play Original 1.5x Test.cmd` in
`.local/batch-001/visual-fullgame-009`. It selects `babel-originalv5.exe`.
The main Original playtest launcher is `Play Original Walkable World Map.cmd` in
`.local/batch-001/visual-fullgame-010`. Since the SNESRecomp update it selects
`visual-fullgame-043/babel-original-v42.exe` (built by `sdk-update/mk.py
sdkplay --play`, real host) and dialogue pack `dialogue-v71.tsv`,
forces the Enhanced world map on (`plainmap` as the first argument turns
it off) and continues the isolated test profile's save. The profile's mod
manifest was left as it is, so the enhancement is set by the launcher
there, not by the in-game toggle. `Play Original v41 Rollback.cmd` selects
the last pre-update build, `visual-fullgame-042/babel-original-v41.exe`.
`Play Original v40 Rollback.cmd`
selects batch 036's `babel-originalv40kress.exe` and its private cards
pack. The v41 build ran 620 frames in six scenes and gave a correct 1080p
world map capture; it has not been played by a person. The test executable has the
required `i18n/structure.txt` alongside it. `Play Original v39 Rollback.cmd`
selects the previous build and interface pack. `Play Original v38 Rollback.cmd`
selects the prior build and its dialogue-only pack. `Play Original v37 Kress Rollback.cmd`
selects the previously tested Kress build. `Play Original v37 Pre-Kress
Rollback.cmd` selects the dialogue and visual build before the Kress changes.
`Play Original v36 Rollback.cmd` selects the earlier build. Hold Down from the initial Itory
departure checkpoint to leave town. On the map, follow the destination hint
and press SNES B (the bottom face button by default) at the entrance.
The test profile selects the existing local MSU-1 pack. An SPC save can keep
its current song until the next music change. The v7 receipts cover the owner's
copied map save through South Cape entry and movement at square-pixel 1.5×.
Gaia's keyboard Tab turbo remains. The controller default is empty in both
the runner and launcher through two local source deltas to the pinned SDK
and UI; both still accept an explicitly configured controller binding.
The earlier [batch 004](docs/VISUAL-FULLGAME-004.md) and batch 003 launchers
remain available.
The GaiaLabs compatibility preview is paused. Batch 007 is the last
published preview. Batch 008 harbor findings and controller receipts are
available for reference in `.local/batch-001/visual-fullgame-008`.
[The South Cape room pass](docs/GAIALABS-SOUTH-CAPE-ROOMS.md) continues
[the town renderer](docs/GAIALABS-SOUTH-CAPE.md) through nearby doors.
Both visible classroom exits were verified with controller input at 1.5×.

- Great Wall rooms 82/83/87/88/8A/8B use calibrated scrolling at widescreen/1.5×.
  The room 82 missing scenery and room 8A band phase are corrected. Neighbor
  exits, both movement axes, GPU views and same-scale transition fallback were
  checked. Batch 014 covers the Sand Fanger fight and statue ceremony from
  separate assisted checkpoints. Batch 016 reproduces and fixes the
  return fade and rechecks three connected door routes.
- GaiaLabs world travel uses a calibrated Mode 7 plane around the exact
  received field. Two GPU views and walking/turning were checked. The local
  scenery map remains ours. Select opens controller bindings in both builds.
  The received settings survive restart through a guarded CRC preference file.
- Companion's private integration preview fixes IOGRetranslation issue 37.
  The verified South Cape destination is corrected before the original loader
  stores it. An 850-frame route reached the widened north road and returned to
  the world map by normal movement. The strict reference retains original
  behavior. Earlier failed receipts remain archived. Keep the private received
  image and integration data local.
- Continue coherent Retranslation/content integration, remaining rooms and
  transitions before returning to native gaps. SDK pin 627b2f27 and the
  existing Original native inputs remain in use. The integration preview's
  guest CPU is interpreted. Original and received saves stay isolated.

## Manual-save renderer follow-up — November 13

Historical scope (now superseded): owner restricted this follow-up to the eight manual test saves, not another
native batch or a wider area sweep. Read
[the correction and evidence limits](docs/MANUAL-SAVE-RENDERER-FIX.md).
The updated `.local/manual-test-slots-025/Play Test Saves.cmd` selects
`renderer-fix/babel-background-fix-v2.exe`, SHA
`713f96f3071ce481361e4ab3ec6bc1e9092d64a0f14b6973504df6e0e7631cf4`.
Original-view and prior-build launchers remain alongside it. States/settings,
owner installation and qualified025 inputs are unchanged.

- Five scene models only: Great Wall85, Sky Garden4F, Viper55, Solid ArmEA,
  PyramidCC. Fix secondary map repetition and host-camera parallax; retain EA's
  uploaded animated ring. Correct the projected uploaded-cell source row too.
- Final 48 movement/menu/attack pairs plus eight settled transition/arena/Aura
  pairs pass sampled guest memory, PPU and original-field equality; 10,080 CPU
  frame boundaries match. Eight actual NVIDIA1080p smooth/1.5x views and full
  directional/settled picture sheets inspected. No campaign/boss-victory claim.
- Actual-title synthetic module harness:4,008,421 checks; removed-repeat and
  wrong-source-row faults rejected. No CPU/context, vendor or generated changes.
- Intermediate v1 missed the Viper seam and is NOT selected. Final v2 receipts
  `REPLAY-v2.json`, `SETTLED-v2.json`, `CPU-BOUNDARIES-v2.json`, `GPU-v2.json`,
  `unit-world-v2/receipt.json`, `build-v2.json`, `LAUNCH-UPDATE.json` are private.
- Issue5 records this Companion defect. Prior central-field/native checks missed
  bad expanded scenery: they must not be restated as full visual qualification.
  `AGENTS.md` now requires whole-view visual checks at actual player settings
  alongside native testing. Other areas and remaining native gaps resume later.

## Qualified continuation — batch 025

Source baseline `672b153689d97fdfd238956c853817f971cff8b2`; private executable
`194d65974e55cdc90e56e3b0780885e7bc1f0986d255ad1e40ec2eb8d4b097ee`.
Read [batch 025](docs/NATIVE-BATCH-025.md). Reuse immutable 016 graph and single 018
build; owner `build/` stays 005. No installation, release, graph regeneration or
benchmarks. Keep current scratch `.local/batch-001/native-025` intact.

- Adds 887 exact physical contexts: 884 script/actor/boss plus three RDNMI
  acknowledgements. Old 78,449 ROM/twelve WRAM rows remain, total 79,348. All 887
  observed across fresh 185, 2,452,003 instructions/12,337,381 cycles. New 396 frame
  grants for COP/RTI, zero new NMI; all new scopes scheduler 1. ACK0frame/0NMI.
- Only title policy/driver plus ROM-free tests change. All 524 compiled production
  sources, interpreter/bridge/emitter/poll/ABI/saves/runtimeguards unchanged.
  Five forbidden RDNMI PC list remains, with explicit exceptions ONLY physical
  828049/8053/8195 M1X0E0/LDAaf104280/scope 1/noNMI. Other aliases/modes/shapes/
  owners refused; two original poll sites unchanged. Four AOT barriers, 20 mutable
  culling bytes and old 4,084 ROM/four WRAM NMI grants remain. Default-off switches,
  interpreter/reference and old lookup retained. Generated source stays private.
- Fresh 185: 370 captures/1,356,600 frames/3,114 sets PASS. Same 185 interpreter
  13,767,490→1,430,109 (**89.612420% less**), native guest 99.994153%. Every old
  ROM/WRAM per-site count exact, every new site's interpreter decrease equals its
  native work. Earlier 105/129/148/171 now 99.997673/99.997316/99.996443/99.994562%;
  their new work is ACK3 only, not the 884 script contexts. Separate denominators.
- Final 195: 390 captures/1,415,200 frames/3,200 sets PASS, native guest 99.989589%.
  NEW 10: 20 captures/58,600 frames/86 sets, 43 exact 256 fields/2,465,792 pixels;
  separate 99.891208%. Solid Arm upper/left/right, Water bridge/refusal, fourth
  platform, genuine Powder handoff/refusal, Shadow sink/abort. Shadow 0x24 is
  disclosed inventory assistance; form 2 is earned. No enemy/outcome pokes. New
  Kara handoff is narrow, not free-control proof. All OLD 80 semantics freshly pass.
- Source 20 attempts/63,700 actual frames, all failures retained. Original 14
  goals 9 met/5 unresolved (Aura2, Mine2, strictKara freecontrol), plus separately
  defined narrow n07 fixture. No further source loops. Earlier castle/Euro exit
  approaches remain unqualified. No campaign/full-native/SPC/host-speed claim.
- Fresh 8 ACK core tests: 9,576 REF/native pairs/443,764 checks, four activated
  skip-read faults rejected;13 title-policy/8 alias/5 actor pass. Prior SDK 972/2skip and
  priorMode7eight REUSED_NOT_FRESH; old 786 SDK+Mode 7test byte-exact, current 788
  sources/990 collection only. No full-suite rerun. Private fixture/namespace/unit
  failures preserved with versioned fixes, not upgraded or reported upstream.
- RawSPC host observer/info differences:185=1,554/18,195=1,597/18; NEW 10=43/0.
  Same fullCPU/device/executedAPU/port-order/state/PCM/queue criteria; raw values
  unnormalized. No new masks, global beam/continuous-SPC/hardware waveform claims.
- Renderer 25/83,500f PASS, including original lesson/both doors/town/combat/boss
  and original Mode 7 field/padded fallback; no new admissions/61-format refresh.
  MSU opening 4,400f + NVIDIA 1080p xBR/1.5x 240f pass, seed/image byte-exact 024,
  oldcold perPC exact; ACK3 executes 12,148 instructions/60,740cycles. Latest
  `native-025/Play Original Classroom.cmd`, no owner installation changes.
- Corrected localdisk ledger1643c95d has 10 independent literal guards, unchanged
  9GiB hard cap. Initial 1025 namespace-copy bug retainedFAILED, corrected before
  more sources; first 16.1MBsource stayedbelowintendedcap. Original allocation
  gateFAIL retained; immutable firstpair passed comparable readback, only other 184
  ran onresume, no replay. Source/candidate combined 896MiB, root actual 536,356,997B.
  Current ledger closes 0reservations belowhard; no further captures scheduled.
- Cleanup 45,121 files/13,564,669,962 logical/4,432,448,528 reported last-link bytes,
  zero locks/errors, no archive/CMD. Retired old 024 native 185+renderer 25 raw after
  final195/OLD 80/new 10/root 25/MSU/reader releases. Keep 3,402 info JSON/allmetadata/
  failures/scouts/states/seeds/source/owner 39/PCM28/compact 15/masters/graph/current 025
  and ENTIRE 021 renderer 44. Retired raw unavailable as goldens.
- Official SDK 80a41241/Gaia e825dddde/RomAtlas b9ae425 unchanged at finalreadback;
  issues 265/285 open 0 comments. Qualified Python 3.14.10/Clang 22.1.8/CMake 4.4.5/
  Ninja 1.13.2 retained; RomAtlas qualifieddecoder reuse, no new-mainbuild claim.

NEXT primary: `counter-audit-additions/combined195-v1/remaining-union-v2.json`
SHA90f435ea964d8635434500dee8ec9fbbe8c06e0d0bcec0b6d1fc75859ce4d717.
2,664,242 interpreted cycles: old registered causeUNKNOWN1,460,737; unregistered
ROM/mode 1,059,735; mutable actor 127,504; ACK registered causeUNKNOWN15,715;
SP 316/actorSP194/reset30/othernew884refused8/actorunknown3. Biggest unregistered
8B9C7F/8C/BA M0X0:205,872/123,612/123,252cycles. Opcode/source/owner not qualified;
do not infer from address. Registered categories are not causal telemetry.
Keep185rank `native-gap/remaining-full185-v1.json` (1,430,109cy) and 105/129/148/171
separate. Retain runtime guards/fallback; qualify source/passive cause evidence.
No repeated benchmarks, raw comparisons, SDK execution or graph regeneration.

Primary proofs: final185 d7e51e15, final195v2 66bc2deb, NEW 10v2 5a2dd13c,
OLD 80 43b004c3, sourcef9271937, engine d3f8b194, ACK corec76b1098, generated
preservation, critical22/Mode 7/MSU, correctedledger/retirement final receipts.
First failed allocation and private failures remain failed; metadata-onlyv2
supplements bind actual producer/function lineage without redoing raw analyses.

## Previous qualified continuation — batch 024 (historical)

Batch 025 retires its passed native185 and renderer25 raw after replacement proof.
Source, metadata, failures, scouts and states/seeds remain. Original retention and
next-work instructions below are historical and superseded by current 025 above.



Source baseline `cc984267df0d98ba5a8c68e678e4434520a23535`; private executable
`172ff8743f08c0edc02abf54bc2c5fefefa09385b65251d75201d50765dea1aa`.
Read [batch 024](docs/NATIVE-BATCH-024.md). Reuse immutable 016 graph and single 018
build; owner `build/` stays 005. No install, release, graph regeneration or CPU
benchmark. Current scratch `.local/batch-001/native-024` stays intact.

- Adds 3,350 exact physical ROM/mode contexts: 2,434 from old 171 and 916 from new
  travel/Quit source cases. All 3,324 observed additions execute 19,237,441 native
  instructions / 70,700,566 cycles across 185. 26 unobserved additions get no credit.
  Old 75,099 ROM/twelve WRAM rows remain; total 78,461. New 892 frame grants,
  scheduler scopes only, zero new NMI. Capacity 131,072, old 4,084 ROM/four WRAM NMI
  grants, four AOT barriers, five RDNMI exclusions and 20 mutable culling bytes stay.
- Production engine/generator/policy/524 compiled inputs unchanged. All guards,
  old lookup, interpreter/reference, ABI and save layouts remain. Native switches
  default off. Generated C and validation inputs remain ignored/private.
- Fresh 171: 342 captures/1,220,600 frames/2,756 sets PASS. Interpreter 35,838,335→
  9,882,279 (**72.425396% less**); native guest 99.954906%. Each new site's former
  interpreter decrease equals native work; all old per-PC counts exact. Earlier
  105/129/148 stay unchanged; those denominators are not rewritten.
- Combined 185: 370 captures/1,356,600 frames/3,114 sets PASS; 99.943708% native
  guest CPU. NEW 14 separate 99.847186%, 179 exact 256 fields/10,264,576 pixels.
  Original rotating travel/Quit executes all 916 source additions. Other 12
  quest/phase cases add functional coverage with zero new 3350 coverage credit.
  Ring/refusal, Stone, Teapot, Viper callbacks, Solid Arm lower fan, three-crystal
  control and narrow Aura lifecycle pass. OLD 66 semantics freshly pass. No enemy
  outcome pokes; prerequisite flags/inventory/teleports/player stats disclosed.
- Four source goals remain unresolved: Solid Arm upper claw, fourth platform,
  castle and Euro exits. Aura combat/earned unlock remains unproved; narrow
  activation is not that proof. 27 source attempts/106,798 frames retained,
  including failures; source-baseline runs are not fresh candidate execution.
- RawSPC host stamps/info differences remain: 171=1,377/17; 185=1,554/18.
  Unchanged executed-APU/CPU-port-order/full-state/PCM/queue criteria. No new
  masks, global beam, continuous-SPC-state or hardware-waveform claims.
- Eight fresh focused real-Snes word-I/O tests PASS: 3,552 REF/native pairs,
  167,044 checks, four activated masking-fault rejections. Prior SDK 972 passed/
  two skipped/zero warnings is reused, NOT fresh; all 786 old source files exact.
  New 982-test collection is not full-suite execution. Private fetch observers
  remain failed/limited (607 owner keys); no complete MMIO/ownership proof claim.
- Renderer 25 captures/83,500 frames PASS: critical 22 plus new Mode7 triple.
  Lesson/both doors/town/combat/boss/unsupported controls and original Mode7 pixels
  retain fallback. No new formats/admissions. Keep entire 021 renderer 44.
  Cold MSU 4,400f + NVIDIA 1080p xBR/1.5x 240f PASS, seed/image byte-exact 023.
  Opening executes zero new 3350 contexts: regression only. Latest test helper:
  `native-024/Play Original Classroom.cmd`; owner installation unchanged.
- Official SDK 80a41241/Gaia e825dddde current at final readback; issues 265/285
  open. RomAtlas b9ae425 data-only delta; qualified decoder reused, not rebuilt
  main. Python 3.14.10/Clang 22.1.8/CMake 4.4.5/Ninja 1.13.2 retained.
- Cleanup 42,421 files/12,443,866,688 logical/5,425,289,728 reported last-link
  bytes, zero locks/errors; no retry CMD/archive. Retired old 023 native 171 plus
  old 023/022 renderer 22 each and 235 old SDK outputs after replacement/readers.
  Keep 3,170 historical info JSONs, all source/metadata/failures/states/seeds,
  owner 39/PCM28/compact 15/masters/graphs/current 024 and entire 021 renderer 44.
  Retired raw is unavailable as a golden. Current 024 storage below 9 GiB hard
  cap with zero reservations; no further captures scheduled.

Next primary input: `counter-audit-additions/combined185-v1/remaining-union-v1.json`.
13,767,490 interpreted cycles: guarded RDNMI 9,679,040, unregistered ROM/mode
2,672,069, old registered/refused 1,178,672, mutable actor 127,488, new registered/
refused 109,752, unsupported SP 258, actor SP 178, reset 30, unknown actor 3. Biggest
unregistered frontier 88F9DC/88F9C0/88F9C2/88F9CA has unqualified opcode/source/
owner identity; do not infer from the address. Refusal categories do not capture
instance causes. Investigate source/passive causal evidence and retain guards.
Keep 105/129/148/171 ranks separately. Native SPC/campaign/renderer work remains.
Do not repeat games/benchmarks/audits without changed source or material failure.

Primary private receipts: `FROZEN-ENGINE-PROOF.json`, `FROZEN-EFFECTS-RECEIPT.json`,
`core-tests-mode7/FINAL-MECHANISM-RECEIPT.json`, final 171/combined 185 independent
audits, NEW 14 independent audit, inherited OLD66, renderer critical/Mode 7 and
MSU/GPU receipts, and exact cleanup final receipts. Failed diagnostic receipts
remain failed. Historical retention and next-work sections below are superseded.

## Previous qualified continuation — batch 023 (historical)

Batch024 retires its passed native 171 and renderer 22 raw after replacement proof.
All source, metadata, failures and seeds stay; historical receipts remain unchanged.
Its original retention/next-work instructions below are superseded by024.



Source baseline `58411f46ec4a6eeca66baf8fda93ed3eb1860b68`. Exact private candidate:
`fff8e726b3dff92ec5b04a34b32334c36808e95e1ed96fc50f4bb582660c01b8`.
Read [batch 023](docs/NATIVE-BATCH-023.md). Reuses the single batch-018 build tree
and immutable batch-016 graph. Owner `build/` remains 005; no installation,
release, graph regeneration or CPU benchmarks.

- Adds 9,576 exact physical ROM PC/mode contexts, including 371 immutable actor
  contexts. All old 65,523 ROM plus twelve WRAM entries remain: **75,111 total**.
  Scheduler scopes only, 1,322 new frame permissions, zero new NMI grants. Old
  4,084 ROM/four WRAM NMI grants, four whole-function barriers and five RDNMI
  exclusions remain. Instruction spans touching any of twenty live culling
  operand bytes are excluded in all four aliases.
- Internal capacity is 131,072. Host slot IDs/legacy page starts are 32-bit;
  page IDs/counts remain 16-bit within their bounds. The entire bridge executable
  except this exact capacity migration is unchanged. Public ABI, save layouts,
  metadata validators, dispatch, owners, exclusions, events, bus retirement,
  interpreter, poll and title activation remain. Fallback and old lookup stay;
  native switches default off.
- Independent fresh **148 pairs / 296 captures / 869,400 frames / 2,414 sets**
  pass. Of 9,576 new contexts, 9,570 execute 1,762,752 instructions / 6,743,513
  cycles; six unobserved contexts get no execution credit. All 371 immutable
  actor contexts execute 1,259,719 instructions / 4,302,945 cycles (a subset).
  Every old ROM/WRAM per-site count, NMI/poll count and CPU/master total is exact.
  Every new site's former interpreter decrease equals its native work.
- Same 148: interpreter 13,424,794→6,681,281 (**50.231780% less**), native guest
  CPU 99.958031%. Same 129: 9,519,673→5,122,822, native 99.960039%. Same 105:
  4,232,373→3,893,264, native 99.959761%. These separate denominators measure
  guest CPU coverage, not project completion, host speed, native SPC or campaign.
  SPC700 remains interpreted.
- NEW23: 46 captures / 351,200 frames / 342 sets, 171 original-256 fields /
  9,805,824 exact pixels PASS. Earned Wind/tile/reset, lithographs/Jackal,
  correct/wrong hieroglyphs, Angkor/Gorgon, fifty-vs-forty-nine jewel entry,
  genuine post-Vampire wires/timeout-dud and Earth Quaker kill/control. Original
  outcome writers; disclosed setup assistance, no enemy/outcome/actor pokes.
  Aura p23/p24 remain unresolved/unqualified; no inferred engine bug. Source
  exploration closed at 43 attempts / 301,928 frames, including failures and
  9,750 primer frames. Final combined171: 342 captures/1,220,600 frames/2,756 sets;
  added23 native guest 99.513670%, combined171 99.836466%.
  The broader routes expose additional interpreter work; matched148 is unchanged.
- Inherited OLD24/OLD19 semantics freshly pass. Retained148 has 1,206 raw SPC host-tag
  and seventeen cached-beam info differences remain, unnormalized, under unchanged
  executed-APU/CPU-port-order/full-state/PCM/queue criteria. Expanded171 has 1,377
  host-tag differences and seventeen info differences. No new masks/waivers,
  global beam, continuous SPC-state or hardware-waveform equivalence claims.
- Full SDK: **972 passed, two skipped, zero warnings**, 786 source files unchanged.
  Title-policy nine, actor-policy five and alias-recipe eight tests pass. Four new
  capacity tests execute fourteen actual REF/native pairs / 264 checks in both
  lookups, including IDs 65,535/65,536/65,537/131,072. Two activated truncation
  faults are rejected. Atomic allocation failure, mixed permissions/counters and
  seven migrated boundary checks pass. Prior failed attempts remain failed.
- Unchanged renderer: 22 captures / 71,500 frames, seven ready pairs across six
  positive IDs, one Castoth object refusal and two unsupported-scene pairs with
  extra native-256 controls. Original lesson, both doors, town, combat, boss,
  source/OAM/ROI/CPU/devices pass. Legacy widescreen margin43 separately passes
  four captures / 14,800 frames with 20,979 new actor instructions; that is not
  original-256 culling/RNG equivalence. No new renderer admissions. Entire old
  batch-021 renderer 44 and batch-022 renderer 22 raw remain.
- Original MSU opening 4,400 frames plus NVIDIA1080p xBR/1.5x 240 frames pass;
  seed/image are byte-exact to 022. New contexts 396 / 1,017 instructions /
  3,681 cycles; old WRAM 15,434 instructions / 106,646 cycles unchanged. Dummy
  audio-device consumption, not physical listening or sustained-FPS proof.
  Test with `native-023/Play Original Classroom.cmd` and the pinned candidate.
- Official SDK `80a41241` / Gaia `e825dddde` remain current at the November13
  readback; issues265/285 remain open with zero comments. RomAtlas `23521a57`
  is tree-equivalent to the qualified decoder plus its recorded Windows patch;
  this reuses the qualified binary rather than claiming a new main build.
- Cleanup: **32,205 files / 9,407,344,680 logical / 3,127,474,696 reported
  last-link bytes**, zero locks/errors. Exact old022 passed-native raw31,974 plus
  old SDK outputs231 removed after fresh148/43 proof and reader releases. All
  12,619 protected native-cleanup files and 1,232 SDK-cleanup files unchanged.
  Owner39/normal28PCM/compact15/masters, all states/seeds/metadata/failures and
  both older renderer suites remain. Three markers record retired raw; no archive,
  whole-project scan or retry CMD. Old raw is unavailable as a golden.

Next: use the expanded `counter-audit-additions/combined171-v1/remaining-union-v1.json`
as the primary next-batch input. Its 35,838,335 interpreted cycles include
26,006,938 unregistered ROM/mode cycles and
8,702,595 guarded RDNMI cycles. The largest unregistered
site is `83AA6A` / M0X0 / E0 (1,038,016 cycles).
Its opcode, source identity and owner are unqualified, not inferred from the
address. Broader source/owner/byte/mode evidence is the next priority. This
expanded corpus exposes additional work; the matched 148 results stay unchanged.

Retain batch023 `native-gap/remaining-full148-v1.json` as the narrower baseline:
6,681,281 interpreted cycles = RDNMI6,121,885 + old registered/refused403,494 +
mutable actor126,780 + new registered/refused28,666 + other456. Registered refusal
categories identify sites, not captured instance-level causes. Use passive causal
evidence and a separately qualified live-operand contract; do not remove owner,
event, byte or mode checks. Keep 105/129/148 and added/expanded denominators
separate. Native SPC, campaign and broader remake/renderer work remain. Do not
repeat completed qualification or benchmarks without changed source or a material
failure.

Primary private receipts: `FROZEN-ENGINE-PROOF.json`,
`counter-audit-v1/FINAL-COHORT-AUDIT.json`,
`area-boss/FINAL-INDEPENDENT-OUTCOMES.json`, fresh inherited OLD24/OLD19 semantics,
`core-tests-capacity/FINAL-MECHANISM-RECEIPT.json`,
`native-gap/FROZEN-EFFECTS-RECEIPT.json`, `renderer/COMPLETE-RECEIPT.json`,
`legacy-cull/READBACK-REVIEW.json`, `play-proof/READBACK-REVIEW.json` and cleanup
receipts. Historical sections below describe their own closeout; old raw-retention
and next-work instructions there are superseded by this section.

## Previous qualified continuation — batch 022 (historical)

Batch 023 retired its passed native payloads;024 also retires old022 renderer 22.
Retention/next-work statements here describe the original closeout and are
superseded by current024 instructions above.


Source baseline `a1441342aceab647dd63f01e8682d507041082c7`. Exact private candidate:
`e9d538170d0a39c8ee14d863a28935a5e8af04d3f79bed91bd10fd190ca7d4fb`.
Read [batch 022](docs/NATIVE-BATCH-022.md). Reused single018 build and immutable016
graph; owner `build/` remains005. No install, release or CPU benchmark campaign.

- Adds6,039 exact physical ROM contexts, retaining59,484 old ROM +12WRAM,
  total65,535 within existing capacity. All new scopes scheduler1;359 new frame
  permissions, zero new NMI permissions. Old4,084 ROM +4WRAM NMI grants remain.
  Ordinary ROM MVN retires one original byte/instruction; indexed JSR reads the
  live same-PBR pointer and performs original stack pushes. All owner/event/
  mapper/hook/live-byte/mode/exclusion guards remain. Entire bridge except two
  metadata validators, header ABI, original interpreter, poll, policy and title
  activation are unchanged. Generated source remains private, all switches off
  by default, interpreter/reference and old lookup available.
- Independent fresh129:258captures/683,400frames/1,988sets PASS. Old59,484 ROM
  and12WRAM per-site counts unchanged; each new site's previous interpreted
  instruction/cycle decrease exactly equals new native work, zero exceptions.
  6,029/6,039 new entries execute2,883,199ops/12,142,251cycles;10unobserved,
  no guessed refusal causes. All14ROM MVNs execute58,386ops/408,702cycles;
  FC17,165ops/137,320cycles. Subsets overlap NI; do not sum them again.
- Same129: interpreter21,661,924→9,519,673 (56.0534% less), native99.925741%.
  Same105:6,310,125→4,232,373 (32.9273% less), native99.956256%. CPU/master/
  poll/NMI work unchanged. These are65816 guest-cycle figures, not host speed,
  project-completion, nativeSPC or full-campaign percentages.
- Nineteen NEW22 assisted quest/ability/puzzle pairs PASS:38captures/186,000f/
  426sets; Prison Key, Hope/Rama, Ishtar doors/four answers/refusals, Moon
  clear/timeout, real jewels30vs29, earned Dark Friar remote burst and armor
  combat/pull/plate. All213original256fieldpairs exact12,214,272pixels;
  zero new raw.info differences. Original writers produce outcomes; no enemy
  HP/death/count, victory/quest-counter, NPC-position or actor-PC outcome edits.
  Combined148:296captures/869,400frames/2,414sets, native99.915671% on its
  separate denominator (NEW19alone99.874029%). Combined newNI3,485,853ops/
  15,595,378cycles at same6,029observed contexts; rawSPCtags1,206/rawinfo17.
  Source-baseline38executions/184,155f and failed/refined inputs are separate.
- Existing OLD24 semantics freshly pass on this candidate, including damage,
  original wins, Will restoration, returns and idle controls;254fieldpairs exact.
  Broad129 retains exactly993rawSPC observer-tag and17rawcached-beam info
  differences, unnormalized, with the unchanged executedAPU/CPUport/order/full
  state/PCM/queue checks. No new masks or global hardware beam equivalence.
- Core53tests:13,764positivepairs/325,348checks,4extra boundary runs,
  40activated causal negatives; actual full-peripheral vs APU-stub owner scope
  distinguished in report. FullSDK968PASS/2skip/0warnings,785unchanged sources;
  title-policy9 and alias-recipe8 PASS. Earlier synthetic-mutant/old-NMI-fixture
  failures remain failed; production code unchanged by their test fixes.
- Renderer unchanged:22captures/71,500f,8oldpairs+2unsupportedpairs with2extra
  native256 controls;7ready pairs/6positive scene IDs,1Castoth object refusal.
  Original lesson/both doors/town/combat/boss pixels/source/OAM/ROI pass. No new
  admissions; retain entireold021renderer 44 raw. Old61/110 remains historical.
- Original MSU opening4,400f +NVIDIA1080p xBR/1.5x240f pass; checkpoint/image
  exact021. 1,329 new keys/9,711ops/33,474cycles execute alongside unchanged
  15,434WRAMops/106,646cycles. No physical listening or sustainedFPS claim.
  Test using `native-022/Play Original Classroom.cmd` with the exact candidate.
- Official SNESRecomp80a41241 / Gaia e825dddde remain current at final readback;
  265/285 open with zero comments. RomAtlas main23521a57 has identical13crate/
  vendor/lock trees to qualified0e588945 decoder+recorded Windows refusal patch;
  reused executable376109..., not a newly built main binary. No vendor replacement.
- Cleanup complete:26,587files/7,495,941,324logical/2,496,392,508reported
  last-link bytes,0locks/failures; no archive/rescan. Exact26,360old021native raw
  files plus227oldSDKtemps retired;10,456retained files unchanged. Three oldnative
  RAW-RETIRED markers bind historical metadata; oldraw is unavailable. Entire
  old021renderer 44 remains. Current022 allraw and fifteen unit inputs stay.
- Keep current022 all raw/failures/metadata, allstates/seeds, owner39/normal28PCM,
  masters, immutable016 graph and fifteen compact old unit inputs. Exact passed
  old021native payload retirement requires129 independent proof, OLD24/NEW19
  closure and explicit reader releases. Entireold021renderer 44 stays. No archive.

Next: start from022 `native-gap/remaining-full148-v1.json` for the broader
quest/ability corpus:13,424,794interpreted cycles =RDNMI6,121,885 +actor/OAM4,429,899
+oldselected-refused346,018 +newselected-refused57,476 +unregisteredROM/mode2,469,516.
The versioned remaining-cost supplement combines immutable129 costs with nineteen
hash-bound checkpoint JSON profiles; no raw/APU/game reruns. New hotspots include
80E91E..E94C and8AC829, still requiring source/owner qualification.
Keep `remaining-full129-v1.json` and `remaining-matched105-v1.json` separate. Full129 residual9,519,673 =
RDNMI4,785,310 +actor/OAM4,380,197 +oldregistered-refused207,603 +
newregistered-refused3,538 +unregistered143,025. Same105 residual4,232,373 =
3,674,705 +244,715 +207,513 +2,968 +102,472 respectively. Do not remove guards or
regenerate the graph to inflate coverage. Native SPC, broader renderer/remake
work and campaign remain unfinished. Do not repeat completed148/renderer/core
checks without changed source or a material failure; no microbenchmark loop.

Primary private receipts: `FROZEN-ENGINE-PROOF.json`,
`counter-audit-v1/FINAL-COHORT-AUDIT.json`,
`counter-audit-148-v1/FINAL-COMBINED-AUDIT.json`, `area-boss/COMPLETE-RECEIPT.json`,
`area-boss/INDEPENDENT-SEMANTICS-19-v1.json`, `renderer/COMPLETE-RECEIPT.json`,
`play-proof/READBACK-REVIEW.json`, `native-gap/FROZEN-EFFECTS-RECEIPT.json`,
`core-tests-flow/FINAL-MECHANISM-RECEIPT.json` and storage retirement receipts.

## Previous qualified continuation — batch 021 (historical)

Source baseline `596a38ef1f67c7efd6e9f6c743f4fe0360a80036`. Exact private candidate:
`50cdd0644e8f29cc58856d8466b43d566241cdfcb7b5b686e90b20eb9a8cbd47`.
Read [batch 021](docs/NATIVE-BATCH-021.md). Reused 018 build/immutable 016 graph;
no installation, graph regeneration or release. Owner `build/` remains 005.

- New contract: twelve actual-fetch-qualified physical WRAM contexts in 80/82/83,
  preserving 59,484 ROM descriptors; total 59,496. Four 83 entries additionally name
  finite NMI owner 00800B. All twelve execute. Six-byte PHB/MVN/PLB/RTS shape is
  checked after hooks; operands remain live, MVN one byte/seven cycles, original
  bus/event/owner retirement. All old policy/exclusions remain. New private input
  and `IOG_NATIVE_WRAM_COPY_CONTINUATIONS=1` are needed beside NI/poll/NMI/frame;
  all switches default off. Interpreter/reference and old lookup remain.
- Independent 129 pairs/258 captures/683,400 frames/1,988 snapshot sets pass.
  Same original 105: native guest 99.816657→99.934781%; interpreter 17,738,898→
  6,310,125 (64.42775% less), exactly 11,428,773 new copy cycles, old ROM counts
  unchanged. Expanded 129 is 99.831025% on its different denominator, with
  17,661,262 copy cycles; 13,509 old ROM contexts observed. Do not add copy/NMI
  crosscuts to NI totals. Broad per-site NMI-grant counts are all-owner labels.
- NEW24 semantics: 14 areas + five stock Neo attack/idle pairs. Actual nonzero
  damage, original 0175–0179 writers, Will restoration and hub returns; idles
  stay undamaged/no win. F4 additionally uses disclosed intro flags 86/87 plus
  original entry rectangle. No enemy HP/death/win/actor-PC writes. All 254 new
  original fields match 14,565,376 pixels. Assisted/checkpoint-linked, not campaign.
- Four same-binary copy controls: 8 captures/43,600 frames, 176,511 instructions/
  1,178,033 cycles; 80 raw APU files exact. NMI 797/5,011 is a subset. Broad 129
  preserves the existing executed-APU/state/PCM/queue/CPU event checks while
  retaining 993 raw SPC observer-tag differences. 17 raw.info cached beam
  differences remain unnormalized (one old 105, 16 new). Passive F2 diagnostic:
  3 captures/12,000 frames, all 31 actual-anchor projections match; OFF/ON raw
  anchors match and dumps do not mutate state. Other 13 new unequal cache
  points have no captured anchor projection. No global hardware/beam claim.
  Exporter clock-context ambiguity reported upstream as #285.
- Optional outlining: 2,474 shared bodies/59,484 guarded wrappers, default emitter
  byte-exact 020, descriptor/policy tails unchanged. 23,542,272-byte executable
  versus 37,864,448. Actual opcode/bus/core/mutant checks pass; SDK 915 passed,
  two skipped, no warnings, 784 unchanged files; title-policy 9 passed.
- Renderer critical set: 20 pairs plus 4 original-field controls, 44 unique captures/
  169,800 frames/432 snapshot sets. 16 old comparisons (15 ready / 1 Castoth refusal),
  four unsupported 0A/75/F2/F6 controls; 9 fresh positive scene IDs. Original lesson,
  both doors/town return, combat, bounds/phases pass. No new admissions/C edits.
  Old 61/110 remains historical; current raw is the 44 critical set.
- CPU: 26 fresh/26 actual processes, 18,200 frames, seven clean first-attempt blocks.
  CopyON/020 process ratios 0.997009/1.013333 at 1x/1.5x, ranges straddle/meet 1;
  no demonstrated speedup. Service ratios 1.000023/1.014286. CPU issue 4 stays open.
  All earlier contended/preflight/monitor runs remain failed and excluded. The
  human-authorized quiet window ended promptly; all our processes joined.
- Fresh original MSU opening 4,400f + NVIDIA 1080p xBR/1.5x 240f pass. Checkpoint/image
  byte-exact 020; native 5,205,738 ops includes 15,434 copy ops / 106,646 cycles alongside
  MSU tracks 1/2/3. No physical-listening/sustained-FPS claim. Test using
  `native-021/Play Original Classroom.cmd` (exact candidate above).
- Cleanup 43,918 files/13,273,408,436 logical/4,353,804,196 reported last-link bytes,
  zero locks. Two old 020 RAW-RETIRED-20261113 markers; old 110/61 raw is unavailable,
  original receipts remain historical. At 021 closeout all raw/failures/metadata were retained; see 022 retention above. Keep
  all states/seeds, old 15 unit inputs, 39 owner files / 28 normal PCM tracks, masters and 016 graph.
  No archive. Final capture ledger remains bounded; no new cold fixture tree.
- Official pin 80a41241 / Gaia e825dddde unchanged at check; four PRs merged,
  11/12 original reports closed; 265 open and new 285 filed. No vendor replacement.

Historical 021 next-step note (superseded by 022): use `native-gap/remaining-matched105-v1.json` (6,310,125 residual cycles)
and `remaining-full129-v1.json` (21,661,924) as separate denominators. New 129
exposes 12,288,814 unregistered and 4,380,197 actor-policy cycles; retained RDNMI
is 4,785,310 there. Matched 105 RDNMI 3,674,705 remains protected. Source/owner
qualification and new causal evidence precede any permission; do not remove guards
or regenerate the whole graph to inflate coverage. Native SPC, campaign and the
larger renderer/remake work remain unfinished. Do not redo completed 129/44 audits
without changed source or a material failure; old 020 raw is retired.

Primary private receipts: `counter-audit-v1/FINAL-COHORT-AUDIT.json`,
`FROZEN-ENGINE-PROOF.json`, `renderer/COMPLETE-RECEIPT.json`,
`area-boss/final-candidate-semantics/ALL-SEMANTICS-v2.json`,
`beam-diagnostic/FINAL-RECEIPT.json`, `performance-blocks-v2/FINAL-RECEIPT.json`,
`storage/large-raw-retirement/FINAL-RECEIPT.json`, `play-proof/READBACK-REVIEW.json`.

## Previous qualified continuation — batch 020 (historical)


Source baseline `6b7c40d103c948ea9d24a7d254790710a3148804`. Exact private candidate:
`984919e11911a69a658cd769cbc9d52e83f1f94a22e324733016aa2117ee9d30`.
Read [batch 020](docs/NATIVE-BATCH-020.md). The 018 build tree and immutable 016
graph were reused. No installation or regeneration; owner `build/` remains 005.

- Selection: 14,871 canonical / 59,484 aliases, preserving all old 9,708 contexts.
  All 5,163 additions execute in the tests. Exact frame grants: 4,988; finite NMI
  grants: 1,021. New contexts have restrictive existing-owner scopes. COP/RTI keep
  real stack/bus/frame retirement. AOT barriers, RDNMI poll code and all runtime
  exclusions, mapper, byte/mode, event and owner checks remain. Frame effects
  require `IOG_NATIVE_FRAME_CONTINUATIONS=1` alongside NI/poll/NMI switches;
  all default off. Fallback stays available.
- Independent native suite: 105 pairs, 210 captures, 522,200 frames and 1,480
  snapshot sets. Matched native guest CPU rises from 98.056569% to 99.816657%;
  interpreter cycles fall from 188,032,136 to 17,738,898 (90.566% reduction).
  Overall 13,459 selected contexts execute; 1,412 old contexts remain unobserved.
  CPU/master/poll/AOT work is unchanged. The 740 raw APU diagnostic differences
  are SPC host-observer stamps only; ports, event order, samples, executed
  `Apu.portClock`, complete APU/PCM/queue state and seven CPU fields match.
- Separate same-binary controls: six logical pairs, nine unique captures and
  53,400 fresh frames, with exact full CPU/devices/raw APU. Causal new NMI grants
  seen: 470/490, supplying 4,979,297 cycles. Broad all-owner site counts observe
  all 490, without establishing per-PC NMI attribution.
- Renderer: 110 unique pairs, 220 captures, 555,000 frames and 1,710 snapshot sets;
  61 scenes in selected formats, 109 positive pictures and one Castoth refusal.
  Four original-width controls match all 57,344 pixels. New 23 + old 82 + class 5;
  37 same-V2 pairs were verified at a storage hold, then 73 unstarted pairs ran.
  No V1 results reused. Source/OAM/native ROI/world pixels/full CPU/devices/raw
  APU and per-PC counters match REF/SPAN. Original lesson, both doors and town
  reentry pass. Houses use live room bounds; E5–E8 keep the original field with
  black outside. Flight's independent background scroll no longer resizes the view.
- Renderer units: 14,524,016 assertions and 51 actual source checks. SDK: 903
  passed, two skipped, no warnings, 780 unchanged files; title policy: nine passed.
  Initial V1 flight and preparation failures remain separate.
- `native-020/Play Original Classroom.cmd` launches final 1080p xBR/1.5x with
  native frame/poll/NMI and existing MSU-1. A fresh 4,400-frame opening and
  240-frame RTX 5070 / NVIDIA 616.64 capture pass; image/checkpoint match 019.
  MSU track 3 starts and consumes dummy-device audio. Physical listening and
  sustained FPS remain unqualified.
- CPU benchmark: 26 processes / 18,200 frames. SPAN/reference ratios are 0.407862
  and 0.296689 at 1x/1.5x (59.2%/70.3% saving). Separate 020/019 default-SPAN
  ratios are 1.043940/1.017624 (+4.4%/+1.8% CPU); profiling remains work. One
  earlier warmup failed only a terminal blank line; its failed output is retained.
- Pins remain SNESRecomp `80a41241` and GaiaLabs `e825dddde`. All four authored
  PRs are merged; 11 of 12 issues closed, only profile-import #265 open. Credits
  and vendor deltas remain. Dedicated-bank-only WRAM capture is an intentional
  SDK limit; no confirmed new upstream bug was found.
- Cleanup removed 86,557 obsolete files: 26,226,189,611 logical bytes /
  8,548,063,889 reported file-data bytes, with no locks. Current 020 raw stays.
  Selected 018/019 passed raw is retired with four markers, while original
  receipts remain historical. Keep all source/states/seeds/metadata/failures,
  six old Dark Gaia failure captures, complete 019 classroom lineage, ten 019
  unit inputs, compact 018 classroom input, masters and the 016 graph. Owner
  39-file and normal 28-PCM hashes remain unchanged. Reviewed budget: 9 GiB;
  8,408,921,397 bytes accounted including allowance, no pending reservations.

Next measured gaps: 11,428,773 cycles in dynamic WRAM/mirrored/unmapped code,
then 3,674,705 protected RDNMI cycles. The main 0402–0407 helper is game-authored
self-modifying PHB/MVN/PLB/RTS, installed by 829E6F/829E7A; callers rewrite bank
operands. Its 321 journal targets establish calls, without historical fetched
bodies. A new contract needs actual byte capture/live operands, correct mirror
mapping and one-byte/seven-cycle MVN retirement under real bus/event/owner timing.
Do not substitute current RAM or apply upper-ROM's four-alias rule. No new
WRAM admission is prepared.

Private proofs: `counter-audit-v2/FINAL-COHORT-AUDIT.json`,
`native-gap/FROZEN-ENGINE-PROOF-v2.json`, `renderer/COMPLETE-RECEIPT.json`,
`renderer/final002/INDEPENDENT-CLOSEOUT.json`, `performance/FINAL-RECEIPT.json`,
`storage/final-prior-retirement/FINAL-RECEIPT.json`, `play-proof/READBACK-REVIEW.json`.
These are bounded assisted tests; campaign, native SPC and the remake GPU goals
remain unfinished.

## Previous qualified continuation — batch 019 (historical)


Source baseline `12bbdd94913fdf2e3dcffd982eb11961422a17bf`; ignored work under
`native-019`. Final private candidate SHA-256:
`5f83844b6910f9e2bd6927f061841669ccfa2f4113c294d924711d7952486dc2`.
Read [batch 019](docs/NATIVE-BATCH-019.md) for exact scopes and retained failures.
The existing 018 build tree and immutable 016 graph were reused. No graph
regeneration or installation occurred; owner `build/` remains version 005.

- Native selection: 9,708 canonical / 38,832 aliases; all old 9,699 retained,
  nine new unguarded NMI-enable helpers independently checked by RomAtlas.
  Finite real-owner NMI grants grow from 430 to 531 / 2,124 aliases, allowing
  qualified existing data-stack and direct-call/return effects. Exact owner
  entry 00800B, stack/frame, depth, mode, live-byte, mapper, pending-event and
  policy guards remain. Indirect 7C and interrupt-frame/SP/emulation/block-move
  effects remain excluded from NMI scope. The new 828195 ACK candidate was
  explicitly withheld; RDNMI guards are unchanged. Fallback remains available.
- 105 fresh original256 reference/native pairs / 210 captures / 522,200 frames /
  1,480 snapshot sets pass independent counter/hash/source/CPU/device audits.
  Matched 105 native guest cycles: 97.757773% → 98.056569%; interpreted cycles
  fall by 28,909,292 (13.32585% of remaining work). Matched 83: 98.074265%.
  Nine new helpers execute 9,635,749 native cycles; additional NMI work supplies
  the other 19,273,543. CPU/master, polling and generated AOT work are unchanged.
  8,282 selected contexts execute; 1,426 remain unobserved. Observed sites still
  retain guarded interpreter instances; selection does not force every invocation.
  CPU/canonical APU comparison passes; 740 raw APU files retain disclosed
  diagnostic instruction/timestamp differences. Dark Gaia's V4 initialization
  attribution remains narrow, with raw IPC0 and negative controls preserved.
- Three same-binary NMI off/on controls / 25,200 frames pass exact full CPU/
  devices/raw APU. All 101 added grants execute in this causal subset, with
  940,936 isolated cycles. All-owner counts at those sites across 105 routes
  are not per-PC NMI attribution. NMI counters are subsets of NI, never extra work.
- Original classroom restored: actual 512×256 room, stock walls/stools/actors,
  collision and both real doors, square-pixel widescreen/1.5x and black outside.
  No expanded architecture, extra pupils or prank hooks. Five fresh pairs /
  65,000 frames pass lesson/dismissal, 16:9/21:9, east town exit/reentry and roof
  exit. Explicit successful runtime receipt is `classroom/runtime/FINAL-RECEIPT-v3.json`;
  previous failed fixture metadata/return alignment receipts remain failed.
  Authentic gray front-wall faces stay; only confirmed uniform void becomes black.
- Exact old renderer 82-pair / 337,600-frame suite passes on this binary, with
  raw APU, source packets, full CPU, world bytes and published sprites equal
  between pixel/full-copy and span paths. One malformed Castoth phase keeps
  fallback. Adapter now supports 51 selected stock scene formats. Classroom
  unit checks: 1,938,911 assertions plus 21 actual decoder/source checks.
- Private `native-019/Play Original Classroom.cmd` launches the current candidate
  fullscreen 1080p, xBR, 1.5x, native continuations/poll/NMI and the existing
  MSU-1 pack. A separately cold-replayed original opening produces its checkpoint;
  240-frame actual NVIDIA capture and dummy-device track 3 consumption pass.
  Screenshot: `native-019/original-classroom-1_5-xbr-1080p.png`. This is not a
  sustained-FPS, physical-listening or manual input-latency qualification.
- SNESRecomp official main `80a41241e39bfffd384506fbe7ca65b386e03050` is integrated
  via a 13-file delta inventory; Babel changes remain. SDK v2/timing/DSP gate:
  877 passed / two skipped / no warnings, plus 29 screenshot-response tests and
  strict actual C bridge/mod-path/PPU fixtures. Four authored PRs are merged;
  11 of 12 issues are closed, only profile-import cost #265 remains open.
  Generator-only metadata sampling fixes do not rewrite the retained old graph.
  [Integration and limits](docs/FRAMEWORK-NOV12.md).
- GaiaLabs current reference refresh: `e825dddde466c73cb9900c2c04a7d2bfa37ed165`;
  both supplied flag databases retain the previous blob identities. Seven selected
  engine sources are instruction-text identical after explicit label renames and
  comment removal. Preserve the older qualified snapshot/source identity.
  [Reference cautions](docs/GAIALABS-FLAGS-REFERENCE.md).

Private receipts: `build-receipts/final-v1.json`,
`native-gap/FROZEN-ENGINE-PROOF.json`, `counter-audit/FINAL-COHORT-AUDIT.json`,
`renderer-qualification/COMPLETE-RECEIPT.json`, `play-proof/GPU-MSU-RECEIPT.json`.
Native/core/renderer source is frozen; edits require a new candidate and affected
checks. Future work must use measured remaining interpreter sites/guards and
preserve reference paths. These are bounded assisted routes, not a completed
whole-game campaign or native SPC engine. No new GPU backend is claimed.

Storage closeout: 39,674 obsolete files removed directly, 12,268,759,786 logical
bytes / 7,876,538,315 reported last-link file-data allocation bytes. No new
archives or locked leftovers. Normal soundtrack, owner files, all states/seeds,
current 018 golden proof and 016 graph remain. Old 015/017 raw outputs are retired;
their metadata/receipts remain historical, not immediately rerunnable goldens.
`Clean Disposable Files.cmd` has exact plan/proof/identity/lock/reparse guards and
15 ROM-free tests; it skips unavailable local retirement plans on other checkouts.
Only reviewed source/tests/docs are published; private assets and proof stay ignored.

New developer resource: [GaiaLabs flag analysis](docs/GAIALABS-FLAGS-REFERENCE.md)
pins `gaia-iog-baserom@5a9ba4b1a43af3b9abe85b7fa271ac900961777e`, with 916
meanings across 687 indexed bits. Read its scene/lifecycle and assisted-runtime
cautions before planning new teleport, boss or reward fixtures. Private metadata
receipts are under `native-018/gaialabs-flags-20261111/`. No game runs or engine,
dependency, ROM/profile or existing qualification changes accompany this intake.
The team's additional annotated `extracted/system/engine` directory is recorded
in the same notes: 66 indexed assembly files; ten reviewed actor, input, wait,
scene, flag and audio sources. Pinned snapshots are in that intake's `engine/`
subdirectory. Match transformed source against the selected stock instructions
before using operands or altering native execution policy.

Music preference: MSU-1 is now enabled by default in the enhancement catalog.
The Companion soundtrack page reads that catalog default when no explicit
selection exists; an explicit original-audio choice still wins. Nine activation
checks and the launcher build pass. Owner `build/` already selected the imported
28-track pack. Private classroom v18 demo/native018 settings now select that same
pack without copying PCM. The private demo seed was replayed from the original
opening with MSU selected; a 240-frame paced dummy-device load starts town track 3
and consumes audio. This is stream evidence, not an audible listening check.
Private receipts are in `native-018/classroom-preview/audio-default/`. CPU-parity
fixtures must keep their own explicit music/reference settings; do not relabel
earlier original-audio classroom evidence as MSU validation.

## Historical qualified continuation — batch 018

Baseline `4990326`; ignored work under `native-018`. Final private candidate
`7a850990d1c72ad6e33c1947a3070f388056b20228831e1353a0c7359f1a86e2`.
All 521 compiled-source hashes, production bridge compile/link command, immutable
016 graph and generated effects are bound in build receipts. The temporary
owner-diagnostic translation unit is retired; CMAKE_PROJECT_INCLUDE is empty.
Owner installation remains 005; this is source work, no release/install.

Native selection: 9,699 canonical / 38,796 aliases, old 8,128 literal plus 1,571
new (1,566 room/boss union + five indexed JMP). Emitter has 144 opcode bodies;
old full 8,128-context C is byte-identical and all old 32,512 descriptors /
32,610 functions remain exact. RomAtlas: 1,563 fresh + eight bound reuses.
Capacity 65,535 retains uint16 IDs/zero miss and atomic registration. Scoped NMI
allows 430 old data contexts / 1,720 aliases only at actual host entry 00800B.
Actual diagnostic disproved the initial 008003 assumption. IRQ/ordinary interrupt,
nested ownership, stack/frame/control and all hard policy checks retain fallback.
Enable via IOG_NATIVE_NMI_CONTINUATIONS=1 alongside the existing NI/poll switches;
new native_nmi counters are strictly subsets of NI, never extra CPU work.

Full SDK: 872 passed / two skipped / no warnings, inherited UTF-8 and strict
thread-warning handling. Focused 34 tests + three subtests include real CPU,
SPC/DSP, DMA, hardware math, bus ordering, deadlines, ownership and causal mutants.
All public engine and renderer code is frozen; do not edit without new proof.

105 same-final-binary original256 pairs / 210 captures / 522,200 frames /
1,480 snapshot sets PASS through the explicit composite receipt. Old83 native
share 97.7752% versus 96.5202% previously: 101,686,054 fewer interpreted cycles,
a 36.0655% reduction in that remaining workload. New19 rooms 97.9738%; DarkGaia3
97.2174%; mixed105 97.7578% is a distinct corpus. Of 1,571 new contexts, 707
execute (702 ordinary + all five JMP); 864 unobserved, no inferred refusal cause.
New ordinary/JMP cycles 10,196,834 / 12,703,470. NMI108,212,898 cycles is already
inside old-context NI totals. 8,225 total continuation contexts observed.
740 raw APU timestamp-difference files retained; unchanged canonical event and
complete APU/SPC/DSP/PCM/scheduler checks pass. No raw equality/hardware claim.
Three same-binary NMI off/on pairs / 25,200 frames have raw APU equality too;
per-PC NI increase == interpreted decrease == NMI subset, other work unchanged.
Three old17/new18 forced-reference controls also pass without new game runs.

New Dark Gaia sources follow source-verified caller graphics context → original
E7 flight → special E8 entry. A/up attacks produce original HP20→0, phase2HP40,
40→0 and E5 ending; idle remains20, down-control remains phase2HP40. No enemy
HP/phase/PC/clear/reward edits. BossV3 review FAILED on native init writer IPC0
versus interpreted83D009. Raw logs/failure remain; V4 read-only replacement binds
exact compiled bank83_part09_v2.c/hash and unique store, full CPU/actor/frame,
address/width/value and adjacent byte order. Complete three captured pairs and
nine wrong-mapping/missing-init controls pass. Do not relabel V3 passed or apply
blanket IPC normalization. Final native composite explicitly binds V4.

Fresh renderer82 / 164 captures / 337,600 frames / 1,256 snapshot sets PASS.
Physical final-attempt002 uses short pNNN/vN endpoints with actual resolver,
SHA, all file opens and effective feature-state checks; max path195 characters.
All old42 views, new35 scenes, three phase checks and two native256 controls
pass. 81 selected positive pictures / 50 unique formats have actual stock C714
OAM/OBJ/order proof; one Castoth1306 malformed-source frame correctly falls back.
Per tier1,481 visible parts / 644 player / 280,640 raw OBJ texels. ROI partition:
4,351,535 native nonHUD exact + 102,836 projectedBG3 exact + 190,493 originalHUD-only
terrain explicitly unobserved = 81×57,344. Both 256×224 shake pictures match every
57,344 pixels. Guest/rawAPU/fullCPU/native-per-PC/policy/source packets/world
pixels are exact between REFpixels/fullcopy and SPAN; NMI/poll/NI ON both.
This renderer comparison does NOT use native-vs-interpreter stamp normalization.

Original renderer attempt001 retains 44 passes + actual Inca HP divergence.
Root proved Windows path264 versus259 skipped the cheat manifest in one run;
normal C++ filesystem/open failed264 but extended-path open succeeded. Effective
states differed. The compact full82 rerun fixes the validation environment,
not guest state. SDK issue271 filed/verified; no shared-runtime workaround or
public source change. All native105 paths≤230 and actual1,260 manifest opens /
canonical feature checks pass. Keep paths short pending upstream handling.

Separate real adapter defect fixed: GameInitialize cached stock hash before
late IPS plugin activation. Successful actual IPS now calls existing world
initialization to rehash/reset picture pairs; bad two-pass IPS preserves bytes
and stock eligibility. Actual modules + real SHA on synthetic2MiB pass871,391
assertions; removing only refresh reproduces it. Own issue3 will close with
source push. This does not qualify Apocalypse/GaiaLabs world rendering.

Two final NVIDIA1280 nearest/xBR captures pass; NMI active, nearest200,928 texels
exact, filtered color has no independent oracle. PNGs under native-018/visuals,
xBR normal town image remains pixel-identical to017. No new4K/HD2D/GPU-engine/
physical-input/sustained-FPS claim. Classroom/unsupported phases retain fallback.

Quiet NMIoff/on CPU benchmark42processes/29,400frames PASS on samefinalbinary:
paired median on/off ratios1.0000/1.0000/1.0071 at1/1.25/1.5 extents, within
observed paired variation; no consistent host speed gain. All671serviceframes
perrun genuinely worldready, exact ROM/seed/config/mod-resource input identity,
CPU/WRAM/audit/sitecount witnesses, NIdelta==NMI subset. GetProcessTimes covers
target startup/engine/I/O/diagnostics/exit, not parent preparation. No other
workload ran. Earlier017renderer60–71.8% CPU reduction stays separate.

Storage closeout:13,472 cold preliminary/superseded raw dumps /3,726,274,127
logical bytes retired via exact hashed scoped list. Preserve complete failing
Inca pair and ALL final105+82 raw data, JSON receipts/profile/source inputs,
states/masters. No archives or owner deletion. Existing-file NTFS compression
preserves paths/bytes and saves1,046,548,214reported bytes; futurecaptureparents
were compressed before generation. Batch15.7GBlogical /5.2GBreportedfilestorage,
underreviewed5GiBlimit butaboveinitial4GiBtarget toretaincurrentcompleteproof.
cleanup/FINAL-RECEIPT.json records exact controls; doNOTretry blocked016SDKdelete.
Currentfinal-attempt002/case data remains full; oldprelim/attempt001 raw data
exceptfailedcase is explicitlyretired, not an available golden capture.

Receipts: qualification/FINAL-RECEIPT.json, counter-audit/FINAL-COHORT-AUDIT.json,
renderer-qualification/final-attempt002/{FINAL-RECEIPT,INDEPENDENT-CLOSEOUT}.json,
native-gap/{FROZEN-ENGINE-PROOF,FROZEN-EFFECTS-RECEIPT}.json,
native-gap/nmi-off-on/FINAL-RECEIPT.json, SDK and exact build identities.
See [018 public evidence and limits](docs/NATIVE-BATCH-018.md).

Next: rank actual final105 residual costs, investigate hard guards and finite
NMI stack/call/control capability with reproduced ownership/timing proofs;
do not pad thousands of low-value definitions or remove known RDNMI guards.
Finish original native foundation including sound (SPC700 still interpreted),
then integrate built-in retranslation/approved maps with new content identity.
Wider phase/window/overlap coverage, smooth motion, UI latency and a GPU world
engine remain separate unfinished work. Reference/fallback paths stay available.

## Qualified continuation — batch 017

Baseline `522b078`; work under ignored `native-017`. Final candidate
`782833d274f28d884f53b6e5e305d2bb0c4924ab817715c4fa233e4602a19769`
retains the immutable016graph and old6757effects, adding1371qualified contexts:
8128canonical/32512aliases/140opcode bodies. All prior descriptors/functions
are conserved. No runtime emitter/bridge or hard guard is relaxed. COP/RTI
control/indirect transfers remain interpreted; SPC700 is still interpreted.

All83fresh same-binary original256 reference/native pairs pass:166captures,
436000frames/1294snapshotsets, fullCPU/resume/master/IRQ/HDMA/policy/devices and
complete APU checks.647rawAPU TSV host-stamp differences are retained with
unnormalized hashes; canonical access order/port/value/actualAPUclock/sample
checks and fullSPC/DSP/PCM/scheduler pass. No raw-byte/hardware proof claim.
Actual native guest-cycle share96.5202%; new1369/1371sites execute135552332cycles
and31903484instructions; two additions unobserved.7280total contexts observed.
This is bounded execution, not completion, wall speed or campaign proof.

Camera-boundary policy fixes the reported1.5×town strip: worldX0 replaces−19,
native field moves inside the larger canvas with no stretching/guest changes.
Small maps retain balanced explicit padding. Span drawing is now default for
detached Mode1; `IOG_WORLD_REFERENCE_PIXELS=1` keeps pixel/full-copy reference.
Only touched tilemap words are restored between chunks; identicalVRAMepoch
and all previous unsupported-format/refusal checks remain. Legacypreview
stillonly01/0C; independentworldformatset is01/0C/0E/0F/12/29/3F/55/67/85/8A/
B6/CC/DD/EA. Classroom08 is not admitted from spare storage alone.

Renderer42fresh reference/span pairs/84captures/150200frames pass wholeimage,
sourcepacket, rawguest/APU/CPU/native32512site/perPC checks.42selectedpictures
ready;61602/75100optimizedframes ready, intermediatefallback retained. Sixview
grids cover16:9/21:9 ×1/1.25/1.5. TwofinalNVIDIA1280captures pass defaultspan,
exactnearest source transport and requestedxBR. Corrected durablePNG is
`native-017/visuals/gaia-world-1_5-xbr-1280.png`; no new4K/HdFx claim.

ActualstockC714 replay reproduces16published544-byte tables across15scenes+Dash;
350native-visible parts/124player parts/66368rawOBJtexels+sourceorder exact.
Forms0/1/2 andactivebodyoverride4/5/6 qualified;7/8 sourceformatonly. OldCastoth
lateunpairedRAM refusals remainfailed; selectedstruckphase isnotallphases.
IndependentfixedTownBG/HUD/actorcomposite25728pixels passes withnofiltered
mask; earlierBG-only hypotheses remainfailed. Noactualspatiallyvaryingcolor
window occurs in18900capturedlines; constantVampirewindow isnotavarying-effect
qualification. Full-world offscreen-overlap aesthetics remain unverified.

Quiet paired fullworldbenchmark42processes/29400frames: processCPU reductions
60.0/70.8/71.8% at1/1.25/1.5, includesstartup/exit/diagnostics. CPU/WRAM/native
counts remainexact. Isolatedrow ratios~0.125–0.129 are separate. No sustained
GPUFPS, physicalinputlatency or intentionallyfastergamewait claim. All workers
and gamewindows areclosed. See [017 evidence/limits](docs/NATIVE-BATCH-017.md).

For exact current-picture diagnostic inputs, `IOG_WORLD_SOURCE_PACKET=1` with
the existing output path/frame exports published precomposition WRAM/OAM,
original field, BG3 surface, all225line registers/epochs and epoch memory.
These files remain private/ignored. A packet can describe a valid captured
source that the visual decoder refuses; its explicit ready/reason is mandatory.

SDK849passed/twoskipped; oneWindows child-encodingwarning retained, affected
officialtest additionally passes strictUTF8. Verifiedupstreamissue270 records
unmodifiede9red/green; no productionpatch/fullsuite rerun. Officialmainremains
e9c2073. Current helpers/publictests/C build source are frozen in final-v1
receipt; do not mistake preliminaryrendererbaseline6b8f proof forfinal782833.

Batch017 storage closeout: `native-017/cleanup/COMPRESSION-VERIFIED.json`
verifies unchanged paths/bytes/SHA-256 for 20,128 completed private data files.
In-place NTFS compression saved 6,071,073,461 allocated bytes; no deletion,
archives, owner changes or retries of previously blocked cleanup targets.

## Custom renderer foundation — batch 016

Baseline `23090cc`; bounded ignored work lives in `native-016`. Candidate
`52b8c87d0d5706f03d22ec9b0707ba3dd062bd6aa32609fe181be4f00a332b80`
keeps stock 256×224 gameplay sorting, visibility/candidates and camera, with a
separate visual list and larger square-pixel world canvas/HUD scale. Opt in
with `IOG_WORLD_RENDERER=1`, extent `IOG_WORLD_VIEW_EXTENT=1|1.25|1.5` (default1.5).
The reference/legacy paths remain; old expanded-culling failures remain retained.

All 73 fresh broad captures / 142,400 frames / 502 snapshot sets pass 42 strict
guest/full CPU/resume/master/HDMA/IRQ/stock-operand comparisons over 32 assisted
routes. Fourteen final views render the world; 28 are explicitly unsupported
fallbacks. Both scenes' six-geometry grids pass; moving town is ready 599/600
frames. Sixteen retained 015 original-width controls also match. Initial
Aqueduct and aligned town/Aqueduct 1× central views match all 57,344 texels.
Six NVIDIA 1280×720 runs pass actual transport/geometry and Sharp/xBR checks.
Independent finite map/actor composition checks pass 66,192 predetermined
pixels across three extents, including new above/below/side scenery and pier.
No complete room/actor/campaign/GPU-engine/interpolation qualification is claimed.
The offscreen 4K attempt fell back to software and remains failed for GPU proof.

SNESRecomp `e9c207322c148eccc8a679b72d8b005d0d95d31c` selectively integrates
merged PR269's finite-owner fix; local changes preserved. Both bridge controls
pass 447 assertions; SDK839 passes/two skips. Graph manifest is unchanged but
48 banks are regenerated with composition observations. All 6,757 contexts /
27,028 aliases / 140 effects bodies reproduce exactly; no new guest native
share is claimed. CPU world composition remains a performance target: unpaced
town raster-capture means about6.0/10.7/12.8ms at1/1.25/1.5, not measured FPS
or latency. HD2D effects remain disabled in distinct-geometry mode. Next work:
optimize/replace CPU row composition against the retained pixel reference,
extend actual scene/actor/effect coverage, then smooth camera/input/presentation.
See [016 evidence and limits](docs/NATIVE-BATCH-016.md).
Completed SDK test temp95MB remains: automatic approval review rejected scoped
deletion twice with only `blocked by policy`. No deletion occurred; retain the
private TEMP-RETIREMENT receipt and do not retry through alternate tools/routes.

November 9 developer follow-up: current stock-USA validation keeps stock maps. The
expanded widescreen maps belong only to the Retranslation/GaiaLabs edition;
the owner confirms their contributors have approved reuse. Keep those maps
exclusive to that edition. The independent renderer/camera can serve both editions.
Current 016 implementation uses only the verified stock-USA data.

Owner clarification: the eventual main enhanced game includes the retranslation
and approved expanded maps as built-in content, with no mod toggles for those
two features. This replaces the earlier two-edition/mod-preset product plan.
The main content is therefore Retranslation; stock-USA remains an internal
native/differential reference while its foundation is completed first. Other
optional QoL/mod choices are separate. No GaiaLabs integration is claimed yet.

## Qualified native execution / experimental renderer — batch 015

Baseline `0e58f01`; private work is under `.local/batch-001/native-015`.
Candidate `9e9f6a221b4e8a397403a16cd5a063d6daf3143145f5c9f557ee5398444154c0`
reuses the 014 graph/all 1,248 bodies. Selection: 6,757 contexts / 27,028 aliases,
140 opcode bodies; old 4,490 preserved, 1,267 call/return + 1,000 COP added.
All 83 fresh pairs / 166 captures / 436,000 frames / 1,294 snapshot sets and
four original-writer review groups pass. All 647 raw SPC host stamps remain
distinct; canonical/full APU checks pass. SDK: 839 passed, two skipped;
23 focused protocol checks and 14 causal fault-process rejections are retained.
Actual new native sites: 2,235 (1,235 calls, 1,000 COP); 32 call contexts are
unobserved, with no inferred refusal reason. All 5,921 observed sites are bound.
Town native guest-cycle shares: 96.3806% / 96.4008%; all-83 weighted 94.853866%,
up 4.743021 points. This is not completion, host speed or independent latency.
The opt-in scene preview passes 16 NVIDIA transport runs / 1,128,064 texels,
but three expanded Aqueduct center/combat controls FAIL; nine controls pass.
Inherited flag `4000`/guest-list coupling changes AI/RNG; own-fork issue 2 is open.
Keep the failure and build a separate visual actor list; do not restore flags
at an arbitrary frame boundary. Classroom/menus stay 256; 32:9 is capped at 448.
Eight Square photo runs pass with identical 398×224 fields/state; prefer
Square+SharpPixels, optional xBR showcase. No zoom-out/new GPU world renderer.
See [batch 015](docs/NATIVE-BATCH-015.md) and [renderer direction](docs/RENDERER-DIRECTION.md).
Upstream main remains `d8116fac` (22:51 UTC); issue 267/PR 268 remain open.
Host CPU (42 runs / 224,000 frames): paired medians +0.25% narrow / −2.43%
wide / +4.26% Viper, noisy; no overall speed claim. Cleanup retires 22,643
superseded files / 6,190,536,108 bytes; all 39 owner files/install 005 unchanged.
Source-only update; final remote verification is recorded privately. No release/install.

## Qualified continuation — native batch 014

Source baseline `b5feec7`. Work is under ignored `.local/batch-001/native-014`.
Final worktree, staged and full remote-tree checks are recorded in that batch's
`final-verify-worktree.json`, `final-verify-staged.json` and
`final-verify-published.json`. This is a source update, not a release/install.
The finite selection retains 1,990 contexts and adds 2,500 observed contexts,
giving 4,490 canonical / 17,960 aliases / 127 fixed opcode bodies. Capacity is
32,768 with atomic/refusal/direct/legacy proof; no runtime guard is relaxed.
RomAtlas checks cover 2,308 new and 192 exact reused decodes. SDK qualification
passes 811 tests, two skipped, plus six new MMIO tests with actual SPC/DMA.
Source/module and initial same-core probes are in [batch 014](docs/NATIVE-BATCH-014.md).

Candidate SHA `d8cc01020aadeff92012d5498aa0c172dc7097171300db32271526f913b9530a`
is frozen at `native-014/build/babel-final.exe`; graph
`0e8b5c3deb57023e93f539607bc7fd871a559a6ea821d1bb65f6dee4b464c021`:
415 roots / 1,333 contexts / 1,248 eligible / 85 LLE. All 1,246 prior bodies
are byte-identical; two new bodies and 21 new instruction contexts pass checks.
The final 83-case plan passes under
`qualification-final/{old-new,old-reg,old-root,new14}`: **83 pairs / 166 captures /
436,000 frames / 1,294 snapshot sets**, with independent saved-state/device,
APU/scheduler/output, loss-free capture, counter and original-writer reviews.
It carries 64 exact reused v11 source cases plus 19 new source observations,
including Castoth, Sand Fanger and Mummy Queen damage/death, rewards, phase
controls, ceremonies/catch-up and original teleport-pad movement.
Inputs are 825 historical and 81 current-core profiles (62 reused / 19 new).
Actual execution reaches 3,686 sites, including 1,983 of the 2,500 additions;
the unobserved remainder is not inferred to be qualified. All 647 raw SPC
host-stamp differences are retained; canonical/full APU checks pass. Strict
word-operation grouping does not claim physical intraword bus-order proof.
Source/helper scripts are frozen; no hardware state conversion or inferred
phases were used. Full campaign and independent hardware proof remain ahead.

Town-route native guest-cycle shares are 94.6280% / 94.6488% in 4:3 / 16:9,
versus 90.3353% / 90.3575% on the same-core prior selection. These are bounded
execution measures, not completion percentages. All 42 sequential host runs /
224,000 frames and the post-audit pass. Median paired CPU costs change -0.14% /
-0.48% in town and +2.55% in Viper, with substantial variation; no overall host
speed gain is established. The separate aspect-block ratio is not an isolated
widescreen-cost result. Real-GPU FPS and physical input latency are unmeasured.

The private first prepare attempt stopped before generation when it assumed a
retired historical journal existed. The corrected binder explicitly records
missing historical peers as null, as batch 013 did. Its failed log/receipt are
retained; the actual bounded SDK generation succeeds on its first attempt.
After all consumers finish, direct cleanup removes 19,659 superseded batch-013
raw files / 6.73 GB. The project measures 25.869 GiB afterward. All 64 exact
source witnesses still consumed by 014 remain pinned: 7,684 artifacts and
receipts match their frozen inventories. All 39 protected owner files,
installed batch 005, current 014 evidence and master builds remain; no archive
is created or modified. Do not retire those source pins while a later consumer
still uses them. CUA is off; all owned test/benchmark workers are stopped.

Owner clarification: fully native Original is the goal, including game logic
and the sound-driver replacement. The broad source-module filter was our
conservative development choice, not an upstream author's requirement. Treat
exclusions and interpreter-dependent paths as unfinished work. Known timing
guards require fixing and verifying their underlying failure before removal;
they are not permanent product requirements. Keep the interpreter/reference
available for development comparison while eliminating required fallback from
the eventual qualified native game. GaiaLabs integration follows separately.
The owner's quality target is a faithful remake with the finish of a modern
official PC edition: preserve Quintet's identity and atmosphere while validating
rendering/widescreen composition, controls, menus, audio and integrated QoL.
Native execution is the foundation, not a substitute for those quality checks.
The owner explicitly wants inherited sluggish menus/transitions, stepping,
jitter and input lag improved rather than preserved as authenticity. Enhanced
PC behavior should be the finished default, with optional retro presentation.
See [renderer/performance direction](docs/RENDERER-DIRECTION.md). Its proposed
shared SDL3 GPU core and separate Gaia adapter follow actual source inspection;
implementation and real hardware measurements remain pending. The former local
StarFox checkout was unavailable, so only pinned official source was inspected.
Other projects remain read-only references. A confirmed stale widescreen-comment
defect is tracked in [issue 1](https://github.com/rages4calm/babel-recomp-companion/issues/1).

## Qualified continuation — native batch 013

Historical qualification below remains unchanged; its superseded raw outputs
were retired after batch 014 passed, except the 64 pinned source witnesses.

[Batch 013](docs/NATIVE-BATCH-013.md) follows published baseline `4499fce`.
Private receipts are under ignored `.local/batch-001/native-013`; final source
and remote verification are recorded in `final-verify-staged.json` and
`final-verify-published.json`. No release or installed-game replacement is implied.

Official main is `d8116fac4470ed1c9df70ae56869c7a9cb44935f`, checked November 9:
#241, #250, #251, #261 and #262 are merged. A 60-path delta and 1,337-file local
inventory precede the selective integration. Babel changes, 2,124 guarded
addresses, four NMI fallback floors and nested pins remain. Hardware snapshots
are version 11/minimum 11. The owner accepts fresh starts; no v10 conversion or
inferred DSP phase is used. See [framework details](docs/FRAMEWORK-NOV09.md).

Fresh interpreter-only reference SHA
`78c40d7aa82a6a58344e32cc1664526f40fd4ee04bb20d279ef27e5980a908de`
produced 62 current source witnesses through clean boot, original map loaders,
forms and power writers, with disclosed gameplay cheats. Interpreter-only
generated digests remain genuinely empty. Historical evidence retains its own
core identity and cannot substitute for current-core execution.

Status and ordinary data-stack effects add 750 observed contexts to the prior
1,240, giving 1,990 canonical contexts / 7,960 aliases / 109 fixed opcode bodies.
Independent decoding covers 711 new and 39 exact bound reuse contexts. Calls,
returns, interrupt frames, direct SP/emulation changes and indirect transfers
retain fallback. Actual-core protocol proof passes in direct and legacy lookup
modes. The complete SDK/identity/DSP gate passes 810 tests, two skipped;
title/maintenance passes all 167 tests. Focused checks overlap those gates.

Final mixed executable SHA
`299dff5133d5b916fb26d811907c6614242c77d177cd4294204454742fb3c2e4`;
graph SHA `f35571b22682fd33ee5cb5d34402075cb97ccc72b6f2528961d8460bc66c6d25`:
410 roots / 1,330 contexts / 1,246 eligible / 84 LLE. All 1,244 previous bodies
remain byte-identical; two are added, with 31 new instruction contexts decoded.
`8A8743:M0X0` remains interpreted because of BRK/structural poison. Inputs are
761 historical and 62 current source profiles; mixed-version costs are separate.

The accepted `qualification-isolated/{new,reg,root}` cohort passes **64 pairs /
128 captures / 366,400 frames / 1,144 snapshot sets**, with full state, APU,
output, journal, counter and original-writer reviews. It includes 25 new/primer
cases, 37 regressions and two natural aspect routes. There are 25 ordinary
damage/death cases, three boss cases, six power activations, three inventory
roundtrips and nine verified room-clear rewards. Great Wall predicate/pushback
tests do not prove ramp traversal. Failed and unselected probes remain excluded.
The custom audits document atomic-word versus paired-byte log normalization;
they do not infer byte ordering within an atomic log record. All 572 raw SPC
host-clock stamp differences are retained; canonical and full APU checks pass.

The 6,000-frame town routes reach 90.3353% / 90.3575% native guest cycles in
4:3 / 16:9. Same-current-core prior-context controls reach 89.4516% / 89.4741%.
Six probe pairs plus six same-tier controls independently bind the substituted
cycles. These are bounded execution results, not content/completion percentages.
Twenty-eight sequential host-cost runs pass (24 measured, four warmups): median
paired CPU cost changes +0.25% / -0.32%; no clear overall speed gain. Final median
frame-service CPU is 9.2266s / 9.7969s over 6,000 headless frames. The wide route
costs 6.18% more than narrow, a whole-route comparison rather than isolated
renderer cost or an FPS measurement. Pair ranges remain in the batch report.

Exclude the entire first `qualification-final` attempt: parallel processes
shared executable-relative file logging and contaminated stdout/dump receipts.
Its failed receipts and logs remain. Fresh captures use supported
`SNESRECOMP_LOG_FILE=0` after environment filtering, with per-child provenance
and an actual 400-frame smoke pair. No engine assertion or source-case change
was needed. The earlier import-bootstrap failure also stopped before gameplay.

Cleanup retires superseded receipted raw output from 012 and the contaminated
013 attempt directly, after all consumers finish. Keep current 013 source and
isolated raw evidence, master builds, seeds, receipts and failure logs. The
cleanup closeout records 54,947 retired files / 10.25 GiB removed, with the
project measured at 24.89 GiB afterward, and 39 unchanged protected files. The installed
game is unchanged; CUA is off and no test runner should remain at closeout.

The owner has received a private current GaiaLabs developer build and supplied
new audio resources. [Developer notes](docs/GAIALABS-DEVELOPER-NOTES.md) record
the source/profile and audio follow-up. No private input was used in stock 013;
GaiaLabs remains a separate unqualified profile. No native SPC replacement is
implemented. Work from these receipts; do not recreate completed test archives.
Report confirmed bugs in any repository/tool used, checking existing issues
first and contributing evidence there when an existing report matches.

## Qualified continuation — native batch 012

[Batch 012](docs/NATIVE-BATCH-012.md) is a source update on the existing fork,
with completed bounded gameplay and source qualification. Its preceding source
baseline is `2166c8f`. Final publication checks record the pushed commit in
`native-012/final-verify-published.json`. No release or installed-game replacement
is implied.

Final private binary `.local/batch-001/native-012/build-final/babel-recomp.exe`:
`8a0634d39b8ccdb85ea3035974770c5e6082e74c8556aadd7a3f6f800bd1887b`.
Graph SHA `8323a2febc32322842e0f8010ef408e2258d548d3612ec03e70a4285bdf24add`:
374 roots / 1,327 contexts / 1,244 eligible / 83 LLE. All 1,233 older bodies
remain byte-identical; 11 are added, with 65 new instruction contexts checked
through RomAtlas. All 437 historical source inputs and 161 current inputs are
identity-bound; no older cost corpus was relabeled or merged.

The fixed-effect selection preserves 240 contexts and adds 1,000 observed
contexts (756 ordinary / 244 static control), giving 4,960 physical-alias
descriptors and 93 fixed opcode bodies. The 1,000 new contexts have 913 new
RomAtlas decodes and 87 exact bound reuse checks. Twelve static branch/direct-
jump forms are added; indirect transfers, frame/stack and width changes remain
outside the subset. Per-opcode retirement and existing code/mode/owner/mapper/
overlay/policy/interrupt guards remain. Registered continuations use direct
PC/MX lookup by default; `SNESRECOMP_NATIVE_INSTRUCTION_INDEX=0` retains legacy
lookup. This does not cache or bypass code validation.

Final SDK: **791 passed, two skipped**, including all 24 focused effect tests.
Final title gate: **167 passed** (`native-012/title-tests-final.log`). Effects
pass 1,383,168 paired scenarios / 4,185,560 checks. Both index modes pass
11,583 actual-bridge branch pairs / 363,092 checks and 65,660 atomic/index
checks each. Negative mutations remain detected; `interp816.c/h`, guest
layouts and all four NMI fallback floors are unchanged.

**161 fresh pairs / 322 complete loss-free captures / 576,680 frames / 2,834
snapshot sets pass**, with all **272 actual old011 same-tier controls** passing.
Canonical CPU/WRAM/clocks/devices/full APU+scheduler/output, complete journals,
identities, exact cost partitions and per-site/global sums are independently
checked. Source gameplay and normalized writer facts pass for old50,
previous29 and new25. Receipts: `native-012/counter-audit/` and each group's
`independent-review.json`. Current narrow/wide natural routes reach
**89.3792% / 89.4043% native guest cycles**; these are bounded execution shares,
not campaign completion or measured game speed. Lookup-only CPU measurements
must not be promoted to a game-speed result.

Host cost:42 sequential native runs /252,000frames, six warmups plus36 balanced
measurements. Paired median service CPU versus011 is +0.3671% narrow /+0.2955%
wide; direct versus same-binary legacy is -0.8147%/-0.5826%. Narrow old/new
pairs range -4.19% to+14.44%, so do not promote the medians to an overall speedup
or a significant regression. Separate wide/narrow cohorts do not isolate renderer
CPU. SDL discovery paths differ, but actual linked static library bytes, all
public headers and generated revision match; compiler/flags/resources match.
All42 runs retain exact guest counters/final witnesses and actual lookup modes.
See `native-012/host-cost/post-audit.json`; no forced-reference timing cohort.

New25 qualifies six original ability grants, six known-orb revisits, five item
chests, four opened-chest reloads, full-inventory/empty controls and Moon Tribe
success/timeout. It has 83,500 source-reference frames / 142 snapshot sets,
11 wide cases and 21 strict original writer events per fresh tier. Grants use
original writers and form/return paths, without learned/form/control pokes.
Trial setup explicitly uses **255 STR / 40 DEF / infinite HP** and positioning;
actual melee reduces the original six enemies to zero before the countdown
ends, and original gate/statue/item writers execute. Its no-attack control has
15 identical initial artifacts and times out with six enemies at 6 HP, no
reward. Full-inventory, empty-chest and Mushroom fixtures use **255 DEF**;
full-inventory setup supplies 16 private Herb slots, not earned items.

Only the loss-free first-enemy strict trial death store is qualified in source
support. The broad six-actor watch capped and remains excluded; do not claim
six loss-free strict death-store captures. Fresh pairs separately qualify actor
states and original quest reward stores. New25's older011 witnesses are forced
reference only, so no old-native percentage gain is claimed for those routes.
See `native-012/new-routes/completion.json`, `source-semantic-audit.json` and
`retained-attempts.json`. Newer GaiaLabs input masks differ from stock; final
grant witnesses bind verified stock instructions and actual observations.

Retain the 1,415 raw APU clock-file differences, 19 aspect raw strict failures,
normalized word/byte grouping limits and historical004 strict17/28 result.
Passive copied-owner load, aspect full-frame comparisons, continuation-off and
legacy lookup controls pass. Raw fresh SAVE/RESTORE core/APU identity and
Vampire bomb rescue remain unqualified. Garden crossings, failed prerequisites
and source/decoder calibration attempts stay excluded. GaiaLabs dev-build/
module identity is still pending; the clubhouse/Erik music report is deferred.
All **39 owner input hashes are unchanged**, and installed005 is untouched.
Both native feature switches remain explicit private opt-ins with interpreter
fallback; no launcher option for unsupported functionality is added.

Cleanup started from 61.67 GiB logical. Old cold outputs through010 use the
verified archive `9cf7c5a723eaaf414fb0f6515b572fe8eacf37cd489121485f3aa21b41c5550a.zip`;
its restore/index receipts remain private. Redundant **011 raw outputs were
retired directly, not archived**, after all old011 comparisons completed.
Their metadata, scripts, source profiles, saves and build masters remain, but
the retired raw files have no archive restore path. All current012 raw evidence
is retained; disposable runtime copies have matching protected masters and
`native-012/cleanup/runtime-master-restore-map.json`. Earlier copied executables
were separately compacted with SHA/CRC/receipt checks; do not add operation
counts together as a final size or recreate an existing archive.

Final full inventory: **22.583 GiB logical (24,247,954,336 bytes)**, down from
**61.670 GiB**. All 39 owner file hashes remain unchanged, and all current012
raw qualification evidence is preserved. Preserve current012 consumers, build
masters, ROM/MSU/music, saves, owner inputs and retained metadata. Future
comparison of directly retired raw011 data requires a new qualification from retained inputs, not a
claim that an archive can restore it. See [cleanup usage](docs/PROJECT-CLEANUP.md).

## Completed continuation — native batch 011

[Batch 011](docs/NATIVE-BATCH-011.md) compiles selected actor/LZ instruction
effects at actual continuation PCs inside the existing owning interpreter
event loop. It does not manufacture call roots/stack frames, call the decoder
and relabel it, skip bus fetches, or remove boot/MMIO/NMI fallback guards.
The generation-time helper closure specializes fixed opcodes and operands;
data/address state remains live. Complete byte/mode/live-PC, plain-mapper,
owner/interrupt and policy guards precede execution. Interpreter/state layouts
are unchanged. All unsupported work retains interpretation.

Requires private AOT + full clean stock identity +
`IOG_NATIVE_CONTINUATIONS=1`; the separate poll switch remains
`IOG_NATIVE_RDNMI_POLL=1`. Both default off. No public launcher option or
installed-game replacement. Optional `IOG_NATIVE_CONTINUATION_STATS` writes
per-PC/mode totals only at exit; timing runs omit it.

Final candidate `native-011/build-final/babel-recomp.exe`, SHA-256
`7bb1dc8882b7061a36858c748d5d3fbc55576b67fc26d020a1535250831fc2bb`;
graph `native-011/graph-final/generated/program_manifest.json`, SHA-256
`52a2e75e753440e4d2f468dd38c21a4a67b607271c7afde7dbb2aaf60bf3608d`.
Graph:366 roots/1,316 contexts/1,233 eligible/83 LLE. All1,219 previous bodies
are byte-identical;14 added,231 new instruction contexts independently decoded
through RomAtlas. All301 historical source observations retained with136
current inputs. Continuation plan:240 source contexts/960 physical aliases/
31 fixed opcode bodies; compiled/planned sites are distinct from executed ones.

136 fresh pairs pass, including29 new cases. Natural6,000-frame shares:
**86.5089% narrow /86.5343% wide**, up from82.9903%/83.0169% in010.
Narrow continuation work:2,002,405 instructions/7,775,406cycles. Controlled
probe attribution: LZ1,182,998insns/4,530,132cycles and actors819,407insns/
3,245,274cycles; unrelated costs/poll/generated-body totals unchanged.
Guest execution shares are not content coverage or host-speed evidence.

Independent final136 audit:272 complete loss-free captures/409,680frames/
2,550snapshot sets, all960 site counters exact, zero reference native counts.
222 actually observed contexts: bank82LZ/bank83actors. Generic continuation
73,332,779insns/288,940,458cycles; actors60,192,022/238,592,992 and
LZ13,140,757/50,347,466. All107 old cases have exact per-PC substitution,
unrelated costs/poll totals unchanged. Selected actor residual26,355insns/
98,921cycles remains guarded; no universal selected-site execution claim.
See `native-011/counter-audit/fresh136-capture-audit.json`.

New29:21 additional combat rooms, two Aura successes/two no-item controls,
Vampire catch-up rewards+guarded8x, Solid Arm authored return/walking and a
bounded logical reload/resumed-input case. All29+independent source observation/
store contracts pass. Fresh SAVE/RESTORE raw core/APU/scheduler identity and
Vampire bomb rescue remain unqualified; failed probes retained. Source witnesses
are interpreted010 only; no earlier native-gain claim for new29.

Retain1,273 raw APU-clock file differences,19 aspect raw failures, log-grouping
limits and strictold00417/28. Passive copied-owner300frames passes; aspect
67same-binary/134cross010 fullframes pass. Continuation-off controls (poll fixed on)
preserve the exact010 counters/path. All214 actual same-tier010 controls pass.

Same-binary continuationOFF/ON hostcost:56 sequential runs/336,000frames,
all fingerprints and exact counters pass. Mixed-native frame-service CPU
**+0.7609% narrow /+0.7126% wide**; forced-reference controls+1.0657%/+1.0905%.
Wider/narrower native median cost is+7.0194% withcontinuations/+6.9565% without;
descriptive headless/software cohorts, not isolated raster CPU or physicalFPS.
Keep explicitopt-in/defaultoff; no speedup claim. Receipts `native-011/host-cost/`.
345 completed executable copies/5,003,156,992bytes compacted tothree verified
payloads/15,843,710bytes with restore index; all builds/other evidence retained.
No release or installed-game replacement.

Protocol proof:3,979pairs/98,107checks; emitter proof:1,204,992scenarios/
3,646,376checks across205 opcode forms,53,200 hardware word paths.
Decoder-relabel, clock/frame and missing/double/stale-fetch mutations fail as
intended. Final frozen SDK suite774pass/two skips; its one Windows child-output
encoding warning remains recorded, and affected5 tests pass inheritedUTF8
with warnings-as-errors. Final title146pass. No production edits after the
qualified final candidate.

Official main remains inventoried e98dc63 at the November9 closeout refresh.
263–266 have no new replies;250/251 remain open/unmerged, maintainer heads
preserved. No new confirmed upstream defect. All work remains Original stock;
GaiaLabs dev-build identity/module selection is still pending. The clubhouse/
Erik music report remains deferred. Installed005/all39 owner inputs protected.

Next work should start from the actual final residual/cost and host timing
receipts. Profile the wider renderer separately before choosing a speed fix.
Broader/compound continuation execution needs new ownership and
per-instruction event proof; do not invent call roots or relax the four NMI
floors. Do not rebuild old validation archives or repeat completed audits.

## Previous continuation — native batch 010

[Batch010](docs/NATIVE-BATCH-010.md) enables compiled effects for the two RDNMI
poll instructions inside the existing bridge's exact per-opcode event loop.
It does not skip iterations, fake a latch, call the opcode interpreter and
relabel it, or remove the generated MMIO/boot/NMI guards. `interp816` and guest
state layouts are unchanged; separate native-poll counters identify the work.
Private AOT build + clean stock identity + `IOG_NATIVE_RDNMI_POLL=1` are required.
Forced interpretation, unsupported modes/mappings/context and default builds
keep fallback. See the actual-core production-callback proof and negative
interpreter-relabel control in `native-010/poll-protocol/FINAL-RECEIPT.json`.

Final candidate `.local/batch-001/native-010/build-poll-final/babel-recomp.exe`
SHA-256 `52cb4078f679f9dad90fbfd256bef41753bca188398c3888bc1ad955c09dc7e8`;
graph `native-010/poll-v2/generated/program_manifest.json`, SHA-256
`8b0dbafbba97053c61b3775b3874d6fbc1d09054e0e1ff68d489ca8816b5bc82`.
Graph:358 roots/1,300 contexts/1,219 eligible/81 LLE. All1,163 old bodies are
byte-identical;56 added bodies/486 new contexts independently decoded.
107 current +194 historical inputs preserve all prior source-root lineage.
V1 omitted22 older observations/eight native bodies; retain its superseded
5be918... build/receipts, and do not call it the qualified final graph.

Natural native share is **82.9903% narrow /83.0169% wide**; poll disabled gives
40.2820%/40.3216% in the same binary. Natural narrow poll attribution is
23,596,023 instructions/94,378,505 cycles; generated-native89,016,872 cycles
and other per-PC costs remain unchanged. This is guest-cycle execution on
bounded routes, not campaign/content coverage or a host-speed guarantee.

107 fresh pairs/214 complete loss-free captures/314,040 frames/1,924 snapshot
sets pass canonical CPU/WRAM/devices/full APU+scheduler/output. Independent
official-loader, cost-partition and saved-binary/frame/trace proof is in
`native-010/counter-audit/fresh107-capture-audit.json`. Groups:
`qualification-final-v2`29, `mechanics-final-v2`28, `previous20-final-v2`20,
`new-mechanics-final-v2`30. All154 same-tier009 controls pass; all prior77 gain
native share. Owner-copy and aspect checks pass, including67 same-binary and
134 cross009 presented frames. Feature-off controls preserve fallback.

New30 spans27 new rooms, allthree forms,16 widescreen cases,28 original HP/death
contracts,3 no-A controls, Solid Arm death, both Vampire deaths and a settled
Great Wall DEF40→41 reward. Partial fights stay partial; boss death is not
quest/ending completion. New30 source witnesses are interpreted009 only, so
their68.4582–84.8273% native shares do not establish an old-native gain.

Preserve961 raw APU-clock differences in the current107 cohort,19 raw aspect
failures, word/byte log-grouping distinctions and old004 strict17/28. Canonical
equality does not waive them. The deferred clubhouse/Erik music report remains
untouched. GaiaLabs dev-build identity/module selection is still pending;
separate Original/GaiaLabs edition constraints and credits remain.

Protocol proof:2,633 paired scenarios/52,709 checks pass, with every deadline
1..160 acrossaliases/FastROM/Xwidth and realIRQ/NMI/RTI/ownership/refusal cases.
The decoder-relabel negative correctly fails3,374 counter checks;009 guard
regression still passes70. 753 existing v2 tests pass(two skips), plus both
frozen new protocol tests and145 title tests. Initial broad collection captured
a changing test fixture and retained two fixture failures; final focused source
passes. No production source changed after the frozen candidate/proof.

Next targets: actual RTL/deadline continuation ownership for actor and Quintet
LZ loops, not more fake roots. `native-010/discovery/CONTINUATION-DESIGN.md`
binds actual009 diagnostic routes and required inherited guest/host watermarks.
Official main remains e98dc63; no vendor replacement or new upstream defect.

Same-binary poll OFF/ON host cohort passes all56 runs/336,000 frames and exact
counter/fingerprint gates. Enabled mixed-native CPU cost is **+2.22% narrow /
+1.97% wide**; forced-reference controls are +1.45%/+1.28%. This is compiled
execution progress with a measured host-cost penalty, so keep the explicit
opt-in/default-off decision. Do not promote it as a speed fix. Receipts:
`native-010/host-cost/summary.json` and `post-audit.json`.
294 completed executable copies/4,151,687,680bytes are compacted to four verified
payloads/20,793,797bytes with restore index. Retain source/superseded builds and
all other evidence; do not recreate old archives. All39 owner inputs and005
remain protected, no new release or installed-game replacement.

## Previous continuation — native batch 009

[Batch 009](docs/NATIVE-BATCH-009.md) qualifies explicit private `--sprite-sorting`
and guarded live WRAM-address reads. Main remains inventoried `e98dc63b`.
Graph: **339 roots / 1,242 contexts / 1,163 eligible / 79 LLE**, SHA-256
`921769c084482ba9c2362338f29cf99bfc1dfa0a91edb4dae01fe05b0d18f28f`.
All 1,154 old emitted bodies are byte-identical; nine bodies are added.
Public CFG/policy and the other interrupt/boot guards remain unchanged.

Private candidate: `.local/batch-001/native-009/build-sort-v2/babel-recomp.exe`,
SHA-256 `8c584f0d841f31c406fbf59265137ba61270cd25ef834e01bbf62d0d5523e7fe`.
Natural native CPU-cycle share: **40.2820% narrow / 40.3216% wide**. Sort's
19,554,714-cycle interpreter reduction accounts for the entire natural gain;
all other per-PC costs are unchanged. Sort retains 1,299 interpreted cycles /
325 instructions under guards/resume boundaries. Do not claim universal AOT.

**77 fresh pairs / 154 complete loss-free captures / 211,440 frames / 1,294
snapshot sets pass** the executed-cycle CPU/WRAM/device/full APU+scheduler/output
contract. New20 covers 16 melee/death rooms, three no-attack controls, one real
player-contact damage case and nine original room-clear rewards. Assistance is
explicit; enemy HP/count/death/clear/rewards were not fabricated. Those new
witnesses are interpreted008 only: no measured008-native gain is claimed there.
All 114 tier-specific controls against008 match; all 57 existing cases gain
native coverage. Private receipt groups are `native-009/qualification-sort-v1`
(29 pairs using the final v2 executable despite the folder name),
`mechanics-sort-v2` (28), `new-mechanics-v2` (20), and
`current-008-comparison/summary.json`. Independent capture/Sort review is in
`native-009/sort-execution-audit/`; do not recreate its completed audits.

Preserve old004 strict failures (17/28 pass). All 191 new native raw APU-clock
files differ from the source witness while canonical full APU/scheduler/state
passes. Broad no-attack actor logs require byte normalization for generated word
versus interpreted byte stores; raw log identity is not claimed. Required fresh
HP/death write contracts are unchanged and pass. The aspect test retains its
19 raw strict differences; all 67 same-binary and 134 cross008 presented frames
match. Copied owner RTLSv10 load passes. No ordinary fresh SAVE/RESTORE,
music/hardware or campaign qualification follows.

49 new live-address tests pass all 12 operations/four M/X combinations, with
27,648 accepted scenarios, 2,304 guarded refusals, 18,432 negative controls,
32 relocated-stack scans and 32 deadline/interrupt continuations. Purity,
cache/CLI, actual-core polling and integration checks pass; 698 existing v2
tests pass (two existing skips), plus all 144 title tests. Invalid fixture/
reviewer attempts and the Windows command-limit failure remain retained.

The largest RDNMI loop **stays LLE**: guard removal fails cooperative quiescence
and real comparator-IRQ retirement. A future native island needs shared exact
per-opcode ring/step, IRQ/deadline/hook/retirement bookkeeping and guest-frame
ownership; private proposal:
`.local/batch-001/native-009/poll-feasibility/PROPOSAL.md`.
Do not fake the latch or skip the wait. Actor script/RTL ownership and Quintet
LZ are separate remaining targets; SPC upload is a hardware audio handshake.

Await Kass's matching dev build, commit, dependencies and selected modules
before GaiaLabs runtime qualification. Keep the two game editions distinct.
The deferred clubhouse/Erik music report remains untouched. No desktop control
is active; installed005 and owner settings/soundtrack remain protected.

Quiet host-cost cohort: all 56 runs / 336,000 frames match exact-build guest
counters and witness fingerprints. Median paired009-vs008 native frame-service
CPU cost is **−5.01% narrow / −3.81% wide**; forced-interpreter controls drift
+2.04% / +0.93%. This is six-pair dummy-SDL software-rendered route evidence,
not general FPS or isolated raster CPU. Private `native-009/host-cost/` retains
all timing, preflight failure and independent post-audit receipts.
209 completed runtime executables (2,906,378,240 bytes) are compacted to two
verified payloads in a 10,315,461-byte archive plus restore index. Source builds
and all other successful/failed evidence remain; no old archive was recreated.

## Previous continuation — native batch 008

[Batch 008](docs/NATIVE-BATCH-008.md) extends execution through the existing
sprite pipeline using opt-in timed live immediate reads. The graph remains
331 roots / 1,233 contexts / 1,154 eligible contexts, manifest SHA-256
`ac3c4cc24cc3e65359f8e4d20878c9230e00c97bb58f9645cd760e929577ed2b`.
Nine function bodies/16 live blocks change; all 1,145 other bodies are unchanged.
The 3,232 effective guard/alias bytes, full Sort interval, mutable ABS refusal,
four NMI-callee exclusions and WRAM restrictions remain. Public policy/CFG unchanged.

Private candidate: `.local/batch-001/native-008/build-live-v3/babel-recomp.exe`,
SHA-256 `10759ef65bbd734b7f6a8601a060e775cddcfbd0a18a91b7a37cdb38686e2f7e`.
Natural native CPU-cycle share rises **14.9396% → 31.4331%** in 4:3 and
**14.9394% → 31.4404%** in wide mode. All 57 current fixtures gain native
cycle share. This is measured execution, not new graph eligibility or campaign proof.

57 current same-binary pairs / 114 processes / 148,240 frames / 912 snapshots
pass the executed-cycle CPU/WRAM/device/full APU/scheduler/output contract.
All 114 separately tier-bound controls against 007 match. A copied-owner pair
and aspect-transition pair add 12,730 frames; 67 same-binary plus 134 cross-007
presented-frame comparisons match. RTLS v10 owner scene/form/HP/flags remain
intact. Raw strict SPC-stamp files retain the same 19 differences; old004 strict
mechanics remains 17/28. Do not waive those failed contracts or infer ordinary
canonical audio SAVE/RESTORE/hardware/campaign qualification.

Independent proof: 59 new execution tests pass across all 12 data-immediate
mnemonics, widths, aliases, decimal/carry, patch/restore and interrupt/wrap
boundaries; 639 other SDK v2 tests pass with 2 existing skips. Title checks and
current policy/option tests pass. Reuse of 007's 379 RomAtlas decodes is bound
to unchanged ROM/manifest/decoder identities; 16 new live bus plans are inspected.

Widescreen candidate removes only the duplicate ~10 MiB reset between adjacent
BeginFrame/BeforeDraw calls. Direct/repeated draws still reset. Reset-only007
control is `d915c2c1...`, identical-current-engine006 control `e934c101...`;
their settings/flags/resources and the final008 build are independently bound.
Keep the interpreter-only default and conservative sprite-prefix option;
`--region-live-immediates` is an additional explicit generation opt-in.

The isolated four-build CPU cohort passes all 64 measured +16 warmup runs
(480,000 frames). Final008 versus original007 median frame-service CPU cost
is **−9.10% narrow / −11.86% wide**, ranges −9.52..−8.83 / −12.17..−11.54.
Reset-only wide improves −3.40%; timed-live versus reset-only improves
−9.18% narrow / −8.66% wide. Same-engine graph007/006 is −0.38% / −0.43%,
so the earlier +4.73% whole-build result does not reproduce in this controlled
frame-window test. Stage CSVs are WALL measurements; frame-service CPU excludes
startup/shutdown/export. Limits and full ranges remain in batch008's report.

Profile validation is also improved: an isolated 229-input pair uses
131.234375 → 5.75 CPU seconds with identical 19,332 decisions/341 raw roots and
all identities/metadata. This is generator cost, not game speed. Reported
official-source bugs: [#265](https://github.com/RetroPortingToolKit/snesrecomp/issues/265)
(repeated boundary canonicalization) and
[#266](https://github.com/RetroPortingToolKit/snesrecomp/issues/266)
(existing first-entry-hook open-bus observation; no demonstrated final-state
corruption). New exact pre-live snapshots use a preceding NOP and do not fix266.

Receipts: `native-008/current-007-comparison/summary.json`, `structural/`,
`live-immediate-proof/FINAL-RECEIPT.json`, `profile-validation/actual-profile-parity.json`,
`aspect-transition/completion.json`, `owner-load/attempt-001/summary.json`, and
`widescreen-cost/`. Installed005 and owner settings/saves/music stay separate;
the deferred clubhouse report remains untouched. No GaiaLabs dev build has
arrived; its edition adapter still awaits the exact recipe/identity. No release.

All 136 title tests pass on final source; SDK v2 is 639 passing +59 separately
executed new cases, with 2 existing skips. Independent source review found no
new actionable bug. Keep the known first-hook/raw-stamp/audio gates explicit.
Completed executable copies are compacted:129copies/1,787,511,296bytes into
four payloads/20,511,733bytes in `native-008/completed-runtime-input-binaries.zip`,
with `runtime-input-binaries-compaction.json` restore map. Builds and all other
evidence remain; no old archive was recreated.

## Previous checkpoint — native batch 007

[Batch 007](docs/NATIVE-BATCH-007.md) qualifies a conservative sprite-prefix
candidate against unchanged integrated SNESRecomp main `e98dc63`.
Its graph has 331 roots / 1,233 variants / 1,154 eligible contexts, retaining
all previous 1,120 eligible contexts. RomAtlas matches all 379 new instruction
contexts; all 3,232 retained guard/alias addresses and four NMI exclusions pass.
The full Sort interval `[03C5FF,03C714)` remains interpreted. Six later mutable
immediates tail to the interpreter before effects; no mutable ABS promotion.

Private gameplay binary: `.local/batch-001/native-007/build-sprite-prefix-v2/babel-recomp.exe`,
SHA-256 `4ccb4637e80307c6f4a6a29a4df4da7f4d8968b84b807fec44896fa6840110f6`;
graph `native-007/sprite-prefix-v2/generated/program_manifest.json`,
SHA-256 `ac3c4cc24cc3e65359f8e4d20878c9230e00c97bb58f9645cd760e929577ed2b`.
57 fresh same-binary pairs / 114 processes / 148,240 frames / 912 snapshots
pass the existing executed-cycle comparison contract; all 114 separately
bound batch-006/007 tier controls match. Natural native CPU-cycle coverage
rises from 12.8307% to 14.9396% in 4:3 and 12.8268% to 14.9394% in 16:9.
Coverage is not host speed, per-entry execution proof or campaign completion.

The separate five-fixture whole-build CPU benchmark completes 120 measured
processes plus 20 warmups with every final-state/tier control passing. Median
new/old native process-CPU changes: natural 4:3 −1.63%, wide +4.73%, inventory
−2.20%, Shadow Aura −1.50%, Viper −2.82%. Wide has observed higher median cost;
pair spread/interpreter drift prevent a general speedup claim. Startup/layout
and diagnostic support are included, so this is not isolated graph attribution.
All owned workloads are stopped. `native-007/host-cost/completion.json` and
`control-analysis.json` retain full pairs/control ranges; contended warmups
are excluded. Keep the preset opt-in; profile/isolate widescreen cost next.

An additional copied-owner F1 pair preserves observed state/flags. Two
6,065-frame in-session 4:3/wide/4:3 runs match, including all 67 presented
frames. Separate TRACE diagnostic `aa71ee49...` checks all ten live cartridge
words at seven stable checkpoints and confirms the existing one-frame latch.
Its identity is separate from the TRACE-disabled gameplay binary.
Raw strict aspect comparison remains failed on 19 SPC host-beam logs;
canonical executed-cycle/full APU/scheduler comparison passes. Historical
mechanics replay remains 17/28 passed. Retain every failure and its scope.
Ordinary audio SAVE/RESTORE and physical hardware gates remain open.

The public `--sprite-prefixes` preset is opt-in and leaves default/public
policy/CFG guards intact. 133 title tests and 44 focused SDK tests pass with
the [updated isolated tools](docs/TOOLS-NOV08.md). The installed 005 game,
owner settings/saves/music remain separate; no release was created and the
deferred clubhouse music report was not investigated. New confirmed Windows
TCP screenshot JSON escaping bug is reported upstream as
[#264](https://github.com/RetroPortingToolKit/snesrecomp/issues/264).

[Edition identity contract](docs/GAME-EDITIONS.md): at least Original and
GaiaLabs, with separate future save/settings/native namespaces. No edition
picker/import adapter is enabled. Kassiven says his work is in development
and may take a month to clean up; a rough current snapshot with source/module
recipe is sufficient to start compatibility work. The owner has a suggested
DM reply, but no agent sent a DM and no dev build has arrived.

Private receipts: `native-007/current-006-comparison/summary.json`,
`native-007/structural/`, `native-007/refusal-proof/`,
`native-007/aspect-transition-runtime/FINAL-RECEIPT.json`,
`native-007/owner-load-check/attempt-001/summary.json`, and
`native-007/public-preset/`. Keep all evidence beneath the single ignored
`.local/batch-001`. Do not recreate the completed batch-006 archives below.
Final fixed-driver reproduction receipt is
`native-007/public-preset/fixed-driver-cache-hit-receipt-attempt-003.json`:
48 banks reused, zero emitted, all 88 outputs plus `funcs.h` exactly match
the executed graph's inputs. Earlier short timeouts and different-analyzer
metadata remain separate failed/nonmatching evidence.

Completed batch-007 run binaries are deduplicated separately: 121 copies
(1,670,158,848 bytes) map to two verified payloads in the 10,547,919-byte
`native-007/completed-runtime-input-binaries.zip`. The adjacent
`runtime-input-binaries-compaction.json` maps original relative paths and
receipt hashes to archive members. Build executables, all receipts, scripts,
states/captures and failed evidence remain; no old archive was recreated.

## Previous checkpoint — native batch 006

[Batch 006](docs/NATIVE-BATCH-006.md) integrates checked SNESRecomp main
`e98dc63b474d5469ad984490e04eb0b0496ec62e` with full preservation inventory.
The expanded private graph has 328 roots / 1,199 variants / 1,120 eligible
candidates; 19 new node contexts include 16 eligible candidates and three
retained LLE contexts. All previous guards and four NMI-callee exclusions remain.
RomAtlas independently matched 274 new instruction contexts.

Private candidate: `.local/batch-001/native-006/build-expanded-v2/babel-recomp.exe`,
SHA-256 `c028093dee06ba4ebcfbce97659ff37fe41ee87b0a98cc70edd3c31c9002dfda`;
graph `.local/batch-001/native-006/expanded-v2/generated/program_manifest.json`,
SHA-256 `a5acf97ce11e900aded284ef3357a3cdbb690b64b22b8607532f5ab6cf5513ba`.
57 current same-binary pairs / 114 fresh processes pass CPU/WRAM, cycles,
device logs, full APU/scheduler and final output. Two inventory fixtures show
small native-cycle gains; the natural route remains 12.8307% / 12.8268%.
An independently copied current owner RTLS v10 state also loads correctly;
owner scene/form/HP and story flags remain intact, with strict new-tier parity.

Do not overwrite the installed 005 binary automatically. Strict historical
mechanics replay remains 17/28 passed; failed cross-version witnesses remain
failed. A private A/B reversing only upstream #258 attributes the full natural
route's changed CPU/WRAM/APU timing to its corrected no-overshoot scheduler.
A 353-pixel frame-1500 presentation difference remains unisolated. Ordinary
audio SAVE/RESTORE, physical audio/controller/GPU and current host-cost gates
remain separate and unqualified. No release was created.

The offline GaiaLabs module inspector has 17 synthetic checks and a passing
real pinned-source preflight. The actual raw-map override/rebuild path is now
traced; see [module integration](docs/GAIALABS-MODULE-INTEGRATION.md).
Mesen2 MCP 0.6.0 has a private headless readiness check (81 tools, 15 checks),
with owned process stopped; it is not external parity proof.
[Reference operation](docs/MESEN2-REFERENCE.md).

All 100 title Python tests pass. [Framework results](docs/FRAMEWORK-NOV08.md)
retain platform/setup failures and two inherited MSU fixture failures explicitly.
The stale local folded-branch workaround was removed; maintainer #250/#251
heads already contain the correct shared cost handling and were not overwritten.
The verified official Linux C-test link bug is reported as
[#263](https://github.com/RetroPortingToolKit/snesrecomp/issues/263), with the
one-line local test-link repair. No deferred music fix was attempted.

Completed per-run executable duplicates are compacted: 184 copies (2.51 GB)
map to four checksum-verified payloads in the 20.3 MB private
`native-006/completed-runtime-input-binaries.zip`, indexed by
`native-006/runtime-input-binaries-compaction.json`. Retained build binaries,
all receipts, scripts, states, traces and output evidence remain in place.
Restore a copied run executable from the indexed payload if needed; do not
recreate these completed archives.

Next stock-ROM native lead: `native-006/discovery/culling-feasibility.json`
records eight mutable immediate sites versus two mutable absolute-address
sites. Existing `live_operand` refuses the latter. Keep the complete
`SortActorsByDepth` range `$03C5FF..$03C714` interpreted in any experiment;
six remaining immediate-only sprite sites could use conservative refusal.
Paired-owner unwind and current source/cache/alias identity still need focused
execution proof before any public guard narrowing. The current guard is intact.

## New GaiaLabs developer references

**Pending owner DM:** on November 8 the owner was told this is the point to
request the offered current dev patch/build, exact source commits, ordered
module selection, dependency lock, output ROM hash and `.bso` if needed.
Public branches are unchanged; package Git heads differ from current source,
and the public development script selects Apocalypse Gaia while leaving the
new minimap-v2/widescreen commented out. Do not invent the intended profile.
No developer build has been received and no DM was sent by the agent.

The owner relayed the developer's current baserom docs and patch tree on
November 6. [Developer notes and integration queue](docs/GAIALABS-DEVELOPER-NOTES.md)
record both links, inspected revision, the older-library warning, options menu,
key-item auto-use, full world-map movement, new minimap and widescreen-room
reports. Options/auto-use source was located. The later `IOGRetranslation` dev
module link locates the new minimap, walkable-world-map and bsnes-hd widescreen
code/maps, including `sc08`; see the notes for exact identities and dependencies.
Its inspected rebuild script leaves minimap-v2/widescreen commented out. Native
compatibility remains untested. Consult this before the next native batch.
The same note also records the developer's Gaia Mapper (`maps.gaia.studio`)
and Gaia Spriter (`sprites.gaia.studio`) links; initial page HTML was inspected,
but editor operation and native import/export compatibility remain untested.
Screenshot follow-up records raw editor-map import during rebuild, the request
to work directly with current code, and `Azarem/mesen2-mcp` 0.6.0 as a reference
testing lead. Its docs were inspected; no MCP installation or connection was made.
No game code or owner data changed during the November 6 reference collection.
The November 8 work is recorded above. Older checkpoint details below retain
their original dates and are not claims about the newer candidate.

## Clubhouse music report

November 3, 2026: music stopped in the clubhouse when Erik entered with the
message about the missing princess. Leaving the clubhouse did not restore
music. Loading the clubhouse save with F1 restarted it. Owner explicitly asked
to record this only and defer investigation/fixing because weekly usage is
nearly exhausted. Batch 020 later reproduced and corrected the scripted
MSU-1 restart. The original report and the assisted retest both involve
Erik's dialogue and leaving the clubhouse.

Installed local build (unchanged): [widescreen/mod batch 005](docs/WIDESCREEN-MODS-005.md),
SHA-256 `00429989aabf5cf2d0d0ee9846fa7a2fd490185237863c5aa587c078b280e8bd`.
South Cape margins now use live decoded map data; the classroom uses an explicit
authentic-width terrain fallback. The run option was disabled in the owner's
settings and is now exposed under Convenience. Inventory/dialogue dash leakage,
live cheat option loading and immediate-load MSU track startup are corrected.
Owner saves/settings/bindings/music were not changed. Earlier 16:9 tier parity
did not establish correct offscreen content; retain that distinction.

## November 3 framework contribution checkpoint (historical)

The maintainer requested three focused timing PRs. Their reviewable source
patches and current qualification limits are in
[contributions/snesrecomp/205](contributions/snesrecomp/205/README.md).
They were [delivered upstream](https://github.com/RetroPortingToolKit/snesrecomp/issues/205#issuecomment-6614160563)
with 640 passing source tests, two existing skips and 56 matched cost runs.
The prerequisite fixes merged during batch-005 verification: upstream main is
now `f6912cd74e06eb21329aeb5c929d7f374479db80`. The changed-file preservation
inventory and three-way integration are complete, with 644 Python tests and
12 Rust tests passing. The verified 5ed0138 checkpoint remains private and
separate from the freshly checked current merged-head executable. The refreshed
three-patch timing series now applies to f691 and passes 643 source checks with
two existing skips. The owner separately authorized the new public framework
fork and PR submission: [#248](https://github.com/RetroPortingToolKit/snesrecomp/pull/248)
is ready for review; [#250](https://github.com/RetroPortingToolKit/snesrecomp/pull/250)
and [#251](https://github.com/RetroPortingToolKit/snesrecomp/pull/251) are stacked
drafts with focused diff links and explicit dependency/qualification limits.
Initial upstream fork CI reports `action_required`; local passing tests are
separate from upstream workflow approval/results.
The [rebased source and integrated results were delivered upstream](https://github.com/RetroPortingToolKit/snesrecomp/issues/205#issuecomment-6615719490).
Do not duplicate the merged repairs or present the old preparation base as the
requested merged base. Extracted-stack source
checks pass, but fresh ordinary current-build save/load revealed a canonical
audio-continuation difference shared by both tiers. The strict failed check is
recorded in the [consumer report](contributions/snesrecomp/205/QUALIFICATION.md).
The game/vendor source and selected executable remain unchanged by this
upstream contribution preparation. The separately authorized
`rages4calm/snesrecomp` fork hosts the engine series. No game release exists.

Batch 004 established a **route-qualified private mixed-native baseline**, with a fixed
combat input/vblank ownership bug and **61 matched cases / 122 fresh runs**.
The natural
6,000-frame classroom-to-South-Cape route matches retained interpretation in
4:3 and 16:9. Native CPU-cycle shares are **12.8307% / 12.8268%** respectively;
this is partial native execution, not a fully native game or campaign proof.
[Current evidence, failures and reproduction](docs/NATIVE-BATCH-004.md).
The corrected input model changes the workload; earlier percentages are not
direct performance baselines. Actual assisted kills/rewards at 1x/8x, seven
ability effects with nine controls, four boss defeats and four 16:9 stress
cases now pass. Boosted boss stats do not qualify normal weakness timing.
Also verified: 23 assisted area visits across all four guide parts, two inventory
open/return cases, and original Freedan/Shadow transformation roundtrips.
The teleport prerequisite was an undismissed scene-title input loop. Source
request context and real Dark Space prerequisites are now recorded; assistance
does not count as earned story progression.

Tested batch-004 source is published at
[`1ea3ab4`](https://github.com/rages4calm/babel-recomp-companion/commit/1ea3ab4a46af8a5d39f8ab991990c88b36fd31d5).
The combat input/vblank ownership bug is reported as
[upstream #242](https://github.com/RetroPortingToolKit/snesrecomp/issues/242),
with the ROM-free actual-core reproducer. Earlier batch-003 source is published
at `bf826a377ff608fd4c524ba0e67b315c9c4fe4ee`.
Default v2 indirect bank-carry mismatch is reported as
[upstream #240](https://github.com/RetroPortingToolKit/snesrecomp/issues/240),
with a ROM-free reproducer; this is separate from the tested opt-in pointer
recipe. Current timing results extend the existing
[#205 discussion](https://github.com/RetroPortingToolKit/snesrecomp/issues/205#issuecomment-6589796017).
No release was created.

## Current source and decisions

- Fork: `rages4calm/babel-recomp-companion`; original Babel author **mr0ta /
  mrOt4**, support link, full credits and licenses preserved. Lagoon, EarthBound
  and shared Companion projects were read-only references.
- Latest checked/integrated SNESRecomp source: `e98dc63b474d5469ad984490e04eb0b0496ec62e`.
  Batch 006 above records current source and candidate identities. The installed
  005 executable retains `f6912cd74e06eb21329aeb5c929d7f374479db80`.
  A three-way preservation audit retained Babel's game-specific changes;
  `framework_pins.txt` also records the matching nested-library versions.
  [Current changed-file integration and fresh checks](docs/FRAMEWORK-F691.md).
  Newly opened upstream [PR #241](https://github.com/RetroPortingToolKit/snesrecomp/pull/241)
  changes APU/DSP/DMA timing but is unmerged and was not adopted in this batch;
  integration needs a delta inventory and fresh qualification after review.
  The pinned Babel UI has two appended seed-compatibility fields; Gaia uses
  its existing in-game settings overlay, with the new Mode 7 control migrated.
- CompanionLauncher 0.2.0 packages are pinned; the game adapter preserves native
  INI/bindings, rejects stale writes and avoids creating partial first-run configs.
  Mode7Enabled and Off/On/Adaptive VSync reflect the updated engine. Full remapping
  and mod management remain available through Babel tools.
- RetroAchievements (December 1, owner decision) replaced the local
  CompanionAchievements system, which was removed with its catalog, browser and
  launcher page. The framework's rcheevos 12.5.0 client is built in, Casual only;
  Gaia's blocks and the (empty until reviewed) GaiaLabs conflict table are in
  `src/iog_ra.c`; the launcher signs in from its RetroAchievements window.
  [Player guide](docs/RETROACHIEVEMENTS.md); vendor deltas are listed above.
- Dedicated launcher **Cheats and Mods** shares native settings with the in-game
  menu. Source-guarded room-clear rewards support 1x–8x; no movement multipliers.
  Cheat eligibility is sticky for the process session, ready for future live
  achievements. [Controls](docs/CHEATS-AND-MODS.md), [engine guards](docs/CHEAT-RATES.md).
- New transparent game/launcher icons are embedded at nine Windows sizes.
  [Artwork, provenance and converter](res/branding/README.md). Computer-control
  runtime was released after visual checks; previews are closed.

## Retained batch-004/005 evidence

| Check | Result and boundary |
|---|---|
| Windows source builds | Interpreter-only and private generated-code builds linked with Clang/Ninja. Final development package is interpreter-only. |
| Stock cold boot/input | 3,600-frame CPU/WRAM traces matched between the two configurations; final interpreter build reproduced hash `a5573d387c5a744337f72410902330e4d2c2388abf310559feafc763a599bd64`. Visible sea/intro text checked; 342x224 and 256x224 framing captured. |
| Native execution | Batch 004: 312 roots, 1,180 variants / 1,104 eligible candidates; all earlier roots/eligible variants retained. Actual corrected-route native share **12.8307% in 4:3, 12.8268% in 16:9**. A source-verified separate math leaf was removed from the polling range; 6,224 explicit PC/alias guards and inherited function exclusions remain. Counts are not executed/qualified-function coverage. |
| Natural gameplay comparison | 6,000 frames from cold boot through classroom dialogue, directional movement and the South Cape transition. Exact CPU/WRAM trace, CPU/master totals, 13 memory/PPU/APU/DSP/PCM-ring/port-scheduler snapshots, DMA/PPU journals, and full final output including widescreen margins. CPU audio-event stamps match; batched SPC beam tags are explicitly separated from matching event/sample/state evidence. |
| Framework regressions | Current merged framework: 644 Python tests pass with 2 existing skips; 75 title generation/comparator/replay tests and 243 subtests pass separately. Twelve Rust checks pass. Actual scoped-read/RDNMI/IRQ/snapshot and parser/ticker checks pass, as do 432 bridge checks per bus mode, CPU bus/latch and 27 interrupt-tail checks. |
| Assisted areas/mechanics | 23 area entries, inventory and corrected form roundtrips; six actual room-clear reward cases, two no-repeat reloads, seven original ability effects plus nine controls, and four continuous boss fights pass on one final binary. Fresh Castoth/Viper HP-zero writes are required. Four additional full-width 16:9 stress cases pass. Exact SPC cycles, full audio/PCM/queue state and output match. Explicit stats/positions/learned bits/item assistance; no earned story or normal boss difficulty claim. |
| Launcher/mods/icons | 30 adapter +47 importer +7 activation +21 native-mod tests. Room-reward helpers/source: 136 assertions; actual callbacks with host stubs: 656 assertions. Final-engine assisted 8x/native versus 8x/interpreter comparison passed; separate 1x control passed 8 reward-effect assertions. Native launcher UI/draft/Revert and its title-bar icon reviewed. Both rebuilt PE icon groups match all nine source ICO frames. |
| Achievements foundation | 100 synthetic checks through the actual shared core/presentation. No live unlock claim. |
| Music import | 47 importer checks plus 7 native activation checks. The owner's JUD6MENT ZIP imported once, all 28 track hashes verified, original credits DOCX retained and original ZIP hash unchanged. |
| Music runtime | Four paced 900-frame cases: full JUD6MENT pack, absent selected folder, partial synthetic pack missing title track, and original audio. All booted/captured output and delivered samples to SDL's dummy device. Full pack started title track 1; absent/partial selections retained original audio. |
| RomAtlas | Current 8,192 mechanic/route contexts passed: 3,122 new decodes, 5,070 identity/byte-matched reused checks, zero mismatches. All 248 cartridge transfer targets checked; three WRAM targets remain unverified/interpreted. Separate 72-context math-leaf audit. Structural evidence only. [Method/provenance](docs/ROMATLAS-PLAN.md). |

No physical controller, speaker output, campaign, natural combat reward,
save-state music restoration or non-Windows gameplay has been qualified here.
Assisted/teleported/flag-edited checks have separate receipts and do not extend
the natural route's cold-play scope.
[Assisted testing](docs/ASSISTED-TESTING.md) records every injected field, the
checkpoint dependency and failed probes. Current assisted proof covers
actual assisted combat/rewards, seven ability effects, four bosses, 23 area
entries, inventory and form roundtrips. It does not establish earned campaign
progression, unboosted boss timing, every puzzle or original healing timing.
Early failed receipts remain failed: the inherited AOT build differed at frame 1;
an initial bridge merge missed initialization; early harness runs used invalid
button/aspect spellings or accepted black captures; a missing optional-pack path
blocked boot before the fallback fix. Later checks supersede only their stated
scope. Batch 002's failed aggregate, instruction-only, first pacing and
pre-credit/pre-PB candidates remain failed; see its detailed note.

## Working local artifacts and reproduction

```powershell
./scripts/build_windows.ps1
./companion/build.ps1 -Test
./companion/bin/Release/net8.0-windows/illusion-of-gaia.Companion.exe
python scripts/test_package_release.py
python scripts/package_release.py build windows-x86_64 --companion companion/bin/Release/net8.0-windows
```

Release steps for the launcher's updater (November 27): `package_release.py` now
writes `dist/<zip>.sha256` (`<hex> *<zip name>`) next to the zip. Attach **both**
files to the GitHub release (`gh release upload <tag> dist/<zip> dist/<zip>.sha256`),
keep the asset name `babel-recomp-<VERSION>-windows-x86_64.zip` with its single top
folder of the same name, and tag `v<VERSION>`: the updater only offers a release whose
tag parses as SemVer and whose zip name matches it, and refuses a download that has
neither GitHub's asset digest nor the `.sha256`. Build the launcher from the release
`VERSION` (it is stamped into the assembly and compared with the feed). Drafts are
never offered; pre-releases are. Updater tests: `companion/build.ps1 -Test`
(`--update-tests`); the end-to-end scratch proof is
`.local/batch-001/agents/updater/e2e.py` (two synthetic packages built from the
beta.21 zip, loopback feed, unattended launcher run).

The shared launcher package feed is the sibling CompanionLauncher checkout.
The compiled engine is `build/babel-recomp.exe`, currently the selected private
mixed-native build (SHA-256
`00429989aabf5cf2d0d0ee9846fa7a2fd490185237863c5aa587c078b280e8bd`).
Its unchanged graph/source lives only under `.local/batch-001/native-004/expanded-v2/`;
`inputs/` there retains the earlier immutable `fa3a2502…` baseline. The current
frozen executable is `.local/batch-001/wide-005/build/upstream-f691/babel-recomp.exe`.
The earlier `5ed0138b…` checkpoint stays in `wide-005/build/selected/`.
Fresh visual/control/music evidence is under `wide-005/`. The older proof index is
`native-004/selected-proof-index.json`; replay plans/reports are under `replay/`.
`./scripts/build_windows.ps1` still builds an interpreter-only package candidate;
use `-NativeBatch .local/batch-001/native-004/expanded-v2 -Jobs 2` to restore
this private native build. Set `SNESRECOMP_INTERPRET_ALL=1` for retained fallback
in the same mixed executable; clear that environment variable for native play.
The one verified local music
copy is under `build/msu1/companion-packs/`; native selection is enabled in
`build/mods/preloaded/state.toml`. Use **Soundtrack → Use original audio** to
disable it without deleting music. Download opens the credited provider in the
browser; ZIP/folder import is local. [Instructions and musician credits](docs/MSU1.md).

`scripts/check_baseline.py` creates a fresh isolated runtime fixture and validates
CPU/WRAM trace and nonblack PPM evidence. `scripts/check_msu_runtime.py` creates
isolated full/partial/missing/off fixtures that reference the one private pack.
Detailed logs, failed receipts, captures, original upstream release and dependency
preservation records remain in the single ignored `.local/batch-001/` scratch batch.
Completed batch-003 v2/v3 raw run blobs are compacted in
`native-003/failed-expanded-v2-v3-raw.zip`, with a per-file verified SHA-256 index
in `failed-expanded-v2-v3-archive.json` there. Their failed receipts, manifests,
journals and seeds remain in place. Selected v4 evidence remains unpacked.
Batch 004 consolidates 1,586 duplicate runtime input files (about 2.1 GB) into
the immutable `native-004/expanded-v2/inputs/` copy, with per-file hashes in
`native-004/duplicate-runtime-inputs-compaction.json`. All 122 run receipts,
traces, snapshots, outputs, captures, settings and seeds remain in place.
Automatic approval review blocked deleting its downloaded framework checkout
(`blocked by policy`); it remains isolated there. Do not retry through a bypass.

Packaging checks both CMake mode and a retained binary execution identity,
rejects private/player data, stages source-reviewed mods rather than runtime
preferences, and includes applicable dependency notices. Music, ROMs, generated
game code, tokens, saves and gameplay captures are excluded. No public release
is authorized or published. Tag builds no longer publish automatically.

## Next bounded work

0. Obtain the developer's current profile identity via the pending owner DM.
   Use `scripts/inspect_gaia_modules.py` with clean exact commits and dependency
   metadata, then build/import that precise external profile privately. Preserve
   module order, raw-map companion actor/warp changes and all credits/licenses.
   The public 22-module script is not assumed to be the intended build.
   Continue from batch-006 receipts, not the obsolete pre-rebase patch branches.

1. Extend the qualified cohort from the current natural route and the 23
   source-backed area/form contexts, using
   [guide milestones](docs/GUIDE-RESEARCH.md) and explicitly recorded assisted
   teleports/flags/cheats. Attack/remap, assisted kills/rewards, all seven ability
   effects and four boosted boss completions are verified. Next pursue earned
   abilities/story, unboosted boss phases, broader form-dependent puzzles and
   missing transfer boundaries. Preserve the four inherited NMI-callee CFG
   exclusions until their original mode/DMA issue has its own verified repair.
2. Expand 16:9 actor/terrain/camera/dialogue coverage beyond the qualified
   classroom/South Cape route before extending to 21:9/32:9. Existing raw SPC
   beam-tag differences are diagnostic batching metadata; preserve the strict
   failed receipts and require raw-bound event-time SPC cycles plus matching
   APU state/PCM/queue in `--apu-clock cycles` mode. Batch 003 v2/v3 remain failed;
   v4 corrects extended absolute scheduling markers and boundary flushing.
3. RetroAchievements: sign in with a real account (the owner's), dump the set
   with `SNESRECOMP_RA_DUMP_SET`, review its memory logic against the native
   build and the GaiaLabs options, and fill the conflict table in `src/iog_ra.c`.
4. Build scenery map, story-flag journal and spoiler-controlled jewel assistance
   from actual game state; preserve Gaia's form-dependent puzzle requirements.
5. Add music transitions/one-shot/save-state coverage and physical device checks;
   qualify release packages/platforms separately before requesting publication.
