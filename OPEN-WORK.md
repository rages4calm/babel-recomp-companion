# Open work

What is still to do, and what was not fixed or not tested, as of December 1,
2026 (release `v0.4.7`; later sections are dated by the beta
they describe, and a later entry supersedes an earlier one on the same
point). Read `HANDOFF.md` for
how things are built and where the evidence lives; this file is only the list.

Each item says what is known, not what is assumed. "Not tested" means nobody
and no tool has looked. "Not played" means automated replays ran but no person
played it.

Play by a person is handled by testers the owner recruits (decided November
27); it is no longer listed as a gap. What needs physical hardware (a real
controller, real display scaling) says so, with a short checklist for testers.

## 0.4.7 (December 12): Apocalypse Gaia says the wide view is off

- Issue 12: with the Apocalypse Gaia patch on, the wide view refuses the changed
  game and the picture is 4:3 without a word. The option's description and
  MODS.md now say so, and when the player chose Wide view two on-screen
  messages say it a few seconds into play (`src/iog_ips.c`). Checked headlessly
  with a one-byte stand-in patch; not seen with the real patch file.

## 0.4.6 (December 7): Sky Delivery Man

- GaiaLabs' Sky Delivery Man (base patch, three towns) as option
  `iog.gaialabs/sky_delivery` (`scripts/build_gaialabs_mods.py` sky_delivery):
  players who kept the runaway laborer's secret had no way back to Freejia
  for his Red Jewel (Discord report, December 7). Each man is spawned from
  the town's camera record like the Mt. Kress spirit and does what a room-list
  spawn does (animation, $06F0 properties, sprite set $7E:4000, first pose).
  Checked headlessly from slot F2 with flag $8D set by script: all six trips'
  dialogue, the solid stop beside each man, SC->WM (route $23) and WM->SC
  ($22) world-map flights, WM->FR and FR->SC direct trips, and no man in
  South Cape without $8D. Not run: SC->FR and FR->WM (same scene changes as
  the trips that were), collecting the laborer's jewel after a flight.

## 0.4.5 (December 7): game settings in RecompLauncher

- `recomplauncher.json` adds `config` and `settings`: Window Mode, VSync, HD Mode 7,
  Volume and RetroAchievements on RecompLauncher's settings screen (launcher
  features 4 of 6), written to `config.ini` under the game's own keys. The game
  writes its full default config.ini only when none exists, so `new` carries every
  default of a freshly generated one (sprite-limit fix, key and pad maps). RecompLauncher's
  file checker reported "Looks good". Not yet seen: the settings screen used in a
  real RecompLauncher install.

## 0.4.4 (December 6): RetroAchievements on RecompLauncher

- `recomplauncher.json` says `"retroachievements": true` (store note "Works with
  RetroAchievements (casual)") and adds a **RetroAchievements Sign-In** button that
  opens the game folder: RecompLauncher's Play skips both launchers, where sign-in
  lives, and its buttons can only open folders. A Companion opened from a
  RecompLauncher install signs in for that copy. Not yet seen: a sign-in made this
  way through a real RecompLauncher install.

## 0.4.3 (December 2): the updater updates in place (issue 11)

- Issue 11: Update installed into a new `v<version>` folder beside the old one and
  deleted the old one, so the folder name changed (breaking shortcuts and frontends)
  and the launcher's own saved paths (`%LOCALAPPDATA%\CompanionGames\illusion-of-gaia`,
  never rewritten) pointed into the deleted folder. The updater now replaces only the
  package's files inside the same folder (companion/README.md "Install is in place").
- Checked: 150 synthetic updater checks, and a real end-to-end run of the launcher
  (loopback feed, scratch install with a `_rom` folder): running launcher replaced,
  restarted, backup removed, folder name kept, player files byte-identical. The same
  run in a RecompLauncher install (`recompdata`) changed nothing.
- Players on 0.4.2 or older still go through the old side-by-side updater once when
  they press Update; the README and the reply on issue 11 give the by-hand way. Close
  issue 11 once the release is out.

## 0.4.2 (December 1): bicubic Soft, Mac packages as zips

- Scaling "Soft" is a built-in bicubic filter (HANDOFF "Local deltas to the
  vendored runner for the bicubic Soft filter"). Checked by headless OpenGL
  captures of South Cape on the owner's NVIDIA card; not checked on AMD/Intel
  GPUs or on Linux/macOS drivers, and the SDL renderer shows it bilinear.
- macOS packages are `.zip` with Unix modes instead of `.tar.gz`: RecompLauncher
  only takes a Mac build from a zip, so the store showed no macOS for 0.4.1.
  Not yet seen: the store listing macOS after this release, and a person
  opening the zip on a Mac (CI checks the executable bit and signature).
- Linux stays `.tar.gz`; RecompLauncher also suggests an AppImage and a build
  in an older container (ubuntu 22.04) for older distributions. Not done.

## 0.4.1 (December 1): RecompLauncher sees the manifest again

0.4.0's Linux and macOS packages lacked recomplauncher.json and RecompLauncher's
repo check showed 0 of 6 (it read one of them). Every package now carries it,
with each system's program and needs (test
`test_every_platform_package_carries_recomplauncher_json`).

## 0.4.0 (December 1): Linux and macOS packages

`.github/workflows/platforms.yml` (manual) builds interpreter-only
linux-x86_64, macos-arm64 and macos-x86_64 tar.gz packages on GitHub runners
and smoke-tests them (layout, --help, a ROM-less start, the launcher window
under xvfb on Linux); `publish-platforms.yml` (manual) attaches a reviewed run
to an existing release. The GaiaLabs data comes from that version's Windows
zip. Not yet run: Gaia's own src/ has never been compiled on Linux or macOS
(one macOS fix made ahead: `_DARWIN_C_SOURCE` in iog_map_preferences.c).
Not played on either system by a person; macOS ships as a plain folder, not
a .app (the host writes beside its program). Player guide: docs/PLATFORMS.md.

## 0.4.0 (December 1): RetroAchievements replaces the local achievements

Owner decision: the project's own achievement system is gone and the game uses
the official RetroAchievements set (game 945, the USA ROM's MD5
`a7c7a76b4d6f6df389bd631757b91b76`), the way EarthBound Companion does. Casual
(softcore) only: RetroAchievements does not take Hardcore from this kind of client.

- **Removed:** `src/companion_achievements/` (observer, audit, catalog, progress
  writer, browser, toasts, chime), the in-game Achievements row and browser page,
  the toast-above-status workaround, `IOG_ACHIEVEMENT_TEST_INPUT`, the launcher's
  Achievements page and bundled catalog, `docs/ACHIEVEMENTS-INTEGRATION.md`.
  Players' old progress files in `UserData/Achievements` are left on disk and not
  read (said in `docs/RETROACHIEVEMENTS.md` and the launcher window).
- **Built in:** the vendored rcheevos 12.5.0 client (`runner/src/achievements/`,
  WinHTTP on Windows). Blocks, one plain line each, for the rest of the session
  (`src/iog_ra.c`): cheats (including All 50 Red Jewels and room rewards above 1x),
  a Randomizer seed, New Game+ ($0B54 low bits), Apocalypse Gaia and European
  language ROM text. The GaiaLabs conflict table is **empty on purpose**: fill it
  after reviewing the set's memory logic (`SNESRECOMP_RA_DUMP_SET=<file>` writes
  the set after a sign-in). Hardcore placeholders (ID 101000001 and up) are a
  note, not an unlock. On quit the game waits up to 3 s for unlocks on their way.
  User-Agent `IllusionOfGaiaCompanion/<VERSION> (Windows)` plus the rcheevos clause.
- **Launcher:** a RetroAchievements rail button opens a window to sign in
  (`r=login2`, the password is never stored), turn it on or off
  (`[General] RetroAchievements` in config.ini, edited in place), sign out and
  create an account. The token file `retroachievements.token` stays out of
  packages and is carried by the updater.
- **Tested:** `scripts/test_iog_ra.py` (the block decisions, the empty conflict
  table, the per-frame check), `scripts/test_ra_http_exit.py` (the exit wait
  against a loopback server: an answered request is delivered, a held one is
  abandoned after 3.0 s with no late callback), `scripts/test_iog_mods_runtime.py`
  (cheats block at once), the launcher's fake-network sign-in tests (token file,
  config.ini, refusals) and window test, `scripts/test_package_release.py` (no
  catalog, rcheevos licence required, token refused). A hidden-desktop run of the
  built game with RetroAchievements on and no token played 1,800 frames with RA
  quietly off; the game's ROM hash matched game 945 (one anonymous `r=gameid`
  lookup).
- **Not tested:** a real sign-in, the set loading, any unlock, the offline toast,
  the exit wait against the real server, and whether each achievement's memory
  logic works in this native build (needs an account; nobody signed in from
  here). The game's own launcher (`--launcher`) sign-in card and the in-game
  RETROACHIEVEMENTS rows were not looked at. The launcher click-through
  (`tests/ui --click`) was updated but not run. `docs/images/settings-menu.png`
  still shows the old Achievements row.
