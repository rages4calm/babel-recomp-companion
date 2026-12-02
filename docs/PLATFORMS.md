# Illusion of Gaia Companion on Linux and macOS

Found a problem? Please report it:
https://github.com/rages4calm/babel-recomp-companion/issues

These downloads run the game on Linux and macOS. They are new: the Windows
version has had far more play, so please tell us what works and what does not.

## What you need

- Your own Illusion of Gaia (USA) ROM (`.sfc` or `.smc`). No game data is
  included in this download.
- A computer with OpenGL 3.3 or newer (any Mac that runs macOS 12 or newer;
  on Linux, any graphics driver from the last ten years).
- **Linux:** 64-bit x86 (`linux-x86_64`) with glibc 2.39 or newer (Ubuntu
  24.04, Fedora 40, Debian 13, current Arch or newer), a desktop session (X11
  or Wayland), and the usual desktop libraries: OpenGL (`libgl1`), ALSA,
  PulseAudio or PipeWire, and libcurl (`libcurl4`, used for RetroAchievements;
  the game does not start without it). Older systems need a build from source.
- **macOS:** macOS 12 Monterey or newer. Download `macos-arm64` for Apple
  silicon (M1 and newer) or `macos-x86_64` for Intel Macs.

## How to start

1. Extract the whole download (`.tar.gz` on Linux, `.zip` on macOS; both keep
   the game marked as a program) somewhere you can write to, such as your home
   folder or Documents. The game keeps its settings and saves in that folder,
   next to the `babel-recomp` program, so do not put it in a read-only place.
2. Start `babel-recomp`:
   - **Linux:** double-click it in your file manager, or run `./babel-recomp`
     in a terminal inside the folder. The archive already marks it as a
     program; if your extractor lost that, run `chmod +x babel-recomp`.
   - **macOS:** double-click it in Finder; it opens in Terminal. See the next
     section the first time.
3. The game's own launcher opens. Choose your ROM, then Play. The launcher
   also has the display, sound and controller settings and the Mods page.

### macOS: the first start

The program is not notarized by Apple (that needs a paid Apple developer
account), so macOS stops it the first time with a message that it cannot
check it. To allow it once:

- Open **System Settings > Privacy & Security**, scroll down to the message
  about `babel-recomp`, and click **Open Anyway**. Then double-click it again.
  (On macOS 14 and older, right-click the program and choose **Open** also
  works. macOS 15 removed that shortcut.)
- Or, in Terminal, clear the download mark from the whole folder once:
  `xattr -dr com.apple.quarantine ~/Downloads/babel-recomp-*-macos-*`
  (use the folder's real location).

Only download the game from the GitHub Releases page.

## What is different from Windows

- **No Companion launcher.** Windows has a separate launcher program with an
  Update button, a soundtrack importer and the Controls window. On Linux and macOS you use the game's built-in launcher,
  which has the ROM picker, display, sound and controller settings and mods.
- **No automatic updates.** To update, download the new version, extract it,
  and copy your `saves` folder and `config.ini` (and `keybinds.ini` if you
  have one) from the old folder into the new one.
- **No soundtrack import button.** To use an MSU-1 pack, extract it into a
  folder such as `msu1` inside the game folder, keeping its `.pcm` files
  together. Then on the launcher's Mods page turn on MSU-1 music and choose
  that folder.
- **The game runs in the interpreter.** The Windows download also contains
  compiled game code; these builds read everything from your ROM as it runs.
  The game is the same, but it needs a little more processor time.

Everything else is the same game: Wide view, the GaiaLabs Retranslation
script, the walkable world map, cheats and mods.

## When you report a problem

1. Before playing, make a folder named `diagnostics` next to `babel-recomp`
   and put an empty file named `on.txt` in it.
2. When you see something wrong, press the screenshot key (PrtSc). That
   saves a picture and marks the moment in the diagnostics log. A Mac
   keyboard has no PrtSc: change the `Screenshot = PrintScreen` line in
   `config.ini` to another key, for example `Screenshot = F9`, and free that
   key from the `Load =` line.
3. Open an issue (link at the top). Say **Linux or macOS**, your
   distribution or macOS version, Apple silicon or Intel, your graphics card
   if you know it, where you were and what you were doing, your Picture
   setting and controller. Attach the screenshot, the files from
   `diagnostics` and the `logs` folder. Never attach your ROM.

If the game does not start at all, run it from a terminal
(`./babel-recomp` inside the folder) and copy what it prints into the issue.

Based on Babel Recomp by mr0ta. Full credits are in README.md.
