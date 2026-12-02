#!/usr/bin/env python3
"""ROM-free checks of a packaged Linux or macOS build, run on the CI runner.

Extracts the .tar.gz or .zip into a fresh folder (so nothing the game writes on start
can reach the package) and checks:

  layout   one top folder, the game executable with its executable bit, the
           staged data and notices, the .sha256 beside the archive, and no
           player data;
  help     `babel-recomp --help` exits 0;
  no-rom   a headless start with no ROM (SDL dummy drivers, no file chooser
           reachable) anchors its config beside the executable, then stops
           with the "you must own the game" message and exit code 1 rather
           than crashing or hanging;
  gui      (--gui) the built-in launcher opens a real OpenGL window, draws
           LNG_SMOKE_FRAMES frames and quits with exit code 0. On Linux run
           this under xvfb-run.

No ROM is involved, so the game itself never starts: this proves the program
loads its libraries, finds its data and opens its launcher on this platform.
"""
from __future__ import annotations
import argparse
import hashlib
import os
from pathlib import Path
import platform
import stat
import subprocess
import sys
import tarfile
import zipfile
import tempfile

REQUIRED = ("babel-recomp", "START HERE.md", "LICENSE", "README.md", "i18n/structure.txt",
            "licenses/snesrecomp/LICENSE", "licenses/recomp-ui/LICENSE")
GAIALABS = ("i18n/gaialabs-dialogue.tsv", "i18n/gaialabs-world-map.bin", "i18n/gaialabs-mods.bin",
            "i18n/GAIALABS-NOTICE.md", "i18n/GPL-3.0.txt")
FORBIDDEN_SUFFIXES = (".sfc", ".smc", ".srm", ".sav", ".state", ".pcm", ".msu")
NO_PICKER_PATH = "/nonexistent-iog-smoke"   # no zenity/kdialog/osascript reachable


def fail(message: str) -> None:
    raise SystemExit(f"check_platform_package: {message}")


def package_top(archive: Path) -> str:
    """Linux packages are .tar.gz, macOS packages .zip (RecompLauncher's rule)."""
    for suffix in (".tar.gz", ".zip"):
        if archive.name.endswith(suffix):
            return archive.name.removesuffix(suffix)
    fail(f"not a .tar.gz or .zip package: {archive.name}")


def list_members(archive: Path) -> dict[str, tuple[str, int]]:
    """name -> (kind, Unix mode), kind being file, dir or other."""
    if archive.name.endswith(".tar.gz"):
        with tarfile.open(archive) as tar:
            return {m.name: ("file" if m.isfile() else "dir" if m.isdir() else "other", m.mode)
                    for m in tar.getmembers()}
    result = {}
    with zipfile.ZipFile(archive) as z:
        for info in z.infolist():
            mode = info.external_attr >> 16
            if info.create_system != 3 or not mode:
                fail(f"zip entry without a Unix mode: {info.filename}")
            kind = "dir" if stat.S_ISDIR(mode) else "file" if stat.S_ISREG(mode) else "other"
            result[info.filename.rstrip("/")] = (kind, stat.S_IMODE(mode))
    return result


def extract(archive: Path, destination: str) -> None:
    if archive.name.endswith(".tar.gz"):
        with tarfile.open(archive) as tar:
            tar.extractall(destination, filter="data")
        return
    with zipfile.ZipFile(archive) as z:   # zipfile drops modes: restore them
        for info in z.infolist():
            target = Path(z.extract(info, destination))
            if not info.is_dir():
                os.chmod(target, stat.S_IMODE(info.external_attr >> 16))


def check_layout(archive: Path, require_gaialabs: bool) -> str:
    checksum = archive.with_name(archive.name + ".sha256")
    if not checksum.is_file():
        fail(f"missing {checksum.name}")
    expected = f"{hashlib.sha256(archive.read_bytes()).hexdigest()} *{archive.name}\n"
    if checksum.read_text(encoding="ascii") != expected:
        fail(f"{checksum.name} does not match the archive")
    top = package_top(archive)
    members = list_members(archive)
    for name, (kind, mode) in members.items():
        if name != top and not name.startswith(top + "/"):
            fail(f"entry outside the top folder: {name}")
        if kind not in ("file", "dir"):
            fail(f"link or special file: {name}")
        if name.lower().endswith(FORBIDDEN_SUFFIXES) or name.endswith(("/config.ini", "/state.toml")):
            fail(f"player data in package: {name}")
    needed = REQUIRED + (GAIALABS if require_gaialabs else ())
    for relative in needed:
        if f"{top}/{relative}" not in members:
            fail(f"missing {relative}")
    if not members[f"{top}/babel-recomp"][1] & stat.S_IXUSR:
        fail("babel-recomp is not executable")
    print(f"layout: ok ({len(members)} entries)")
    return top


def run(game: Path, args: list[str], env: dict[str, str], timeout: int) -> subprocess.CompletedProcess:
    try:
        return subprocess.run([str(game), *args], cwd=Path.home(), env=env, capture_output=True,
                              text=True, errors="replace", timeout=timeout)
    except subprocess.TimeoutExpired:
        fail(f"{' '.join(args) or 'start'} did not finish within {timeout}s")


def main() -> None:
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("archive", type=Path)
    parser.add_argument("--require-gaialabs", action="store_true")
    parser.add_argument("--gui", action="store_true", help="also open the launcher window (needs a display)")
    parser.add_argument("--frames", type=int, default=120)
    parser.add_argument("--layout-only", action="store_true", help="check the archive without running it")
    args = parser.parse_args()
    archive = args.archive.resolve()
    top = check_layout(archive, args.require_gaialabs)
    if args.layout_only:
        return
    with tempfile.TemporaryDirectory(prefix="iog-smoke-") as tmp:
        extract(archive, tmp)
        folder = Path(tmp) / top
        game = folder / "babel-recomp"
        if platform.system() == "Darwin":
            subprocess.run(["codesign", "--verify", "--strict", "--verbose=2", str(game)], check=True)
        env = dict(os.environ, PATH=NO_PICKER_PATH)

        result = run(game, ["--help"], env, 60)
        if result.returncode != 0:
            fail(f"--help exited {result.returncode}\n{result.stdout}\n{result.stderr}")
        print("help: ok")

        headless = dict(env, SDL_VIDEODRIVER="dummy", SDL_AUDIODRIVER="dummy")
        result = run(game, ["--no-launcher"], headless, 120)
        output = result.stdout + result.stderr
        if result.returncode != 1 or "You must legally own" not in output:
            fail(f"no-ROM start exited {result.returncode} without the ownership message\n{output}")
        if not (folder / "config.ini").is_file():
            fail(f"config.ini was not written beside the executable\n{output}")
        print("no-rom: ok (config anchored beside the executable, clean refusal)")

        if args.gui:
            gui = dict(env, LNG_SMOKE_FRAMES=str(args.frames))
            result = run(game, [], gui, 300)
            output = result.stdout + result.stderr
            if result.returncode != 0:
                fail(f"launcher exited {result.returncode} (0 = drew {args.frames} frames and quit)\n{output}")
            print(f"gui: ok (launcher drew {args.frames} frames)")
            sys.stdout.write(output[-4000:])


if __name__ == "__main__":
    main()