- **Not done:** reviewing the set against the GaiaLabs options (the conflict
  table), and whether the Retranslation's dialogue changes affect any
  achievement that reads text state.

Checked with a real sign-in on the 0.4.0 package (owner's account, title
screen only, nothing played): logged in, game 945 loaded with 45
achievements (39 core, 5 unofficial, RetroAchievements' own hardcore notice).
The set's definitions were reviewed against every GaiaLabs gameplay option
and item stacking: no conflicts (reasons in `src/iog_ra.c`), so no option
turns RetroAchievements off. Not yet seen: an unlock arriving in play.

## 0.3.5 (December 1): controller input in the background

A RecompLauncher player (Switch Pro Controller, three monitors and a TV)
reported controls going "a little janky at random times". Their log: 60 fps
outside the settings menu, and the controller reconnected once (a Bluetooth
dropout would feel like this). Changed: the game no longer reads controllers
while its window is not in front (SDL's default; it was inherited as on), so a
press meant for another window or an overlay cannot also move Will. SDL 3.4's
source confirms releases still arrive in the background. Not checked on a real
controller (needs a person: switch windows while holding a direction, come
back, nothing should be held). Asked the player what "janky" looks like.

## 0.3.4 (November 30): RecompLauncher Easy Setup

RecompLauncher now asks for the player's ROM and checks it against the CRC32
and size in `rom_identity.txt` (verified badge for unheadered USA copies);
Play starts the game directly (`--no-launcher --rom`), checked from a fresh
unzip: it boots and writes its default config.ini and keybinds.ini. The
Companion launcher is unchanged for everyone else; opened by hand inside a
RecompLauncher install (a `recompdata` folder) it does not update itself
(four more updater checks, 145).

## 0.3.3 (November 30): RecompLauncher support

`recomplauncher.json` (schema-valid) ships at the top of the release zip: it
starts the Companion launcher with COMPANION_DATA_ROOT in RecompLauncher's data
folder and lists saves and settings for backup. With RECOMPLAUNCHER=1 the
launcher never updates itself (start-up check, Update button, install and the
first-start tidy-up all off; six updater checks). Not done: one data folder
for the game, a Linux build (Easy Setup and the CRC32 check came in 0.3.4).

## 0.3.2 (November 28): auto-run on ramps

Owner found: with auto-run on, Will could not take ramps even holding Y. Cause:
auto-run wrote run speed 3 every frame, wiping the game's ramp booster (the
Incan Ruins ir21 and Diamond Mine dm41 boosters raise the dash to 4 once at
the ramp). Fixed: auto-run leaves a dash already going its way at 3 or faster,
and holding the run button runs at once. Checked on the ir21 ramp, Y+left
from the floor: auto now gives the same frames as hold (speed -4 at the
booster, same height on the ramp); native = interpreter.

## 0.3.1 (November 28): ultrawide check

Rendered at 5120x1440 and 3840x1080 (32:9), 3440x1440 and 2560x1080 (21:9) and
1920x1080 across 15 areas, menus and transitions: no 4:3 fallback anywhere, no
stretched characters, black only past a room's real edges; 32:9 (1194 game
pixels wide at 1.5x) is the designed maximum, wider screens get side bars.
Frame cost at 5120x1440 on an RTX 5070: rooms 6.6-7.3 ms typical, world map
11.4 ms, ocean flight 12.9 ms; native = interpreter there. Fixed: the status
display at the screen edges fell back to centred at 32:9 (HudWideMax 640 ->
800; test `edge_hud_every_supported_width`). Display showcase with real
frames: https://carl-prewitt.com/Illusion-of-Gaia-Showcase/ (source and
captures in `.local/batch-001/showcase-web`).

## 0.3.0 (November 27): first full release

Suites on the release build: world renderer 23,253,810, visual objects
107,133, widescreen 82,292, scene view 325,491, raster parallax, map runtime,
Minimal HUD, hold advance, mods runtime 2,006, rumble 58, cheat rates,
continuations, input bindings, package, gaialabs_asm; launcher 1,205 + updater
135 + soundtrack 47 + activation 9 + mod settings 37 + languages 38. Native
equals interpreter (WRAM) in Freejia and Mt. Kress on the release build.

- **Rumble** (`iog.enhancements/rumble`, Off/Low/Normal/Strong, default
  Normal): a hit scaled by damage, a long pulse on death, a light pulse on
  the quake sound (#15) used by the game's screen shakes; never on loads,
  rewinds, resets, NG+ or run-ahead rollbacks; goes to the pad in player 1's
  seat. Native = interpreter rumble logs (Mummy Queen: 57 hits, 27 shakes).
  `IOG_RUMBLE_LOG` is log-only; test runs hide physical pads. Physical feel:
  checklist in `companion/VALIDATION.md` for testers.
- **Languages:** a Language button and tab in the launcher (choose your
  Illusion of Time ROM; same title check as the game; wrong files refused),
  the in-game row explains how to add one, and README sections in English
  and Spanish. Play in Spanish/French/German with a real European ROM is
  untested here (no such ROM on this machine): checklist in VALIDATION.md.
- **Wide view:** the Kress spirit ride's mosaic dissolve (145 fallback frames
  -> 0) and the comet flight ($E7, starfield continued, asteroids in the
  margins) are wide. Dark Gaia's arena ($E8) stays 4:3 by decision: its
  backdrop is one 256-px painting whose horizon arc would notch at every
  seam, and the phase-2 body touches both edges.
- **Frame drops:** the area-map save stalled a frame (8-48 ms) every 5 s; it
  now writes on a background thread (frame hashes identical). The rest of
  the boss slowdown (Vampires 118 lag frames per 6,000) is the game's own
  CPU lag, identical in 4:3 and wide; a "reduce slowdown" (CPU overclock)
  option would change game timing and is the owner's call.
- **Room-exit zoom jumps** (old issue #6, closed): the owner played many room
  exits at 1.5x view extent on 0.3.0 and saw no zoom jump.

## Beta 23 (November 27): open gaps closed

Evidence for each item is under `.local/batch-001/agents/` (launcher, achcheat,
gapmods, picture, campaign). Where an older entry below says "not tested" for
one of these, this section supersedes it. Suites on the release build: world
renderer 23,253,764, visual objects 107,133, widescreen 82,292, scene view
325,491, raster parallax, Minimal HUD, hold advance, mods runtime (11 cases,
2,006), cheat rates, continuations, input bindings, package, gaialabs_asm;
launcher 1,205 + updater 135 + soundtrack 47 + activation 9 + mod settings 32.
Native equals interpreter (WRAM) on the release build in Freejia and Mt. Kress.

- **Launcher:** a real GitHub update (beta 21 launcher to the published beta 22,
  redirect and digest checked, all data carried, old folder removed); a UI
  Automation click-through of every page (42/42, two defects fixed); Controls
  with a mock controller (97/97; three fixes incl. 150-200% DPI); Wide view off
  and `Widescreen = 0`; the launcher now falls back to its own game when the
  saved engine path is gone. Physical controller: checklist in
  `companion/VALIDATION.md` (needs a person with the pad).
- **Achievements and cheats:** teapot by natural roll (13th re-entry), Solid
  Arm by a real fight, native = interpreter for all nine secrets; browser by
  keyboard and pad, chime, room reward on a real boss clear, the ending
  achievement through Dark Gaia to END, title-screen and "unavailable" cases;
  All Red Jewels through the menu (never past 50); NG+/Apocalypse blocks (the
  Randomizer with a stand-in seed: the block is by mode); Gem and Crystal Ball
  stacking; quick item selection (two fixes: no swaps in menus or dialogue,
  Select as modifier no longer opens the inventory); cheats changed in play.
  Boss clears now multiply room rewards (loads/rewinds never do).
- **Gameplay mods:** Kress (Psycho Slider, dying, title load, every form
  through $A8, Select while blocked; Earthquaker impossible there: no ledge
  tiles), Freejia (stacked-jewel inventory, $59 clear line, NG+), Minimal HUD
  (snake game, kidnapper, bosses, run-ahead), hold to advance through the real
  rewind panel with run-ahead, auto-run on slopes/ladders/bosses (no ice in
  the game), auto-use at all 27 other spots, the save flush before a load,
  Reset and the end-of-game return. Fixed: auto-use under button Type 2; NG+
  carried stacked jewels/herbs.
- **Picture:** state loads made mid room change crashed and stayed 4:3 (fixed:
  the bridge resume address follows the load); one 4:3 frame after a load
  (camera step, mosaic sprite upload) fixed; Babel F2 sprites past 128 slots;
  last-row sprite parts; classroom bottom rows; Great Wall bands in all eight
  rooms (0 of 115 frames differ, was up to 9,200 px); Itory sky; the world
  map's east edge on the GPU; the Original 4:3 castle floor slide (HDMA table
  taken at frame start, as the console does; Classic too). Checked against the
  original: Babel F2/F3/F5/F6, Viper kill, comet flight, Vampires' bomb wire,
  prison route, edge HUD in fights/scrolls/shakes/fades, GPU, OpenGL ES, Dual,
  Flip. The 4:3 runs right after a checkpoint load are forced-blank frames.
