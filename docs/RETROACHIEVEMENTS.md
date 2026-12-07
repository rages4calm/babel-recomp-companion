# RetroAchievements

Illusion of Gaia Companion earns the official
[Illusion of Gaia set on RetroAchievements](https://retroachievements.org/game/945)
while you play. It replaces the earlier built-in achievements.

## Turning it on

1. In the Companion launcher, press **RetroAchievements** in the left column.
   (The game's own launcher, `babel-recomp.exe --launcher`, has the same sign-in
   under Settings.)
2. Sign in with your [retroachievements.org](https://retroachievements.org) user
   name and password. No account yet? Press **Create an account**.
3. Leave **Use RetroAchievements** ticked and play. A message shows how many
   achievements you have when the game starts, and each unlock appears the same way.

Your password is sent once, over HTTPS, to retroachievements.org to get a sign-in
token. It is never stored. Only your user name and that token are kept, in
`retroachievements.token` beside `babel-recomp.exe`. **Sign out** deletes it.
Updates keep the file, like your saves.

### Playing through RecompLauncher

RecompLauncher's **Play** goes straight into the game, past both launchers, so sign
in once from the game folder:

1. On the game's page in RecompLauncher, press **RetroAchievements Sign-In**. It
   opens the game folder.
2. Run `illusion-of-gaia.Companion.exe` (Windows) or `babel-recomp` (Linux and
   macOS) from that folder, press **RetroAchievements** (on Linux and macOS it is
   under the launcher's Settings) and sign in. Close it again.
3. Play from RecompLauncher as usual. The game remembers the sign-in, and
   RecompLauncher's updates keep it.

The in-game settings (**Esc**) have a **RetroAchievements** section too: turn it on
or off and see whether you are signed in and how many achievements you have.

## What to expect

- **Casual mode only.** RetroAchievements does not accept Hardcore from PC ports
  like this one: they have save states, rewind and cheats. Your unlocks count as
  Casual (softcore). Loading a save state or rewinding restarts any achievement
  that was partway through, from that moment.
- **What turns it off for the session**, with a message saying why:
  cheats (Refill HP, Minimum DP, Minimum stats, All 50 Red Jewels, room-clear
  rewards above 1x), a Randomizer seed, New Game+, Apocalypse Gaia, and the
  Spanish, French or German text from an Illusion of Time ROM. The set was made
  for the USA game; the GaiaLabs Retranslation and the other GaiaLabs options keep
  it on. Close the game and start again without them to earn achievements.
- **Internet needed.** Unlocks are sent as they happen. If the connection drops
  for a moment, the game says so and keeps retrying while you play. When you quit,
  it waits up to 3 seconds for unlocks still on their way; an unlock that could
  not be sent before you quit offline is not kept.
- **The USA ROM.** RetroAchievements recognises the game by the same USA ROM the
  Companion already asks for.

## Earlier built-in achievements

The previous local achievements and their browser were removed. Their progress
files were left untouched in `UserData/Achievements` but are no longer read.

## How it works

The game runs as native code, not in an emulator, but its memory is the SNES
memory the set was written for. The official
[rcheevos](https://github.com/RetroAchievements/rcheevos) library (MIT licence,
in `licenses/snesrecomp/third_party/rcheevos/LICENSE`) checks the set's
conditions after every frame, exactly as an emulator would. Requests go out with
the User-Agent `IllusionOfGaiaCompanion/<version> (<OS>)` plus the rcheevos
version, and nothing about you or your computer.

For developers: `SNESRECOMP_RA_DUMP_SET=<file>` writes the loaded set's
achievement definitions to that file after sign-in, for reviewing which memory
each achievement reads. GaiaLabs options that turn out to conflict with the set
go in the table in `src/iog_ra.c`, which is empty until that review is done.
