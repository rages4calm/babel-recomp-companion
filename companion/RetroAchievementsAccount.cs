using System.Net.Http.Headers;
using System.Reflection;
using System.Text;
using System.Text.Json;

/// <summary>
/// RetroAchievements sign-in for the launcher. The password is sent once, over HTTPS, to
/// retroachievements.org to get a sign-in token; it is never stored or logged. Only the user
/// name and the token are kept, in retroachievements.token beside the game program, in the
/// two-line format the game reads (snesrecomp runner/src/achievements/snes_ra.c). Whether the
/// game uses RetroAchievements is [General] RetroAchievements in its config.ini.
/// </summary>
internal static class RetroAchievementsAccount
{
    internal const string Endpoint = "https://retroachievements.org/dorequest.php";
    internal const string CreateAccountUrl = "https://retroachievements.org/createaccount.php";
    internal const string TokenFile = "retroachievements.token";
    /// <summary>The RetroAchievements game for the USA ROM this Companion plays.</summary>
    internal const int GameId = 945;

    internal sealed record Result(bool Ok, string User, string Token, string Message);
    internal sealed record Account(string User, string Token);

    /// <summary>No account or machine details: the product, its version and the OS.</summary>
    internal static string UserAgent {
        get {
            var version = Assembly.GetEntryAssembly()?.GetCustomAttribute<AssemblyInformationalVersionAttribute>()?.InformationalVersion?.Split('+')[0] ?? "0";
            var os = OperatingSystem.IsWindows() ? "Windows" : OperatingSystem.IsMacOS() ? "macOS" : "Linux";
            return $"IllusionOfGaiaCompanion/{version} ({os}) Launcher";
        }
    }

    /// <summary>User names and tokens are plain ASCII on RetroAchievements; anything that could
    /// break the two-line token file is refused.</summary>
    internal static bool SafeValue(string? value) =>
        !string.IsNullOrEmpty(value) && value.Length < 64 && value.All(c => c > 32 && c < 127);

    /// <summary>Signs in with r=login2. <paramref name="handler"/> replaces the network in tests.</summary>
    internal static async Task<Result> SignInAsync(string user, string password, HttpMessageHandler? handler = null,
                                                   CancellationToken cancel = default)
    {
        user = user.Trim();
        if (user.Length == 0 || password.Length == 0) return new(false, "", "", "Enter your RetroAchievements user name and password.");
        try {
            using var http = handler == null ? new HttpClient() : new HttpClient(handler, disposeHandler: false);
            http.Timeout = TimeSpan.FromSeconds(30);
            http.DefaultRequestHeaders.UserAgent.ParseAdd(UserAgent);
            using var form = new FormUrlEncodedContent(new Dictionary<string, string> { ["r"] = "login2", ["u"] = user, ["p"] = password });
            using var response = await http.PostAsync(Endpoint, form, cancel);
            var body = await response.Content.ReadAsStringAsync(cancel);
            return Parse(body, (int)response.StatusCode);
        }
        catch (TaskCanceledException) { return new(false, "", "", "RetroAchievements did not answer. Check your connection and try again."); }
        catch (HttpRequestException) { return new(false, "", "", "Could not reach RetroAchievements. Check your connection and try again."); }
    }

    /// <summary>Reads a login2 answer. Separate from the network call for tests.</summary>
    internal static Result Parse(string body, int status)
    {
        try {
            using var json = JsonDocument.Parse(body);
            var root = json.RootElement;
            if (root.ValueKind != JsonValueKind.Object) return new(false, "", "", $"RetroAchievements sent an unexpected reply (HTTP {status}).");
            bool success = root.TryGetProperty("Success", out var s) && s.ValueKind == JsonValueKind.True;
            if (success && root.TryGetProperty("User", out var u) && u.ValueKind == JsonValueKind.String &&
                root.TryGetProperty("Token", out var t) && t.ValueKind == JsonValueKind.String) {
                string name = u.GetString() ?? "", token = t.GetString() ?? "";
                if (SafeValue(name) && SafeValue(token)) return new(true, name, token, $"Signed in as {name}.");
                return new(false, "", "", "RetroAchievements returned an account name this launcher cannot store.");
            }
            var error = root.TryGetProperty("Error", out var e) && e.ValueKind == JsonValueKind.String ? e.GetString() ?? "" : "";
            return new(false, "", "", error.Length > 0 ? error : $"Sign-in failed (HTTP {status}).");
        }
        catch (JsonException) { return new(false, "", "", $"RetroAchievements sent an unexpected reply (HTTP {status})."); }
    }

    internal static string TokenPath(string gameDirectory) => Path.Combine(gameDirectory, TokenFile);

    /// <summary>The stored account, or null when there is none (or the file is not one).</summary>
    internal static Account? ReadAccount(string gameDirectory)
    {
        var path = TokenPath(gameDirectory);
        if (!File.Exists(path)) return null;
        var lines = File.ReadAllText(path, Encoding.UTF8).Replace("\r\n", "\n").Split('\n');
        return lines.Length >= 2 && SafeValue(lines[0]) && SafeValue(lines[1]) ? new(lines[0], lines[1]) : null;
    }

    /// <summary>user, newline, token, newline: what the game's load_token reads. Written whole or not at all.</summary>
    internal static void WriteAccount(string gameDirectory, string user, string token)
    {
        if (!SafeValue(user) || !SafeValue(token)) throw new ArgumentException("Not a RetroAchievements user name and token.");
        var path = TokenPath(gameDirectory);
        var temp = path + "." + Guid.NewGuid().ToString("N") + ".tmp";
        try {
            using (var f = new FileStream(temp, FileMode.CreateNew, FileAccess.Write, FileShare.None)) {
                f.Write(Encoding.ASCII.GetBytes(user + "\n" + token + "\n")); f.Flush(true);
            }
            File.Move(temp, path, true);
        } finally { if (File.Exists(temp)) File.Delete(temp); }
    }

    internal static void DeleteAccount(string gameDirectory)
    {
        var path = TokenPath(gameDirectory);
        if (File.Exists(path)) File.Delete(path);
    }

    internal static string ConfigPath(string gameDirectory) => Path.Combine(gameDirectory, "config.ini");
    internal static bool ReadEnabled(string gameDirectory) => NativeSettings.ReadRetroAchievements(ConfigPath(gameDirectory));
    /// <summary>[General] RetroAchievements = 1/0, edited in place. The game writes a complete
    /// config.ini on its first start; before that there is nothing to edit.</summary>
    internal static void WriteEnabled(string gameDirectory, bool on) => NativeSettings.WriteRetroAchievements(ConfigPath(gameDirectory), on);
}