- **Campaign:** one continuous input-only chain from a cold boot through the
  prologue, South Cape, Edward's Castle and the prison dungeon (780 chunks,
  every one native = interpreter); the ten "no-warp rooms" are not rooms (no
  scene record). Native set `ext8` adopted: interpreted instructions on the
  chain 90,460 -> 665. Next: Freedan's first transformation in the bot
  (`agents/campaign/HANDOFF.md`), then onward; `ext9g` (verified to chunk 573)
  and an `ext10g` from chunks 574-780 are ready for the next build.

Still open after beta 23: a few pixels at the status/title-card edges in Itory
$1C; the ship's dark night sky is never selected by the game's scripts (dusk
checked); the left 24 columns in $15/$1A/$1B/$16 are filled from the map by
decision; physical-controller presses. The automated campaign bot is
stopped by the owner's decision (November 27): testers' play covers it, and
native coverage now comes from their diagnostics logs (collect_diagnostics.py
residuals, then extend.py/grant.py).
Owner report (after beta 23): the Mt. Kress shortcut's spirit ride (the
warp after "Yes", $A9 to $A0) shows 4:3 until the ride ends, then wide.
Find the audit reason over the ride and admit that exact layout (as the
Angkor $B0 mosaic row did). Also queued: widen Dark Gaia's arena ($E8) by
extending its backdrop sideways, if the seams look right in both phases.
Owner report (Scene Picker recording, beta 23): some boss scenes had frame
drops at points: the Vampires fight, and generally wherever many enemies
are on screen at once or a boss plays a large animation. Measure frame
times per boss scene (Showcase sessions 12-17, plus the GPU path and Wide
view), find the slow frames and their cause (renderer, interpreter
fallback, effects), and fix them; Console CPU cost (span planning, render
workers) below is related.
Requested (owner, from a player): controller rumble when Will is hit
(HP drop in play, scaled by damage; ignore loads/rewinds/resets), optionally
on death and screen shakes; on/off + intensity in the in-game settings and
the launcher.
Owner report: the launcher has no Languages section, although the
iog.languages manifest says "choose your Illusion of Time ROM below"; the
in-game Language row cannot change without one. Add a Language choice to
the launcher (pick the Spain/France/Germany ROM, verify it, store it as the
package expects) and have the in-game row say how to add a language.
When done, add a short, easy README section "Playing in Spanish, French or
German" (what you need, where to choose it, Ctrl+L), plus README.es.md.

## Beta 22 (November 27): launcher Update and Controls, secret achievements

Build identities are in the release's `.sha256`; suites on the release build:
world renderer 22,857,535, visual objects 107,116, widescreen 82,292, scene
view 325,491, Minimal HUD 13 cases, hold advance, continuations, input
bindings, package, gaialabs_asm 2,347 routines, achievements (observer
1,019, progress, audit 96), launcher 1,193 + updater 131 + soundtrack 47 +
activation 9 + mod settings 32.

- **Update button:** proven end to end on synthetic packages from a local
  feed (carry-over of every player-data kind, BOM-free state.toml, msu1
  moved, shortcut retargeted, old folder removed, rollback at five failure
  points) and clicked through once; a read-only GitHub query found beta 21
  with the matching digest. Not exercised: a real GitHub download, a real
  700 MB soundtrack, pinned taskbar and all-users shortcuts. Players on
  beta 21 or earlier download beta 22 by hand once.
- **Controls window:** writes keybinds.ini (one key per SNES button, SDL
  names) and config.ini [KeyMap]/[GamepadMap] (controller remap, chords,
  shortcuts) and [Controller] sources. Runner fix: a controller shortcut
  named in [GamepadMap] now replaces its LT default. Proven by the runner's
  own parsers (45/45) and the game's `SNESRECOMP_PAD_PROBE` on the virtual
  pad: every key, button, trigger, stick and remapped shortcut arrived.
  Not done: choosing which physical pad is player 1 or 2 (the game seats
  pads by SDL index; one-player game), physical capture with real
  hardware, real Windows DPI, a full click-through.
- **Secret achievements** (catalog 2, 15 entries): teapot $D7, hedge
  stranger $E1, buried laborer $D9, Ann's apples $E5, hidden house $A6,
  Life Medicine $F0, stone girl $E6, snake game $E7, Solid Arm (leaving
  $EA for $E3 after seeing him standing). Each flag has one writer off the
  story path; each unlocked from real input in a disposable profile
  (test-input build). Solid Arm was beaten with the `IOG_TEST_HUNT` helper
  and the teapot's 1-in-16 roll was forced; not compared native vs
  interpreter. `latesweep/flag-presets.json` lists $D9 as story from
  before_sky_garden (marked INFERRED; the owner's playthrough contradicts
  it). Two older titles were shortened to fit the toast; a test now caps
  titles at 16 characters.

## GaiaLabs options (betas 18 to 20, November 26 and 27)

The optional modules of GaiaLabs' Retranslated patcher (gaiahack.ing,
IOGRetranslation `1bedfbad`, manifest "1.45"), package `iog.gaialabs`.
GaiaLabs ships them as assembly patches and art for its own ROM rebuild;
code patches cannot run on the native build, so each was redone.

**Done and played through the real game path** (option on and off, native
and interpreter; scripts in `.local/batch-001/gaiamods`):

- JP Edward Castle, Itory (six rooms) and Great Wall (four) backgrounds, the
  church cross (four South Cape rooms), purple mines (two rooms), red
  fountain (scene $5D with flag $70 clear) and the prologue palettes (the
  title's attract demo through $8C-$8F): each room entered through a real
  doorway (reports `r4`, `r5`). Native = interpreter WRAM in every room; no
  new renderer fallback; the wide view, its margins and the 4:3 picture all
  show the JP art, and they match GaiaLabs' preview images.
- JP Viper (beta 19, off by default): a live Viper fight in scene $55 staged
  with the exact `before_viper` story flags (`viper_validate.py`, `vv2.json`):
  Viper's actor and arena spawned and attacked from the first snapshot;
  native = interpreter at all 26 snapshots on and off; the wide-view sheets
  show GaiaLabs' bird Viper on and the stock one off. The JP sprite layout is
  52 bytes shorter; it is padded with the stock tail (scene size words and
  WRAM layout unchanged) and moved to bank $06's padding.
- Crystal Ring palette (beta 19): the ring in the inventory, captured on the
  presented frame (`ringtest.py`): rose-silver band and pale-blue stone on,
  stock gold off. GaiaLabs has no preview image of it; the colours are the
  menu's own crystal palette, as the module specifies.
- Herbs heal fully (5 -> 40 HP; stock 13), native = interpreter.
- Pyramid portal exit, played (`portaltest3.py`): Will stands on the portal
  in room $D7, presses A, picks "Jump in"; on he lands in the lower hall
  ($01F8,$0380), off at the top ($01F8,$0130); pictures of both halls;
  native = interpreter throughout.
- Pyramid moving floors 2x (beta 19, `elevtest2.py`, `elevsheet.py`): the
  floor at $D7 starts with Will on it; on it takes 2 steps a frame and stops
  at the same place (`$1086` = $0100) after about 128 frames, off after 256;
  native = interpreter; the wide view shows the floor rising cleanly.
- Shira's dream without the spotlight (beta 19, off by default,
  `shira2.py`): Will drops into the dream at the left of the cabin, walks to
  his mother and talks; on, flag $0E is never set and the room stays lit
  (presented frames), off the spotlight closes in; the comet question works
  either way; native = interpreter. The talk handler is a copy in bank $05's
  padding, reached through SetInteractHandler's inline operand and run by the
  interpreter: the first GaiaLabs option done this way.
- Save states made with the other setting: the art they hold is swapped in
  VRAM/WRAM/CGRAM within half a second (all four directions, Great Wall).

