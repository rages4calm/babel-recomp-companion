using System.Text.Json;
using Companion.Launcher.Core;

if (args.Contains("--engine")) { await EngineSmoke.Run(args); return; }
if (InputBindingsTests.Command(args)) return;
if (args.Contains("--mods-tests")) { NativeModSettingsTests.Run(); return; }
if (args.Contains("--language-tests")) { LanguageRomTests.Run(); return; }
if (args.Contains("--update-tests")) { await UpdateTests.RunAsync(); return; }
if (args.Contains("--activation")) { ActivationTests.Run(); return; }
if (args.Contains("--soundtrack-tests")) { await SoundtrackTests.RunAsync(); return; }
if (args.Length == 2 && args[0] == "--list-soundtracks") {
    var found = await SoundtrackService.FindInstalledAsync(args[1]);
    Console.WriteLine(JsonSerializer.Serialize(new { count = found.Count, found, active = SoundtrackActivation.Read(args[1]) }));
    return;
}
if (args.Length == 3 && args[0] == "--import-soundtrack") {
    var result = await SoundtrackService.ImportAsync(args[1], args[2]);
    var verified = await SoundtrackService.InspectInstalledAsync(result.PackDirectory);
    if (!verified.IsValid || result.CatalogId != "jud6ment-orchestra" || result.TrackCount != 28)
        throw new InvalidDataException("Owner pack did not match the expected verified JUD6MENT catalog.");
    SoundtrackActivation.Enable(args[2], result.PackDirectory);
    Console.WriteLine(JsonSerializer.Serialize(new { passed = true, result, verified = verified.IsValid,
        enabled = SoundtrackActivation.Read(args[2]).Enabled }));
    return;
}

