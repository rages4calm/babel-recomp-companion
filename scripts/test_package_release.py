"""Synthetic packaging gates: no real game inputs or executables required."""
import contextlib
import hashlib
import io
import tarfile
from pathlib import Path
import tempfile
import unittest
import zipfile

from package_release import PUBLIC_ID, PRIVATE_ID, package


class PackageTests(unittest.TestCase):
    def setUp(self):
        self.temp = tempfile.TemporaryDirectory()
        self.addCleanup(self.temp.cleanup)
        self.root = Path(self.temp.name)
        self.build = self.root / "build"
        self.build.mkdir()
        (self.root / "recomplauncher.json").write_text("{}")
        for path in ("assets/image.txt", "i18n/structure.txt", "mods/preloaded/catalog.txt"):
            target = self.build / path
            target.parent.mkdir(parents=True, exist_ok=True)
            target.write_text("synthetic")
        for path in ("LICENSE", "README.md", "MODS.md", "VERSION", "mods/preloaded/catalog.txt", "snesrecomp/LICENSE",
                     "snesrecomp/THIRD_PARTY_ATTRIBUTION.md", "recomp-ui/LICENSE",
                     "snesrecomp/third_party/rcheevos/LICENSE",
                     "build/_deps/sdl3-src/LICENSE.txt", "docs/PLATFORMS.md", "companion/README.md"):
            target = self.root / path
            target.parent.mkdir(parents=True, exist_ok=True)
            target.write_text("1.0" if path == "VERSION" else "synthetic notice")
        (self.build / "CMakeCache.txt").write_text("SNESRECOMP_INTERPRETER_ONLY:BOOL=ON\n")
        self.binary = self.build / "babel-recomp.exe"
        self.binary.write_bytes(PUBLIC_ID)

    def pack(self):
        with contextlib.redirect_stdout(io.StringIO()):
            return package(self.build, "windows-test", self.root)

    def test_notices_and_no_owner_state(self):
        (self.build / "config.ini").write_text("owner data - must not ship")
        (self.build / "mods/preloaded/state.toml").write_text("owner mod preferences")
        with zipfile.ZipFile(self.pack()) as archive:
            names = archive.namelist()
        self.assertTrue(any(n.endswith("licenses/snesrecomp/THIRD_PARTY_ATTRIBUTION.md") for n in names))
        self.assertTrue(any(n.endswith("licenses/dependencies/sdl3-src/LICENSE.txt") for n in names))
        self.assertFalse(any(n.endswith("config.ini") for n in names))
        self.assertFalse(any(n.endswith("state.toml") for n in names))

    def test_checksum_written_next_to_zip(self):
        archive = self.pack()
        checksum = archive.with_name(archive.name + ".sha256")
        expected = hashlib.sha256(archive.read_bytes()).hexdigest()
        self.assertEqual(checksum.read_bytes(), f"{expected} *{archive.name}\n".encode("ascii"))

    def test_aot_cache_rejected(self):
        (self.build / "CMakeCache.txt").write_text("SNESRECOMP_INTERPRETER_ONLY:BOOL=OFF\n")
        with self.assertRaisesRegex(ValueError, "INTERPRETER_ONLY"):
            self.pack()

    def test_stale_aot_binary_rejected_even_with_on_cache(self):
        self.binary.write_bytes(PRIVATE_ID)
        with self.assertRaisesRegex(ValueError, "identity"):
            self.pack()

    def test_legacy_unstamped_binary_rejected(self):
        self.binary.write_bytes(b"old executable")
        with self.assertRaisesRegex(ValueError, "identity"):
            self.pack()

    def test_private_nested_data_preserves_previous_archive(self):
        previous = self.pack()
        content = previous.read_bytes()
        (self.root / "mods/preloaded/private.SFC").write_bytes(b"synthetic")
        with self.assertRaisesRegex(ValueError, "Private/player"):
            self.pack()
        self.assertEqual(previous.read_bytes(), content)
        self.assertEqual(list((self.root / "dist").glob(".package-*")), [])

    def test_missing_notice_rejected(self):
        (self.root / "recomp-ui/LICENSE").unlink()
        with self.assertRaisesRegex(ValueError, "license missing"):
            self.pack()

    def companion_dir(self):
        companion = self.root / "launcher"
        for name in ("illusion-of-gaia.Companion.exe", "illusion-of-gaia.Companion.dll",
                     "illusion-of-gaia.Companion.deps.json", "illusion-of-gaia.Companion.runtimeconfig.json",
                     "Companion.Launcher.Core.dll", "Companion.Launcher.Windows.dll"):
            target = companion / name
            target.parent.mkdir(parents=True, exist_ok=True)
            target.write_text("synthetic")
        (self.root / "companion/LICENSE-CompanionLauncher.txt").write_text("synthetic notice")
        (self.root / "recomplauncher.json").write_text("{}")
        return companion

    def test_companion_package_needs_no_achievement_catalog(self):
        # RetroAchievements replaced the local catalog: the launcher ships
        # without assets/achievements, the RA player guide and rcheevos's
        # licence go in.
        (self.root / "docs/RETROACHIEVEMENTS.md").write_text("synthetic guide")
        archive = self.pack_tag("windows-x86_64", companion=self.companion_dir())
        with zipfile.ZipFile(archive) as package:
            names = package.namelist()
        self.assertFalse(any("achievements/catalog.json" in n for n in names))
        self.assertTrue(any(n.endswith("/docs/RETROACHIEVEMENTS.md") for n in names))
        self.assertFalse(any(n.endswith("ACHIEVEMENTS-INTEGRATION.md") for n in names))
        self.assertTrue(any(n.endswith("licenses/snesrecomp/third_party/rcheevos/LICENSE") for n in names))

    def test_retroachievements_token_never_ships(self):
        (self.build / "assets/retroachievements.token").write_text("user\ntoken\n")
        with self.assertRaisesRegex(ValueError, "Private/player"):
            self.pack()

    def test_missing_rcheevos_license_rejected(self):
        (self.root / "snesrecomp/third_party/rcheevos/LICENSE").unlink()
        with self.assertRaisesRegex(ValueError, "license missing"):
            self.pack()

    def test_path_traversal_tag_rejected(self):
        with self.assertRaisesRegex(ValueError, "platform tag"):
            package(self.build, "../../outside", self.root)

    def posix_build(self):
        self.binary.unlink()
        self.binary = self.build / "babel-recomp"
        self.binary.write_bytes(PUBLIC_ID)

    def pack_tag(self, tag, **kwargs):
        with contextlib.redirect_stdout(io.StringIO()):
            return package(self.build, tag, self.root, **kwargs)

    def test_windows_release_name_needs_companion(self):
        # The launcher's updater downloads exactly this name; an
        # interpreter-only CI zip must never be able to take it.
        with self.assertRaisesRegex(ValueError, "--companion"):
            self.pack_tag("windows-x86_64")

    def test_every_platform_package_carries_recomplauncher_json(self):
        self.posix_build()
        for tag in ("linux-x86_64", "macos-arm64"):
            archive = self.pack_tag(tag)
            if archive.name.endswith(".zip"):
                with zipfile.ZipFile(archive) as z:
                    names = z.namelist()
            else:
                with tarfile.open(archive) as tar:
                    names = tar.getnames()
            self.assertIn(f"babel-recomp-1.0-{tag}/recomplauncher.json", names)

    def test_linux_tarball_layout_and_modes(self):
        self.posix_build()
        (self.build / "config.ini").write_text("owner data - must not ship")
        archive = self.pack_tag("linux-x86_64")
        self.assertEqual(archive.name, "babel-recomp-1.0-linux-x86_64.tar.gz")
        self.assertFalse((self.root / "dist/babel-recomp-1.0-linux-x86_64.zip").exists())
        top = "babel-recomp-1.0-linux-x86_64"
        with tarfile.open(archive) as tar:
            members = {m.name: m for m in tar.getmembers()}
        self.assertEqual(members[f"{top}/babel-recomp"].mode, 0o755)
        self.assertTrue(members[top].isdir())
        self.assertEqual(members[top].mode, 0o755)
        self.assertEqual(members[f"{top}/LICENSE"].mode, 0o644)
        self.assertIn(f"{top}/START HERE.md", members)
        self.assertNotIn(f"{top}/START HERE.txt", members)
        self.assertIn(f"{top}/assets/image.txt", members)
        self.assertIn(f"{top}/licenses/recomp-ui/LICENSE", members)
        self.assertFalse(any(n.startswith(f"{top}/companion") for n in members))
        self.assertFalse(any(n.endswith("config.ini") for n in members))
        for name, member in members.items():
            self.assertTrue(name == top or name.startswith(top + "/"), name)
            self.assertFalse(member.issym() or member.islnk(), name)
            self.assertEqual((member.uid, member.gid, member.uname, member.gname), (0, 0, "", ""))
        checksum = archive.with_name(archive.name + ".sha256")
        expected = hashlib.sha256(archive.read_bytes()).hexdigest()
        self.assertEqual(checksum.read_bytes(), f"{expected} *{archive.name}\n".encode("ascii"))

    def test_macos_zip_keeps_unix_modes(self):
        # RecompLauncher takes a Mac build only from a .zip named -macos-<arch>.
        self.posix_build()
        archive = self.pack_tag("macos-x86_64")
        self.assertEqual(archive.name, "babel-recomp-1.0-macos-x86_64.zip")
        self.assertFalse((self.root / "dist/babel-recomp-1.0-macos-x86_64.tar.gz").exists())
        top = "babel-recomp-1.0-macos-x86_64"
        with zipfile.ZipFile(archive) as z:
            infos = {i.filename: i for i in z.infolist()}
        mode = lambda name: infos[name].external_attr >> 16
        self.assertTrue(all(i.create_system == 3 for i in infos.values()))
        self.assertEqual(mode(f"{top}/babel-recomp"), 0o100755)
        self.assertEqual(mode(f"{top}/LICENSE"), 0o100644)
        self.assertEqual(mode(f"{top}/"), 0o40755)
        self.assertIn(f"{top}/START HERE.md", infos)
        self.assertFalse(any(n.endswith("config.ini") for n in infos))
        self.assertTrue(all(n.startswith(top + "/") for n in infos))
        checksum = archive.with_name(archive.name + ".sha256")
        expected = hashlib.sha256(archive.read_bytes()).hexdigest()
        self.assertEqual(checksum.read_bytes(), f"{expected} *{archive.name}\n".encode("ascii"))

    def test_macos_zip_with_gaialabs(self):
        self.posix_build()
        data = self.root / "gaialabs"
        data.mkdir()
        for name in ("gaialabs-dialogue.tsv", "gaialabs-world-map.bin", "gaialabs-mods.bin"):
            (data / name).write_text("synthetic")
        for name in ("GAIALABS-NOTICE.md", "GPL-3.0.txt"):
            target = self.root / "res/release" / name
            target.parent.mkdir(parents=True, exist_ok=True)
            target.write_text("synthetic notice")
        archive = self.pack_tag("macos-arm64", gaialabs=data)
        with zipfile.ZipFile(archive) as z:
            names = z.namelist()
        for name in ("gaialabs-mods.bin", "GPL-3.0.txt"):
            self.assertIn(f"babel-recomp-1.0-macos-arm64/i18n/{name}", names)

    def test_posix_tag_rejects_windows_executable(self):
        with self.assertRaisesRegex(ValueError, "Linux/macOS executable"):
            self.pack_tag("linux-x86_64")

    def test_posix_tag_rejects_native_build(self):
        self.posix_build()
        self.binary.write_bytes(PRIVATE_ID)
        (self.build / "CMakeCache.txt").write_text("SNESRECOMP_INTERPRETER_ONLY:BOOL=OFF\n")
        with self.assertRaisesRegex(ValueError, "interpreter-only"):
            self.pack_tag("macos-x86_64", native=True)


if __name__ == "__main__":
    unittest.main()