- Script options (beta 20, evidence in `.local/batch-001/agents/play-sc`,
  `play-sh`, `play-bj`): GaiaLabs' module code assembled for the original
  game by `scripts/gaialabs_asm.py` (which reassembles 2,347 stock routines
  byte for byte, `test_gaialabs_asm.py`), placed in free space in the bank
  of the stock script that reaches it, and that script's data pointer moved
  there; it runs in the interpreter. Each was played on native and
  interpreter with identical WRAM:
  - Freejia shortcut: Sam's second talk asks, "Go" lands in the Freejia
    hotel ($39 at $0048,$01C0), "Stay" keeps him. No world-map trip: the
    mine room ($47) has no world-map name, so GaiaLabs' trip hung there.
  - Angkor shortcut: after the Gorgon Flower (also on the full-inventory
    path) the voice asks, "Yes" lands at the temple entrance ($B0). The
    vision routine, which reaches the replaced one by falling through, is
    copied byte for byte from the ROM. Beta 21: both mosaics stay wide.
    The stock arrival into $B0 (world map, B) was compared: same display
    registers, but a plain fade with no mosaic, so the shortcut's arrival
    mosaic (75 frames) is its own and gets one exact layout row; the
    departure (70 frames, the same as the stock vision warp) failed because
    the vision check wanted a 768-wide second map where the room has 256.
    Wide output equals the 4:3 picture outside the status/title area in
    every compared frame; the stock world-map arrival is byte-identical.
  - South Cape: five of the 17 people (town, Erik's, Seth's, the chef's,
    the church) say "Welcome back Will!" once flag $8D is set, in their own
    colours; stock lines otherwise. The other 12 were not talked to.
  - Thankful Flower: thanks you once flag $113 is set (the flag $02 path
    could not be staged).
  - Blue Journal: all branches (letter, return, already held, full
    inventory, neither) and reading the journal.
  - Freejia laborer return (beta 21, bank $07; his room's actor records
    point there): with flag $5A clear and $8D set, talking to him in $3A
    plays the return line, adds one Red Jewel (35 to 36) and sets $107;
    talking again gives the farewell; on the next visit he is gone. With
    $5A set (given away) he is absent and nothing is paid. The harborer
    talks from the left and from above. In Freejia ($32) the locked door
    becomes the stock town door (Will walks through to $3A's arrival at
    $0030,$008E; locked with the option off) and both slavers are gone.
    Native WRAM equals interpreter in every case. Not played: the
    full-inventory line, and $8D set without $B6 (slavers still there).
    Beta 21 crashed Freejia with the option on whenever $5A, $B6 and $107
    were all clear (the first visit included): the door and slavers jumped
    from bank $07 into stock code that yields, and the actor resumed in bank
    $07 (BRK, no actors). Fixed the same day (`b25769c`, download replaced):
    each jump sets the resume bank first. Then played with $B6 clear, native
    and interpreter: full inventory shows the pockets-full line and pays
    nothing; Discard frees a slot, the retry pays exactly one, a further
    talk and re-entry pay nothing; the harborer, door and both slavers are
    stock before and changed after; telling the slaver pays his jewel and
    removes the laborer. From a consistent history the total is exactly 50.
    Known edge: taking the laborer's jewel and then switching the option off
    lets the stock slaver pay as well (51); the option cannot prevent that.
  Found and fixed by playing them: names and GaiaLabs' speaker themes are
  commands of the Retranslation's own text engine (the stock one froze or
  drew garbage), questions need the stock $CA terminator, the box must open
  before the speaker colour, and Sam's map trip hung.
- Hold to advance (beta 20): a tap now turns exactly one page (a 4-8 frame
  tap could turn two and flash the second past), and a held button gives
  each page a full period. Tested on the journal's full-inventory branch
  and the earlier cases, run-ahead included.