var root = Path.Combine(Path.GetTempPath(), "GaiaCompanion-tests-" + Guid.NewGuid().ToString("N"));
Directory.CreateDirectory(root);
int checks = 0;
void Check(bool yes, string name) { if (!yes) throw new Exception(name); checks++; }
void Throws<T>(Action action, string name) where T : Exception { try { action(); } catch (T) { checks++; return; } throw new Exception(name); }
try {
    checks += RetroAchievementsTests.Run(Path.Combine(root, "retroachievements"));
    checks += InputBindingsTests.Run(Path.Combine(root, "input"));
    var adapter = new GameAdapter(Path.Combine(root, "preferences")); var profile = adapter.Profiles.Single();
    var exeDir = Path.Combine(root, "game with spaces"); Directory.CreateDirectory(exeDir);
    var exe = Path.Combine(exeDir, "babel-recomp.exe"); File.WriteAllText(exe, "synthetic engine; never executed");
    var config = Path.Combine(exeDir, "config.ini");
    File.WriteAllText(config, "# keep comment\r\n[Graphics]\r\nWidescreen = 1 # native view\r\nVSync = 1\r\nMode7Enabled = 0\r\nEnhancedMode7 = 1\r\nMode7Scale = 16\r\nMode7Supersample = 2\r\nCustom = untouched\r\n[Sound]\r\nVolume = 37\r\n[KeyMap]\r\nControls = custom mapping\r\n[Video]\r\nVsync = 1\r\nLinearFilter = 1\r\n[Emulation]\r\nVsync = 0\r\n");
    var before = File.ReadAllBytes(config);
    var initial = adapter.ReadSettings(profile); initial.Values["engine.path"] = OptionValue.From(exe);
    adapter.ApplySettings(profile, initial.Values, initial.Revision);
    Check(before.SequenceEqual(File.ReadAllBytes(config)), "source selection cannot overwrite native config");
    var native = adapter.ReadSettings(profile);
    Check(native.Values["video.widescreen"].GetBoolean(), "read native widescreen");
    Check(native.Values["video.vsync"].GetString() == "0", "read last native Video alias");
    Check(native.Values["video.filter"].GetBoolean(), "read filtering alias");
    Check(native.Values["audio.volume"].GetInt32() == 37, "read authoritative mixer");
    Check(!native.Values["video.mode7"].GetBoolean(), "shared Mode7Enabled controls visible setting rather than legacy EnhancedMode7");
    native.Values["video.mode7"] = OptionValue.From(true);
    native.Values["audio.volume"] = OptionValue.From(62); native.Values["video.vsync"] = OptionValue.From("1");
    Check(native.Values["video.picture"].GetString() == "wide" && native.Values["video.scaling"].GetString() == "sharp", "picture and scaling read the game defaults");
    native.Values["video.scaling"] = OptionValue.From("plain");   // the hidden filter setting follows the visible choice
    adapter.ApplySettings(profile, native.Values, native.Revision);
    var text = File.ReadAllText(config);
    Check(text.Contains("Custom = untouched\r\n"), "preserve unknown key and CRLF");
    Check(text.Contains("Controls = custom mapping"), "preserve control bindings");
    Check(text.Contains("Widescreen = 1 # native view"), "preserve untouched inline comment");
    Check(text.Contains("Vsync = 1") && text.Contains("LinearFilter = 0"), "write effective aliases");
    var afterScaling = adapter.ReadSettings(profile);
    Check(afterScaling.Values["video.scaling"].GetString() == "plain" && !NativeModSettings.ReadDisplay(exeDir).Hd, "scaling choice turns the HD filter off");
    afterScaling.Values["video.picture"] = OptionValue.From("original"); afterScaling.Values["video.scaling"] = OptionValue.From("smooth");
    adapter.ApplySettings(profile, afterScaling.Values, afterScaling.Revision);
    var shown = adapter.ReadSettings(profile); var mods = NativeModSettings.ReadDisplay(exeDir);
    Check(shown.Values["video.picture"].GetString() == "original" && !mods.WideView && !shown.Values["video.widescreen"].GetBoolean(), "original picture turns both widescreens off");
    Check(shown.Values["video.scaling"].GetString() == "smooth" && mods.Hd && mods.Filter == "smooth", "smooth scaling selects the xBR filter");
    shown.Values["video.picture"] = OptionValue.From("classic"); adapter.ApplySettings(profile, shown.Values, shown.Revision);
    shown = adapter.ReadSettings(profile);
    Check(shown.Values["video.picture"].GetString() == "classic" && shown.Values["video.widescreen"].GetBoolean() && !NativeModSettings.ReadDisplay(exeDir).WideView, "classic picture is the old widescreen alone");
    shown.Values["video.picture"] = OptionValue.From("wide"); adapter.ApplySettings(profile, shown.Values, shown.Revision);
    Check(adapter.ReadSettings(profile).Values["video.picture"].GetString() == "wide", "wide view round trips");
    shown = adapter.ReadSettings(profile); shown.Values["video.scaling"] = OptionValue.From("soft"); adapter.ApplySettings(profile, shown.Values, shown.Revision);
    shown = adapter.ReadSettings(profile); mods = NativeModSettings.ReadDisplay(exeDir);
    Check(shown.Values["video.scaling"].GetString() == "soft" && mods.Hd && mods.Filter == "soft" && File.ReadAllText(config).Contains("LinearFilter = 0"), "soft scaling selects the bicubic filter, not LinearFiltering");
    NativeModSettings.ApplyDisplay(exeDir, new(true, false, "sharp"));   // Soft as 0.4.1 stored it: HD off, bilinear on
    File.WriteAllText(config, File.ReadAllText(config).Replace("LinearFilter = 0", "LinearFilter = 1"));
    shown = adapter.ReadSettings(profile);
    Check(shown.Values["video.scaling"].GetString() == "soft", "old bilinear Soft still reads as Soft");
    adapter.ApplySettings(profile, shown.Values, shown.Revision); mods = NativeModSettings.ReadDisplay(exeDir);
    Check(mods.Hd && mods.Filter == "soft" && File.ReadAllText(config).Contains("LinearFilter = 0"), "the next Apply moves old Soft to bicubic");
    Check(adapter.ReadSettings(profile).Values["audio.volume"].GetInt32() == 62, "read applied native setting");
    Check(text.Contains("Mode7Enabled = 1") && text.Contains("EnhancedMode7 = 1"), "apply shared Mode 7 without changing legacy HD-pack setting");
    Check(text.Contains("Mode7Scale = 16") && text.Contains("Mode7Supersample = 2"), "Mode 7 toggle preserves quality and sampling");
    File.WriteAllText(config, text.Replace("Vsync = 1", "Vsync = adaptive"));
    Check(adapter.ReadSettings(profile).Values["video.vsync"].GetString() == "adaptive", "read adaptive VSync");
    File.WriteAllText(config, text.Replace("Vsync = 1", "Vsync = 2"));
    Check(adapter.ReadSettings(profile).Values["video.vsync"].GetString() == "adaptive", "normalize numeric adaptive VSync");
    File.WriteAllText(config, text.Replace("Vsync = 1", "Vsync = true"));
    Check(adapter.ReadSettings(profile).Values["video.vsync"].GetString() == "1", "normalize legacy boolean VSync");
    var rollback = adapter.ReadSettings(profile); var rollbackBytes = File.ReadAllBytes(config);
    rollback.Values["audio.volume"] = OptionValue.From(75);
    Throws<IOException>(() => NativeSettings.Apply(adapter.ReadSettings(profile), rollback.Values, () => { }, () => throw new IOException("synthetic failed commit")), "rollback on preference commit failure");
    Check(rollbackBytes.SequenceEqual(File.ReadAllBytes(config)), "rollback restores exact native bytes");
    var stale = adapter.ReadSettings(profile); File.AppendAllText(config, "# external edit\r\n"); var edited = File.ReadAllBytes(config);
    stale.Values["audio.volume"] = OptionValue.From(12);
    Throws<SettingsConflictException>(() => adapter.ApplySettings(profile, stale.Values, stale.Revision), "reject stale native write");
    Check(edited.SequenceEqual(File.ReadAllBytes(config)), "stale write preserves external edit");
    var bad = Path.Combine(root, "bad.sfc"); File.WriteAllBytes(bad, new byte[2097152]);
    Check(!GameAdapter.VerifyRom(bad), "reject wrong same-size ROM");
    File.WriteAllBytes(bad, new byte[2097152 + 512]); Check(!GameAdapter.VerifyRom(bad), "reject headered wrong ROM");
    var values = adapter.ReadSettings(profile).Values; values["rom.path"] = OptionValue.From(bad);
    Check(!adapter.CheckReady(profile, values).Ready, "wrong ROM disables Play");
    Throws<InvalidOperationException>(() => adapter.BuildLaunchPlan(profile, values, false), "launch validates readiness");
    Throws<NotSupportedException>(() => adapter.BuildLaunchPlan(profile, values, true), "reject unqualified Resume");
    if (args.Length == 2 && args[0] == "--rom") {
        var rom = Path.GetFullPath(args[1]); Check(GameAdapter.VerifyRom(rom), "verify owner ROM read only");
        values["rom.path"] = OptionValue.From(rom); values["launch.mode"] = OptionValue.From("game");
        var direct = adapter.BuildLaunchPlan(profile, values, false);
        Check(direct.Executable == exe && direct.WorkingDirectory == exeDir, "launch anchors native save paths");
        Check(direct.Arguments.SequenceEqual(new[] { "--no-launcher", "--rom", rom }), "structured direct launch arguments");
        values["launch.mode"] = OptionValue.From("babel");
        Check(adapter.BuildLaunchPlan(profile, values, false).Arguments[0] == "--launcher", "retain Babel management path");
        var headered = Path.Combine(root, "owner-headered.sfc");
        using (var target = File.Create(headered)) { target.Write(new byte[512]); using var input = File.OpenRead(rom); input.CopyTo(target); }
        Check(GameAdapter.VerifyRom(headered), "verify header normalization");
    }
    File.WriteAllText(config, "[Sound]\nVolume = 1\nVolume = 2\n");
    Throws<InvalidDataException>(() => adapter.ReadSettings(profile), "duplicate key fails closed");
    File.WriteAllText(config, "[Sound]\nVolume = broken\n");
    Throws<InvalidDataException>(() => adapter.ReadSettings(profile), "unreadable native value fails closed");
    var freshDir = Path.Combine(root, "uninitialized-game"); Directory.CreateDirectory(freshDir);
    var freshExe = Path.Combine(freshDir, "babel-recomp.exe"); File.WriteAllText(freshExe, "synthetic only");
    var freshAdapter = new GameAdapter(Path.Combine(root, "fresh-preferences")); var fresh = freshAdapter.ReadSettings(profile);
    fresh.Values["engine.path"] = OptionValue.From(freshExe); freshAdapter.ApplySettings(profile, fresh.Values, fresh.Revision);
    Check(!File.Exists(Path.Combine(freshDir, "config.ini")), "path selection leaves engine defaults uninitialized");
    fresh = freshAdapter.ReadSettings(profile); fresh.Values["audio.volume"] = OptionValue.From(65);
    Throws<InvalidOperationException>(() => freshAdapter.ApplySettings(profile, fresh.Values, fresh.Revision), "native edits require complete engine initialization");
    Check(!File.Exists(Path.Combine(freshDir, "config.ini")), "blocked native edit cannot create partial config");

    // A saved game program in a folder that is gone (a manual install beside it, the old folder deleted)
    // falls back to the babel-recomp.exe next to the launcher, and that is saved. The ROM path stays.
    {
        var games = Path.Combine(root, "Games"); var current = Path.Combine(games, "v0.2.0-beta.22"); Directory.CreateDirectory(current);
        var own = Path.Combine(current, "babel-recomp.exe"); File.WriteAllText(own, "synthetic only");
        File.WriteAllText(Path.Combine(current, "config.ini"), "[Graphics]\nWidescreen = 1\n");
        var gone = Path.Combine(games, "v0.2.0-beta.20", "babel-recomp.exe");
        var rom = Path.Combine(games, "v0.2.0-beta.20", "Illusion of Gaia (USA).sfc");
        var data = Path.Combine(root, "moved-preferences");
        var moved = new GameAdapter(data) { OwnEngineOverride = own };
        var settingsFile = Path.Combine(moved.ProfileDirectory(profile), "settings.json");
        void Saved(object values) { Directory.CreateDirectory(Path.GetDirectoryName(settingsFile)!); File.WriteAllText(settingsFile, JsonSerializer.Serialize(values)); }
        string? OnDisk(string key) => JsonDocument.Parse(File.ReadAllText(settingsFile)).RootElement.TryGetProperty(key, out var v) ? v.GetString() : null;

        Saved(new Dictionary<string, string> { ["engine.path"] = gone, ["rom.path"] = rom, ["launch.mode"] = "game" });
        var read = moved.ReadSettings(profile);
        Check(read.Values["engine.path"].GetString() == own, "deleted install folder: engine path falls back to the launcher's own folder");
        Check(OnDisk("engine.path") == own, "the fallback is saved");
        Check(OnDisk("rom.path") == rom && read.Values["rom.path"].GetString() == rom, "ROM path is kept as saved");
        Check(OnDisk("launch.mode") == "game", "other preferences are kept");
        Check(moved.CheckReady(profile, read.Values).Summary != "Set the game program on the Game page, then Apply.", "Play no longer says the game program is missing");
        read.Values["audio.volume"] = OptionValue.From(42); moved.ApplySettings(profile, read.Values, read.Revision);
        Check(File.ReadAllText(Path.Combine(current, "config.ini")).Contains("Volume = 42"), "Apply works after the fallback (revision consistent)");

        foreach (var invalid in new[] { "babel-recomp.exe", "", Path.Combine(games, "v0.2.0-beta.20") }) {
            Saved(new Dictionary<string, string> { ["engine.path"] = invalid, ["rom.path"] = rom });
            Check(moved.ReadSettings(profile).Values["engine.path"].GetString() == own && OnDisk("engine.path") == own, "invalid saved engine path replaced: '" + invalid + "'");
        }
        var elsewhere = Path.Combine(root, "elsewhere"); Directory.CreateDirectory(elsewhere);
        var other = Path.Combine(elsewhere, "babel-recomp.exe"); File.WriteAllText(other, "synthetic only");
        Saved(new Dictionary<string, string> { ["engine.path"] = other, ["rom.path"] = rom });
        Check(moved.ReadSettings(profile).Values["engine.path"].GetString() == other && OnDisk("engine.path") == other, "a saved game program that exists elsewhere is respected");
        Saved(new Dictionary<string, string> { ["engine.path"] = gone, ["rom.path"] = rom });
        var noOwn = new GameAdapter(data) { OwnEngineOverride = null };   // the test host's folder has no babel-recomp.exe
        Check(noOwn.ReadSettings(profile).Values["engine.path"].GetString() == gone && OnDisk("engine.path") == gone, "without a game beside the launcher, nothing is changed");
        File.Delete(settingsFile);
        moved.ReadSettings(profile);
        Check(!File.Exists(settingsFile), "never-chosen path: nothing is written");
    }
    // The whole game folder is moved: the imported soundtrack inside it is selected in its new place.
    {
        var old = Path.Combine(root, "music-old"); var now = Path.Combine(root, "music-new");
        var catalog = Path.Combine(old, "mods/preloaded/packages/iog.enhancements/1.0.0"); Directory.CreateDirectory(catalog);
        File.WriteAllText(Path.Combine(catalog, "manifest.toml"), "[[feature]]\nid = \"msu1\"\ndefault_enabled = false\n");
        File.WriteAllText(Path.Combine(old, "babel-recomp.exe"), "synthetic only");
        var pack = Path.Combine(old, "msu1", "companion-packs", "test-pack"); Directory.CreateDirectory(pack);
        SoundtrackActivation.Enable(old, pack);
        Directory.Move(old, now);
        var music = new GameAdapter(Path.Combine(root, "music-preferences")) { OwnEngineOverride = Path.Combine(now, "babel-recomp.exe") };
        var file = Path.Combine(music.ProfileDirectory(profile), "settings.json"); Directory.CreateDirectory(Path.GetDirectoryName(file)!);
        File.WriteAllText(file, JsonSerializer.Serialize(new Dictionary<string, string> { ["engine.path"] = Path.Combine(old, "babel-recomp.exe") }));
        music.ReadSettings(profile);
        var track = SoundtrackActivation.Read(now);
        Check(track.Enabled && track.PackDirectory == Path.Combine(now, "msu1", "companion-packs", "test-pack"), "moved game folder: the imported soundtrack follows it");
        var state = Path.Combine(now, "mods/preloaded/state.toml");
        Directory.Delete(track.PackDirectory!); var gone = File.ReadAllBytes(state); music.ReadSettings(profile);
        Check(gone.SequenceEqual(File.ReadAllBytes(state)), "a soundtrack that is in neither place keeps its saved choice");
        Directory.CreateDirectory(track.PackDirectory!); SoundtrackActivation.Disable(now); Directory.Move(now, old);
        var off = File.ReadAllBytes(Path.Combine(old, "mods/preloaded/state.toml")); SoundtrackActivation.FollowMovedFolder(old);
        Check(off.SequenceEqual(File.ReadAllBytes(Path.Combine(old, "mods/preloaded/state.toml"))), "original audio stays selected after a move");
    }
    Console.WriteLine(JsonSerializer.Serialize(new { passed = true, checks, synthetic = true, gameLaunched = false }));
} finally { Directory.Delete(root, true); }