- Held button across a load (beta 21): a button held through a state load,
  rewind or reset is masked until released, everywhere (gameplay, message,
  question), separately from the paging latch; run-ahead rollbacks restore
  the mask exactly. Before: loading into the Pyramid portal message with A
  held went straight to its question, and B held closed "You're not
  equipped." at once; after: both stay up and a tap after release turns
  one page. Played native and interpreter through the debug server's held
  pad; 16 cases in `scripts/test_hold_advance.py` (8 failed before). Not
  driven: the rewind panel by hand, run-ahead in the real game.

  - Mt. Kress shortcut (beta 21): $A9 is a combat room, which keeps effect
    and ability art where the props sheet would be, so the spirit draws
    from OBJ name table 1 (only the absent Kress enemies' art there) and
    copies its own tiles from the stock ROM with the game's AdhocVramDma
    when the room's sprite art has just loaded (also after the inventory),
    clearing that VRAM's cache slot so the next room reloads its enemies.
    It stands as the stock Angkor guide does (two solid tiles, nudged),
    leaning left so Will stops beside it on the vine instead of half inside
    it. Played: Yes lands in $A0 at ($02D0,$01C0), No keeps him, flag $223
    clear leaves the spirit waiting; Will's ability tiles (name table 0)
    byte-identical with and without the pack while attacking; native WRAM
    equals interpreter. Earlier "talking did not start" was the test
    standing too far away.
    Beta 22 resource check (option on, off and interpreter; native WRAM,
    VRAM, OAM, CGRAM and framebuffer equal to the interpreter at every
    dump): Psycho Dash, Spin Dash, Dark Friar and Aura Barrier fired
    beside it (A held 160-170 frames), inventory and pause, a save state
    loaded in the room, the round trip through $A8 (fire sprites and
    Yorricks: VRAM, CGRAM and picture identical to option off) and the Yes
    warp to $A0 (stock enemy art). Name table 0 and the rest of table 1
    equal option off throughout; the spirit's tiles and cache slot are
    right after every reload. Closing the inventory used to take one frame
    longer (the close composes sprites twice with NMI off, and the spirit's
    five sub-sprites pushed that past vblank, losing one NMI); fixed in
    beta 22: a thinker hides the spirit on the frame Select opens the
    inventory and the spirit shows itself again on its next tick, so $0036
    and CGRAM equal option off after the close. Untested: Select while the
    inventory is blocked by something the thinker does not check (the
    spirit would vanish for a frame). Not run: Psycho Slider, Earthquaker, dying in $A9,
    loading a file from the title, Freedan through $A8.

**Not done:** title screens (new actor code and HDMA thinkers), borderless epilogue/adrift text
(font changes by direct DMA), plain borders (changes the native dialogue
renderer), Sky Delivery Man (part of GaiaLabs' base, not a module),
Portuguese.
**Minimal HUD** (beta 21, off by default): presentation only. Around each
frame's raster the status display's BG3 rows are drawn blank while the
combat lock ($09AE bit 3) is set and all 41 fixed HUD tiles are in place;
the game (UpdateHUD, herb healing, BG3, save states) is untouched. Played:
Euro hidden and Mt. Kress shown in Wide, Classic and Original; herbs heal
the same with it on and off (all WRAM identical, native = interpreter);
Great Wall to the Sand Fanger lair and back; Dao's snake game lifting the
lock shows the HUD the next frame; save/load. Below the HUD rows every
frame is pixel-identical on vs off. Not played: the lock set mid-scene by
game code (only by poke), the Freejia kidnapper, boss rooms, run-ahead.
Beta 22: a word the game writes to the hidden rows during the draw (zero
included) is kept, through the runner's VRAM write log; before, a guest
clear would have had the old HUD put back. No game path does this (every
BG3 upload is NMI work inside the frame step, there is no raster IRQ and
no HDMA to the VRAM port), so it was never visible; 13 cases in
`scripts/test_iog_minimal_hud.py` (5 failed before).
Debug menu, dungeon map, minimap, widescreen
and walkable world map are not taken over: this port has its own.

**Not played** by a person. No in-game settings rows: the options are on the
launcher's Mods page (GaiaLabs section); a data option shows the next time
its room loads.

## Late-game sweep, Great Wall to Dark Gaia (beta 17, November 26)

The owner asked for the rest of the game to be played through quickly with
native code and visuals checked. Tool: `.local/batch-001/latesweep`
(`sweep.py`, `bosses.py`, `chapters.py`). Every room from scene `$82` to `$EA`
is entered through the game's own warp fields (`scene_warps` + scripted map
changes, up to two entrances each) on the owner's save with that chapter's
story flags and items (gaia-iog-baserom `flag-presets.json`), maxed stats,
then explored for about 20 s; the same inputs run on native and the
interpreter and WRAM is compared at the end.

- **143 room entries: no native/interpreter difference anywhere.**
- **Native Village (`$AC`) fell back to 4:3 while running** (409 of ~1,140
  frames): `VillageHeat` allowed the raster 2 px ahead of the composed camera,
  a walking step; running is 3. Now 6. Rerun: no fallback frames.
- **Native coverage (ext6):** the sweep's and the owner's interpreter logs
  (474,785 instructions at 3,812 sites) gave `sdk-update/ext6` 3,539 new
  contexts (`extend.py` now drops mirrored-bank duplicates). The build uses
  `ext6/effects/native_continuations.c`. Second sweep: still no difference
  anywhere; interpreted instructions in the late game 183,824 -> 4,396,
  sites 4,323 -> 253. Left: the sprite-cull sites the widescreen patch edits
  at run time (`$83:C8E4`.. `C9C6`, kept interpreted on purpose) and NMI code.
- **Bosses** (Sand Fanger, Mummy Queen, Solid Arm, Babel rematches `$F2`-`$F6`,
  comet flight, Dark Gaia): ~100 s each, no native/interpreter difference,
  no wide-view fallback. **No boss was defeated**: a fixed script does not
  meet their vulnerability rules (a test-only `IOG_TEST_HUNT` helper in
  `iog_mods.c` keeps enemies at 1 HP and places Will under the nearest one;
  ordinary enemies die with it, these bosses do not). Their defeats were
  covered by earlier controller replays, before ext6. Sand Fanger's run left
  the lair through its entrance corridor and never started the fight.
  (Superseded for seven fights by "Boss fights to victory" below, which won
  them with the game's own fight logic; Babel F2, F3, F5, F6 and the comet
  flight are still not run to victory, and no connected campaign was played.)
- **Not covered:** rooms with no warp entrance (`$84 $9E $9F $AA $AB $AF $C1
  $C2 $CA $CB`), the prologue/ending cutscenes, and full story order (the
  flags are staged, not earned).
- **Chapter saves** for the owner (staged, with every ability): Sand Fanger,
  Mt. Kress, Angkor Wat, Pyramid, Babel Tower, Dark Gaia.

## Jeweler takes stacked jewels at once (beta 16, November 26)

The owner found that with item stacking the Jeweler took one Red Jewel per
talk (he counts the jewel items in the 16 slots; stacking leaves one).
`src/iog_inventory.c` `GemFrame`: while a choice menu is up with Gem's actor
(`$08:CEA3`-`$D092`) beside the player, the stacked jewels fill the free
slots; once he has taken them (no jewel left, `$0AB0` changed) the rest is
added to `$0AB0`; a closed menu without giving restacks them. Checked on the
owner's F1 state (scene `$6B`, 32 jewels, 18 given): one talk gave all 32
(count 50) and paid the 20 and 30 tiers; "Just wanted to see you" restacked
all 31. Not checked in the interpreter (host-side RAM only, no game code).

## From Gaia and Time (betas 13 to 15, November 26)

andrewclunn (Drewish), author of the *Gaia and Time* hack, gave permission
to use his features; the owner asked for the ones worth having. Rebuilt in C
from his patches as documentation (`gaia-iog-baserom`, branch
`drew/gaia-and-time`, `RunButtonCore` and `TextSpeedOption`), credited in
the README:

- **Auto-run** (`iog.enhancements/run`, option `style`, default `auto`; `hold`
  is the old behaviour). Checked on a Mu mark: walking reaches run speed after
  about two seconds, holding Y after about fifteen frames; native and the
  interpreter give the same positions. Not played; not tried on slopes, ice,
  ladders or in boss rooms.
- **Text speed** (`iog.enhancements/text_speed`, on by default at Normal):
  Normal, Cinematic, Instant; the run button hurries any line. Checked on the
  Rama Statue message: Normal and Instant show the line at once, Cinematic
  types it over about thirty frames, Cinematic with Y held at once; native and
  the interpreter give identical frames. It writes `$7E` only while a message
  is up; a state loaded mid-message can take the written value for the
  script's own pace until the next line.
- **Use key items on the spot** (beta 14, `iog.enhancements/auto_use`, on by
  default). Pressing A where a carried key item works hands the game a B
  press with the item equipped while A is held; the previous equipment is
  restored after the message. 28 spots for 17 items, taken from the handlers
  in the item-use table at `$03:843F` (room `$0644`, tile `$09A6`/`$09A8`;
  `COP 45` areas taken as end-exclusive, the explicit compares as written).
  Checked only at Rama's Statue on the owner's F1 state: A on the right
  pedestal raises it and opens the cemetery, identically in native and the
  interpreter; A away from it does nothing. **Not checked at the other 27
  spots**, nor with a button type other than the default (the item button
  is then not B). Melodies and hieroglyphs are left out on purpose.
- **Red Jewel sparkles** (beta 15, `iog.enhancements/jewel_sparkles`, on by
  default, `src/iog_sparkle.c`). Drawn by the host over the finished picture
  (wide view at presentation, 4:3 into the render buffer), not as actors.
  Hidden jewels: actor `$00:C672`, index actor+`$0E`, flag `$0280+index`.
  Givers: Lance `$79` (`$A5` set, `$E2` clear), Ann `$95` (`$D6`, `$E5`
  clear), stone girl `$AE` (`$E6`), snake game `$C6` (`$E7`), on the actor
  nearest the spawn tile. Seen on staged warps from the owner's F1 state:
  South Cape's jewel by the bell tower (wide and 4:3), and the Gorgon hut's
  stone girl and its jewel. **Not seen:** Lance, Ann, the snake game, and the
  other thirteen jewels. Left out: his fisherman's pot and trapped slave
  sparkles (tied to his script changes) and the new jewel sources he adds.
- **Not taken, by choice:** his four items, item placements, ability and
  control changes, options menu and HUD rewrite (they change game code and
  rebalance the game), and his script (still in QA, written around his
  items). **Worth doing next:** using key items automatically at their spot,
  and the hidden Red Jewel sparkles (both GaiaLabs work he carries).

## Owner playtest of beta 11 (November 26)

Eight bug marks (`.local/batch-001/owner-playtest-5`). Fixed in beta 12,
checked on the marks, not yet played. Every beta 10 mark gives the same wide
frames on beta 11 and beta 12 apart from the item counter.

- **Item counter still hard to read**: the digits were taken from the game's
  BG3 font in VRAM, whose colour indices are not an outline, so they came out
  garbled. The counter now uses its own bold 4x7 digits, white on a dark badge
  with a light rim.
- **The plane enters and leaves at the old 4:3 edges** (the flight from the
  Sky Garden, scene 58): the plane stands left of the scene's 256-pixel window
  as it flies in and right of it as it leaves, and the renderer's rule for
  actors on another floor of a map cut their pixels to the original field.
  The flight's sky has one floor, so that rule no longer applies there.
- **Black rectangles on Seaside Palace stairs**: when a floor was entered
  through a door while the camera was still panning (no remembered floor to
  slide from), only the old field and the window showed, with black beside
  the field. The rows the original camera shows now continue across the
  room's width. The floor-to-floor slide also accepts floors of different
  widths.
- **Dotted column and flashing strip in Mu**: under a per-line horizontal wave
  (Mu's water, village heat, room-transition waves) the field's edge tile
  columns, where the game streams the next strip, came from live VRAM and
  showed stale cells in the middle of the wide picture. Those columns now come
  from the map. The original 4:3 picture shows the same dots at its own edge.
- **A Mu stone face that blinks and seems unkillable**: native and the
  interpreter give the same result, and one face died after several hits. It is
  the game's normal hit flash. No change.
- **The owner's F1 save in Mu**: the room with two pedestals (scene 66) takes
  two Rama's Statues (item `13`, flags `80` and `81`); the save had `80` set
  and no statue. At the owner's request a Rama's Statue was put in the empty
  slot of his F1 state; the original is in
  `saves-backup-before-rama-statue`. Tested on beta 11: using it on the right
  pedestal raises the statue and opens the cemetery. The chest or event that
  gives the second statue was not looked up and is not flagged.

## Owner playtest of beta 10 (November 26)

Ten bug marks, each reloaded with the owner's own settings and fixed or
explained. Fixed in beta 11, checked on the marks, not yet played:

- **Status display at the edges fell back to the centre** during dialogue at
  the top of the screen (the text box starts on row 39, the check stopped at
  row 40) and in rooms as narrow as the original picture (Neil's cottage, small
  houses). It now stays at the screen edges in both.
- **Brief 4:3 flashes** (learning Dark Friar, talking to a prisoner): 26 and 38
  frames where the game uploaded objects outside its composer. A room whose
  display is set up as on its last plain wide frame now keeps the wide picture
  with the game's own actors in the middle. **Not reproduced**: both happened
  before the marks were taken; check that they are gone in play.
- **Grey strip on house stairs**: the next floor's window was shown below the
  room from the first frame of the stair, so its filler rows sat at the edge.
  It now appears only as far as the camera has reached it.
- **Yes/No with nothing asked** (the slave trader in Freejia and five other
  prompts): the converter turned GaiaLabs' `[WAI]` into a new page when the
  question was taller than the rows above the choices. Those now show the
  question, wait, and scroll the choices in under it. Three questions with one
  row above their choices were shortened to one row
  (`079922`, `09D462`, `04E6E6`). The scrolled rows lose the speaker's colour.
- **Item stacking counter and equipped frame on the Cond. page**: the page
  check took Will's portrait for an item icon. It now needs every held item's
  icon. The counter has a dark badge so it reads on the light platform.
- **Diamond Mine lift cables away from their baskets**: the 3/2-speed cable
  layer was drawn with the backdrop projection, 85 pixels off. Planes as fast
  as the camera or faster now stay aligned with the original picture. The
  cables themselves cross the whole room in the original too (also behind the
  status display, as in the interpreter's 4:3 picture).

Open:

- **Stuck after falling in the Sky Garden** (scene 53 to 54, landing at
  496,640). The player's walk animation runs but the position never changes in
  any direction: the landing spot is solid on every side. The interpreter is
  stuck the same from the mark, so it happened during the fall. Not
  reproduced: the owner's F1 state is in the hub (4C) and the route and the
  place he stepped off are unknown. The owner then gave a state from just
  before the jump (slot 7, scene 53 at 532,594) and the same jump worked for
  them in play. Eight replays from it (straight down, down-left, down-right,
  at two distances, and sideways first) all landed in 54 at 496,540 to 576
  or stayed in 53, and Will could then walk in every direction. Native
  matched the interpreter on every replay. Still open: the landing spot
  that fails was not found.

## Owner playtest of beta 2 (November 26)

The owner played from the start to Freejia on the interpreter build. His save
states are in `.local/batch-001/owner-playtest-1/saves` (`save0.sav` is his
"slot 1", and so on; `save.srm` is the battery save). Fixed in beta 4 and seen
fixed in pictures by the agents (evidence in
`visual-fullgame-041/playtest1-render` and `playtest1-ui`): the castle sky
and red streak, the basement floor, the gold ship, the clubhouse bottom strip,
castle stair pans, the battery save lost after a state load and Reset, Reset
itself, confirmations for load and save state, SNES button prompts in the
settings footer and save browser, the achievement toast behind the status
display, the classroom area map, and the launcher's "settings changed"
refusal. None of it has been replayed by the owner yet. What is left:

- **Psycho Dash drop to 4:3:** not reproduced; the pickup would not start in
  five staged attempts. A related change keeps the Dark Space star ring on
  frames with no HDMA; whether that was his drop is unknown.
- **Stairs in South Cape houses:** the pan fix was seen in the castle only;
  the house stair could not be triggered by placing the player.
- **Inca room (slot 4):** one pixel row of green remains at the bottom left;
  it is in the original field too.
- **Basement floor (scene `0A`):** fixed November 26 from the owner's bug
  mark (`.local/batch-001/owner-playtest-2`). The floor is on the band-scrolled
  plane. The game writes the wall layer's scroll in vertical blank and reads
  the bands from memory at the top of the frame; this runner has finished the
  frame's logic by then, so the bands ran one camera step ahead and the floor
  slid 2 pixels under the walls while walking. The wide renderer now registers
  each band to the camera the walls are shown at
  (`IogRasterParallaxBandShift`). A standing and a moving frame now differ
  only in the player and the minimap. Not done: the **Original 4:3 picture**
  comes straight from the PPU and still has the slide; scenes `2B`/`2C` use the
  same code and were not looked at; the castle sky scene was compared before
  and after and only its sky bands move, by under a pixel of camera.
- **The bottom-row rule changes the framing of nearly every room.** The
  survey compares presentation reasons, not pictures, so earlier approvals of
  bottom edges need a second look. The scene-specific bottom cuts in
  `RoomPictureBounds` are now special cases of it and could go.
- **Gold ship at night:** only reached by a late warp that was too dark to
  judge.
- **Auto prompts cannot detect his 8BitDo:** in X-input mode it identifies as
  an Xbox 360 controller. He has to choose SNES by hand.
- **Not looked at after the prompt change:** achievement footer, walkable
  world prompt, rewind strip. With Xbox style the settings footer now reads
  (B) SELECT / (A) BACK, which is true to the default mapping.
- **The pending-save flush before a state load** is not exercised by any
  test; an in-game save could not be driven in the harness.
- **Reset now boots through the reset vector**, which also changes the
  end-of-game return to title (`iog_ngplus.c`). Not tested.
- **No setting turns the confirmations off.**
- **Toast text is cut short** ("A LITTLE STRO...").
- Seen in his files, not investigated: `radar = "off"` in his mod state;
  `SourceP1 = 1` (keyboard) in his config although the pad plays; d-pad Up on
  the settings menu's top row does not wrap.

## Companion redesign (done November 26, not played)

The paused Companion menu is gone. Start opens the area map wherever the area
has one (in towns too, where the game itself only pauses) and the map's Back
returns to the game. Achievements open from an **Achievements** row in the
in-game settings and Back returns there; **I** / **LT+L3** open them directly.
Save and load state keep their own keys (Shift+F1-F10 / F1-F10, LT+R / LT+L
for slot 1, F11 / LT+Start for the browser). Seen in pictures in Freejia
(`visual-fullgame-041/playtest1-ui/ui-rd3`, `ui-rd4`). Not checked:

- **Not played by the owner.**
- **Start no longer shows the game's PAUSE in towns** that have a map. Where
  there is no map, and on the world map, Start is unchanged. Whether Start
  can now open the map at a moment the game would have refused it (mid
  cutscene) was not hunted for; the map freezes the game and changes nothing.
- **The "Achievements unavailable" notice** (browser failed to open) was not
  seen; the browser opened every time.
- **Achievements from the settings on the title screen** (not in play) were
  not run.
- **Pointer and touch** on the map and achievements after the change: not run.
- **The Dual / Flip Grip second screen** still has its five pages and was not
  rerun after the code around it was cut.
- **Spanish strings** for the removed pages are still in `iog_companion.c`'s
  table; harmless.

## Status display at the screen edges (done November 26, not played)

An option, off by default: `iog.graphics/edge_hud`, the **Status display** row
in the in-game settings (wide view only) and a toggle under Cheats and Mods in
the launcher. It moves the game's own pixels and redraws nothing: PLAYER, the
player's life and the left bracket go to the left edge of the room picture,
ENEMY, its life and the right bracket to the right edge, the DP ornament stays
in the centre, dialogue stays centred. The cuts are at the gaps in the art
(`HudPart` in `src/iog_world_renderer.c`). In a room with black sides the
groups sit at the room picture's edges. Seen in pictures in the Inca room,
Edward's Castle, the lookout and the gold ship
(`visual-fullgame-041/playtest1-ui/hud-check2.png`). Not checked:

- **Not played by the owner.**
- **Enemy life was never on screen** in a checked picture. Its columns
  (x 160 to 239) are taken from the status tilemap's layout, not seen.
- **Scenes at the original width** (fixed plates, Mode 7, fallbacks) keep the
  one-block display, because it is baked into their picture.
- **Whether the groups move** while the camera scrolls past a map edge, during
  screen shake or during fades: not looked at.
- **The software path** (`CompositeHud`, presenters without the frame layer)
  uses the same layout and was not run.
- **The achievement toast** clears the layer under it by rectangle; not rerun
  with the wide layer.
- Two smaller ideas were not built: hide the ENEMY label while there is no
  enemy, and a faint shadow behind the display over bright scenes.

## Diagnostics in the owner's install (November 26)

Three passive logs, on only where a file `diagnostics/on.txt` sits beside the
executable. The owner's beta 8 folder has it and runs a build of the same
source with these (`cb-diag`; the released executable is kept beside it as
`babel-recomp.beta8-release.exe`). The public download has the code but not
the file. All output goes to `diagnostics/`:

- `interpreter-<time>.txt`: what the interpreter itself ran, summed per
  session (`PC e m x rti sched count`), rewritten every half minute and at
  exit. Input for `sdk-update/extend.py` and `grant.py` once converted to
  their `PC:emx:rs` keys.
- `renderer-<time>.txt`: one line whenever the scene or the way the picture
  is presented changes (`frame scene reason width height player_x player_y
  camera_x camera_y`). Any reason not starting with `ready` is a fallback.
- **The B key marks a bug**: `mark-<id>.sav` (a save state of that moment), a
  screenshot, a `MARK <id>` line in the renderer log and "MARKED" on screen
  for two seconds. Play is not paused.

Checked in one hidden run (mark, state, log lines, confirmation). Not
checked: a long session, the screenshot file itself, and the exit write
after a crash (the half-minute rewrite is the fallback).

## Soundtrack (November 26)

- **MSU-1 is now off by default** (`iog.enhancements/msu1`
  `default_enabled = false`). Before beta 10 a fresh download showed
  "Active: MSU-1 soundtrack" on the launcher while the game, with no pack,
  played SNES music. Importing a pack turns it on.
- Checked from a clean unzipped folder: no pack means original audio in the
  launcher and the game; importing the owner's JUD6MENT zip verifies 28
  tracks, recognizes the catalog, turns it on, and the game plays from it.
  The launcher's own soundtrack tests pass (47 + 9 checks).
- **The launcher lists only packs inside the current game folder.** The
  owner's pack lived in the beta 2 folder after later betas were unzipped
  beside it, so his dropdown was empty although the game played the pack.
  Testers who update by unzipping a new folder hit the same thing;
  `START HERE.txt` now says which folders to copy. Not fixed in code: the
  launcher could find a pack in a sibling version folder, or store the pack
  path relative to the game folder.

## Decided, not built

- **Native coverage.** The interpreter rise after the SDK update is explained
  and fixed (November 26). The analyzer of SNESRecomp `627b2f27` rejects a
  return that follows a pull whose push is in an earlier fragment of the same
  routine, so four sprite helpers lost their return proof and all 33 routines
  calling them, the per-frame sprite composer `83C714` included, were cut at
  the call and left to the interpreter bridge. Four `exit_mx_variant` lines in
  `recomp/bank03.cfg` declare the widths the older analyzer had proven. The
  regenerated graph (`.local/batch-001/sdk-update/graph`; the one before is
  `graph-pre-declare`) has 1,262 AOT-eligible variants (1,229 after the
  update, 1,248 before it). Same source, old graph against new, over the
  198-scene survey: every renderer log identical, interpreted instructions
  1,779,645 down to 598,348; scene `3E` 6,207 down to 31.
  The 142 route replays are also identical between the two graphs, with the
  same total CPU cycles.
- **Native steps extended (November 26).** The interpreter's residual was
  profiled with `SNESRECOMP_INTERP_RESIDUAL=<file>` (new, in the runner's
  `interp_bridge.c`; one line per instruction the interpreter itself ran:
  `PC e m x frame`) over the 198 scenes and the 142 routes. It was almost all
  enemy, script and credits code never selected for native steps.
  `sdk-update/extend.py` appended 8,494 contexts the effect generator
  supports to the 35,098 already selected (`sdk-update/ext3/contexts.json`,
  effects in `sdk-update/ext3/effects`; the native build directory now uses
  them). Against the build before it, all 198 scenes and all 142 routes have
  identical renderer logs and the routes the same total CPU cycles.
  Interpreted instructions: survey 598,348 down to 17,063; routes 18,187,963
  down to 221,564 (845,414 cycles of 10.1 billion, 0.008 percent). On the
  morning's build the same two totals were 1,779,645 and 21,656,871.
  Still open:
  - **The new contexts skipped the older process's extra checks:** no
    independent RomAtlas decode and no per-case witness, only the generator's
    own policy and the identical replays.
  - **Interrupt permission (same day, in beta 8).** The profile now also says
    whether an instruction ran inside an interrupt handler. All of the
    roughly 192,000 declining instructions did: steps registered for normal
    game code only, mostly the routine that sets the scroll registers on
    Mode 7 scenes. `sdk-update/grant.py` gave 263 of them the NMI grant
    (`sdk-update/ext4`). Scenes and routes are again identical with the same
    CPU cycles; interpreted instructions are now 924 over the survey and
    30,313 over the routes (92,710 cycles of 10.1 billion).
  - **What is left on the routes:** 29,500 at the sprite-culling
    instructions the wide view patches while the game runs (excluded on
    purpose), 484 at an indirect jump the generator forbids inside an
    interrupt (`808482`), 117 at the protected interrupt acknowledgement
    (`828195`), and a few stack and reset operations.
  - **Code the replays never reached is still interpreted.** Coverage is
    what 198 scenes and 142 routes executed; a real playthrough reaches
    more. Profile a played session with `SNESRECOMP_INTERP_RESIDUAL` and run
    `extend.py` and `grant.py` on it.
  - **Not played by a person** on the extended build, and no speed
    measurement was taken.
  - **The four declarations are assertions.** They rest on the older
    analyzer's proof and on the identical survey and routes.
  - **Reported upstream** as RetroPortingToolKit/snesrecomp#323 with a
    game-free test. No reply yet; a PR was offered, not sent.

## The tester build (beta 18; still true of beta 21)

- **Not played by a person.** It was checked from a clean unzipped folder
  with no developer variables: a room, the walkable world map and a cold boot
  to the prologue. Nothing else.
- **The launcher was not clicked through.** It starts and its adapter tests
  pass (57 + 47 + 9 + 26 checks). No page was opened by hand, including the
  new Wide view toggle under Cheats and Mods.
- **Achievement unlocking, end to end** (November 27, evidence in
  `.local/batch-001/agents/achievements`): a real Red Jewel pickup in Lance's
  house unlocked "A Flash of Red" through the game's own observer, in a
  disposable profile; the toast shows once the pickup dialogue closes;
  `progress.json` is written; a restart keeps it, and a second pickup gives
  no second toast. This ran on a build configured with the new developer
  option `IOG_ACHIEVEMENT_TEST_INPUT` (packaging refuses it). The same run on
  the normal build records nothing: `--input-script`, `--load-state`,
  `--exit-at-frame`, `--paused`, `--framedump`, `--capture-*` and
  `SNESRECOMP_CAPTURE_OUT` now switch recording off (before, the first three
  did not, so automated input could earn achievements). Not tested: sound,
  the achievements browser, the room-reward and ending achievements.
- **Why achievements are not recording** (beta 21): the view says so
  ("Paused: save shows over 50 Red Jewels", "Paused: Red Jewel count
  unreadable", "Not recorded: cheats used this session", per mode, storage
  failures as before). A refused reading still records nothing; the next
  valid one becomes a new baseline, so nothing earlier is awarded. Seen in
  the game (test-input build, disposable install copies): over 50, bad
  BCD, corrupt/unwritable/locked profile, cheats, and a restart with a
  valid save unlocking only the new pickup. Unit tests only: recovery
  inside one session, a full event queue, New Game+/Randomizer/Apocalypse.
- **Test runners** (beta 21): `test_native_continuations.py` now covers
  builds with the native WRAM continuations (on by default, only "0"
  disables, a failed registration clears everything, interpreter-only
  builds never enable it; seven source mutations caught), and the host
  test runner reports PASS/SKIP/FAIL separately and fails on any skip or a
  missing case (18 of 18).
- **Native since beta 7.** The owner decided on November 26 to publish the
  compiled game code in the download (`package_release.py --native`, from
  `.local/batch-001/sdk-update/build`). The package was run from a clean
  folder: a cold boot to the title and the Inca room from his save, with 12
  and 0 interpreted instructions. It differs from the earlier downloads in
  two build options that came with the native build directory and were not
  compared in play: `SNESRECOMP_DSP_MIX_IMPL` is LLE (was NATIVE) and
  `SNESRECOMP_EXECUTION_DEFAULT` is off (was on). The executable's identity
  string still says `rom-derived-code=private`.
- **Wide view off was not tested** on the public build (the setting
  `iog.graphics/wide_view` disabled). The setting needs a restart and has no
  in-game row yet.
- **Picture settings** (November 27): Wide view, Classic 16:9 and Original
  4:3 are one launcher choice that needs a restart; the refusal message no
  longer claims the in-game settings change it; "Status display at the screen
  edges" is greyed out unless Picture is Wide view; Classic now opens at
  1280x720 like the wide view (checked), Original at 960x720. Enhanced world
  map applies live. The launcher pages were not clicked by hand.
- **Windows x64 only.** The tag also started the workflow builds for Linux,
  macOS, Android, 3DS and Vita; their results were not looked at and nothing
  from them was published.
- **GaiaLabs has not been told** that the dialogue pack and map data ship in a
  public build. They are generated from the public GPL-3.0 repository and
  carry the notice and license; telling them is a courtesy the owner may want
  to do himself.


## Cheats and conveniences

All eleven launcher options were run in the game on and off, against their
help text (evidence in `visual-fullgame-041/cheatcheck`). Nine work as
described. Two faults were fixed afterwards and not rerun: the run button's L
and R choices never ran (they are the game's guard) and were removed; the
game now caps minimum stats, max HP and DP itself instead of trusting the
launcher. Still open or untested:

- **Hold to advance** (fixed November 27): a button whose hold produced a
  generated page press is hidden from the game, once the message closes or a
  choice menu arrives, until it is released. Tested on native and
  interpreter (`ha_cases.py`): the item button held through "You're not
  equipped." pages once and never reopens it, a tap after release opens it
  again; deliberate taps open and close as before; A held into the Pyramid
  portal's question leaves it up until release, then Down and A jump in;
  the herb's question is not answered by a held button; the same with
  run-ahead 2 gives identical timelines. The earlier "keeps reopening" loop
  did not reproduce in the current build in 24 setups (town, dungeon, three
  forms, three speeds, four phases); its evidence folder no longer exists.
  A held button across a real state load, rewind and reset was tested in
  beta 21 (see "Held button across a load" at the top). Still not tested:
  the rewind panel operated by hand, run-ahead in the real game, netplay.
- **All Red Jewels cheat** (fixed November 27): it gave 50 minus those
  given, so later finds pushed the total past 50 (the owner's save held 54,
  which the achievement observer refuses). It now collects exactly the
  jewels still out (46 on a clean save; the trapped slaves' 3 and the
  slaver's 1 are left to be earned) and never passes 50. Tested through
  `IOG_TEST_ALL_JEWELS` on a clean and a partial save, not through the menu.
- **Room rewards** on boss clears, and the New Game+, randomizer and
  Apocalypse blocks: not run. The tested clears had the enemy counter set to 1
  before a real kill.
- **Stacking** for jewels handed to Gem and crystals in use: only herbs were
  consumed for real.
- **Enhanced world map:** "control sooner after leaving a town" not measured.
- **Quick item selection** with a menu open, past the ends of the list, and
  the Y and Select modifier choices: not run.
- **Changing cheats from the in-game settings** during play, and "switching
  off does not lower stats": not run.
- **Wide view off with `Widescreen = 0`** in the config: not run.
- **Launcher Input page:** Button prompts round-trips in tests and the page
  was rendered and looked at; it was not clicked by hand.

## Widescreen and renderer

- **Boss fights to victory** (November 27, bounded fixtures, not a connected
  campaign; evidence in `.local/batch-001/agents/bosses`): Vampires, Dark
  Gaia, Sand Fanger, Castoth, Mummy Queen, Solid Arm and the Babel F4 rematch
  were each won by the game's own fight logic (exact preset flags, warp into
  the arena, player HP and stats raised, nothing written to a boss). Victory
  state, rewards and exits came from the game; native = interpreter at every
  compared snapshot (2,332 in all). The attack button is A; the beta 17
  sweep attacked with Y, which is why it defeated nothing.
- **Vampires' circle window:** seen live in the fight; the wide field matched
  the original pixel for pixel in all 23 compared frames, through the victory.
- **Dark Gaia's defeat white-out** (fixed in beta 19): the death script
  switches the form to Will but never uploads his tiles before the map
  change, and the renderer read the player from ROM by the live form. It now
  decodes the player from VRAM while VRAM holds another form's sheet: 38 of
  71 frames differed from the original before, none after. The wide view's status
  display now fades too (beta 22, `HudColorMath`: the defeat script's
  fixed-colour add/subtract covers BG3, and the HUD plane was captured
  before colour math); its pixels equal the original's from frame 9700 to
  10232 except two low-brightness frames (at most 9/255 on up to 1,110
  pixels). The black margins beside this narrow arena stay black, per the
  narrow-room decision.
- **Castoth's defeat** (fixed in beta 19): 9 frames fell back to the
  original picture (a stale metasprite fills the rest of OAM, which was
  accepted only for the last actor, as in Babel F2); now 0, and the 20 frames
  around it match the original.
- **Not run:** the Babel F2, F3, F5 and F6 rematches, the comet flight, the
  Viper kill (only the live fight), and the Vampires' bomb puzzle afterwards.
- **Not staged at all:** the pause menu's status page; state loads in the
  mosaic-revealed rooms other than Luke's house (`5A`, `7D`, the Gem rooms),
  which the fix covers by inference.
- **Diamond Mine line** (scene $41, beta 22 check): not a renderer fault.
  It is a real cable in the room's BG2 (a 1024-px column at layer x
  648-655, scrolling at 3/2 of the camera, so it moves across the world);
  with the camera brought to 376 the original 4:3 picture shows the same
  cable and the wide field matches it outside the HUD. 19 Diamond Mine
  room entries and 9 walks in $41: no field differences. Caveat: that
  camera position was reached by poking Will's position; on foot the
  camera went no further left than 472.
- **Classic 16:9 picture** (fixed in beta 19, evidence in
  `.local/batch-001/agents/renderfix`): the Great Wall's green strip (the
  margin ran to the declared map width, past the art), Itory losing both side
  margins (the sky's own scroll cancelled the frame) and the walkable world
  map's streaks (a stale HUD split stopped HD Mode 7) are gone, through the
  GPU path; wide view and Original 4:3 frames are byte-identical before and
  after on the same routes. In beta 20 both margins at the Great Wall repeat
  the sky and dunes (no green in 14 staged runs, no seams at 4x zoom). Left:
  an 11-pixel black strip below the sky at the wall's right end, where the
  map itself ends; filling it from the sky layer showed loose cobblestones.
- **Walkable world map with Enhanced off, wide view:** the streaks are the
  original's coarse 1x ground, which this setting deliberately shows; the
  help text now says so. Classic and Original smooth it either way.
- **Euro arrival corners** (fixed in beta 22): while the scripted camera
  runs past the map's edge (frames 378-504, up to x 856) the original
  field shows the hardware tilemap ring there; the wide view now continues
  that ring above and below the field (plain one-to-one layers on a 32-row
  ring only). 16 of 16 sampled frames had black corners, none after; field
  equal in all 139 compared frames; every other frame byte-identical.
- **Prison entry** (beta 22 check): the authentic route from the throne
  room ($0A) shows no lit fallback frame (the arrival wave is a supported
  transition, field equal in 50 frames), and the cell scene stays wide to
  frame 4623 (the cell's examine flags were poked to run the cutscene). The
  old seed with the flat-blue phase is gone; that route is unchecked.
- **Single lit fallback frames** once reported in scenes `58`, `06`, `68` and
  `FE` did not reproduce in the 413,000-frame census. Not explained.
- **Walkable world map on the GPU path has no before/after pixel comparison.**
  The older test builds never used that path; the new picture was checked by
  eye only.
- **Not checked by a person:** the GPU presentation in general, the OpenGL ES
  path, and the Dual and Flip Grip layouts.
- **Other Mode 7 scenes** still use the software plane; only the walkable map
  ground is on the runner's GPU path.
- **Narrow rooms** keep black sides. This is the owner's decision, not a gap.
- **Scenes that stay at the original width by design** (logos, title, file
  select, inventory, statue ceremony, ending, credits, and `2A E4 E5 E7 E8 F0
  DC`) have no art beyond the edges. Leave them unless new art exists.
- **Console CPU cost** (span planning, render workers) has not been started.
  Measured on PC only: about 3 ms a frame original, 5 to 6 ms wide, 7 to 9 ms
  on the world map.

## Retranslation

- **1,098 of 1,133 rows use the authored layout.** The other 35 use the older
  reflowed layout.
- **About 166 strings have no GaiaLabs text** and stay in the original
  English. The owner decided to leave them; do not write replacements.
- **Round 3 of the scene sweep saw 364 of 772 authored rows in their scenes.**
  The remaining 408 were checked by the engine-level page check, not in their
  own scenes.
- **The four "failing" page-check samples pass in their own scenes** on the
  beta 18 pack (`08FBC8`, `0BD70E`, `0BDD34`, `0BE075`; November 27, evidence
  in `.local/batch-001/agents/translation`). The tool had read the current
  pack under an old name; it has since been deleted. Its failures were its
  own limits with slow typing and timed cards.
- **Kara's five-row pages:** Angel Village and the epilogue fit and leave her
  visible. The Dao hotel page now uses the original's four-row box (it was
  five rows); the box still covers Kara and the boy there, exactly as in the
  original English game.
- **Two GaiaLabs typos** fixed in the pack ("I want to experiencing",
  "like this this"); the first was seen in its scene, the second (Gold Ship
  bed) was not.
- **`04EA77`** is a typo found after the upstream comment on
  Azarem/IOGRetranslation#35; it is corrected locally only.

## SNESRecomp update (to `627b2f27`)

- **Nine of 142 route replays shift a scene load by one or two frames.**
  States, scene changes and end positions match. I attribute this to
  upstream's timing corrections but did not trace any of the nine to a commit.
- **All eight formerly skipped or failing tests pass** (November 27). Five
  needed test-only updates for deliberate changes (stubs for functions added
  in `812f480`, the native-default rule of `3ebc857`, the paused menu removed
  in `650c757`, the map canvas of `bb17cdf`, stubs for this fork's
  `SnesRa_Idle` and `FrameSkipNext`); no assertion was loosened. The two
  received-ROM tests ran against the pinned GaiaLabs reference ROM, kept
  apart from the Original build. The WRAM-copy native path is covered in
  `test_native_continuations` since beta 21, and the stand-in host test
  runner (pytest is not installed) now fails on any skip or missing case.
- **Upstream's new hi-res (512-dot) surface is unused here.** The game owns
  `draw_frame` and does not provide `draw_hires_frame`.
- **`build-tree.py` and `build-play.py`** still exist and link against the
  pre-update graph. Use `sdk-update/mk.py`. They were not deleted.
- **The settings-menu point** once considered for an upstream SNESRecomp issue
  was never rechecked against the updated code.

## Scratch cleanup (November 26)

At the owner's request the old private scratch under `.local` was cut from
141 GB to 5 GB. **Most `.local/batch-001/native-0xx` and
`visual-fullgame-0xx` paths named in `HANDOFF.md` and the `docs/` batch
notes no longer exist.** They were evidence archives; nothing current used
them. What was kept is exactly what these still need, checked by regenerating
the native graph byte-identically and rebuilding from what remained:

- `sdk-update/` (graph, native build directory, `ext4`/`ext5` native step
  sets, `mk.py`, `extend.py`, `grant.py`, `declare.py`, `prune.py`),
  `release/` (public build directory, GaiaLabs data, `rt.py`, release notes);
- the profile manifests the graph is generated from (inside `native-002` to
  `native-014`, `native-016/graph-world-v1`, `native-023`), the bundled Python
  (`native-007/tool-versions/python-current`), the GaiaLabs sources
  (`native-006`), `native-021/wram-effects-v1`;
- `visual-fullgame-041/`: `wsline` (the 142 routes), `sdk-survey`,
  `sdk-routes`, `playtest1-ui`, the baseline builds `cb-wsl2`, `cb-sdk0`,
  `cb-wsfix11`, and the save states the routes start from (spread over the
  remaining `visual-fullgame-0xx` folders);
- `owner-playtest-*` (the owner's saves, bug marks and session logs),
  `codex-history`, `manual-test-slots-025`.

`sdk-update/prune.py` is the script that worked out the keep list. After
each round of work delete the `cb-*` builds, `ui-*` and `travel-*` runs it
made; they are rebuildable.

## Housekeeping

- **`wsurvey/survey.py` overwrites `survey.json` on every run**, including a
  partial run. That destroyed the baseline once. Copy the baseline first, or
  give the script an output argument.
- **The GitHub contributors box** was to be rechecked. Not done.
- **`image-1795635901917.png`** in the repository root is the owner's pasted
  screenshot. Leave it; never commit it.
