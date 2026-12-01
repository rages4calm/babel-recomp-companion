using System.Net;
using System.Text;

/// <summary>
/// The launcher's RetroAchievements sign-in, with a fake network: the login request it sends,
/// what it keeps (user and token only, in the two-line file the game reads), the config.ini
/// switch edited in place, and the replies it refuses. Never reaches retroachievements.org.
/// </summary>
internal static class RetroAchievementsTests
{
    /// <summary>Records each request and answers with a canned reply.</summary>
    internal sealed class FakeServer : HttpMessageHandler
    {
        private readonly Func<HttpRequestMessage, string, HttpResponseMessage> answer;
        internal readonly List<(HttpRequestMessage Request, string Body)> Seen = new();
        internal FakeServer(Func<HttpRequestMessage, string, HttpResponseMessage> answer) => this.answer = answer;
        protected override async Task<HttpResponseMessage> SendAsync(HttpRequestMessage request, CancellationToken cancel)
        {
            var body = request.Content == null ? "" : await request.Content.ReadAsStringAsync(cancel);
            Seen.Add((request, body));
            return answer(request, body);
        }
        internal static FakeServer Json(string json, HttpStatusCode code = HttpStatusCode.OK) =>
            new((_, _) => new HttpResponseMessage(code) { Content = new StringContent(json, Encoding.UTF8, "application/json") });
    }

    internal static int Run(string root)
    {
        int checks = 0;
        void Check(bool yes, string name) { if (!yes) throw new Exception("RetroAchievements: " + name); checks++; }
        var game = Path.Combine(root, "game folder"); Directory.CreateDirectory(game);
        var config = Path.Combine(game, "config.ini");
        const string password = "correct horse battery staple";

        // A good sign-in: one POST of r=login2 to dorequest.php over HTTPS, with the product User-Agent.
        var ok = FakeServer.Json("{\"Success\":true,\"User\":\"Player_1\",\"Token\":\"AbCdEf0123456789\",\"Score\":10}");
        var result = RetroAchievementsAccount.SignInAsync("  Player_1 ", password, ok).GetAwaiter().GetResult();
        Check(result.Ok && result.User == "Player_1" && result.Token == "AbCdEf0123456789", "login2 answer read");
        Check(ok.Seen.Count == 1, "one request");
        var (request, body) = ok.Seen[0];
        Check(request.Method == HttpMethod.Post && request.RequestUri!.ToString() == "https://retroachievements.org/dorequest.php", "POST to dorequest.php over HTTPS");
        var form = body.Split('&').Select(x => x.Split('=')).ToDictionary(x => x[0], x => WebUtility.UrlDecode(x[1]));
        Check(form["r"] == "login2" && form["u"] == "Player_1" && form["p"] == password && form.Count == 3, "r=login2, u, p and nothing else");
        var agent = request.Headers.UserAgent.ToString();
        Check(agent.StartsWith("IllusionOfGaiaCompanion/") && agent.Contains("(Windows)") && !agent.Contains("Player_1") &&
              !agent.Contains(Environment.UserName, StringComparison.OrdinalIgnoreCase) && !agent.Contains(Environment.MachineName, StringComparison.OrdinalIgnoreCase),
              "User-Agent names the product only: " + agent);

        // Kept: the two lines snes_ra.c reads, nothing else, and never the password.
        RetroAchievementsAccount.WriteAccount(game, result.User, result.Token);
        var token = RetroAchievementsAccount.TokenPath(game);
        Check(Path.GetFileName(token) == "retroachievements.token" && Path.GetDirectoryName(token) == game, "token file beside the game program");
        Check(File.ReadAllBytes(token).SequenceEqual(Encoding.ASCII.GetBytes("Player_1\nAbCdEf0123456789\n")), "token file: user line, token line");
        Check(!File.ReadAllText(token).Contains(password), "password never written");
        Check(Directory.EnumerateFiles(game).Count() == 1, "no temporary or other files left");
        Check(RetroAchievementsAccount.ReadAccount(game) is { User: "Player_1", Token: "AbCdEf0123456789" }, "read back");

        // The switch: [General] RetroAchievements, edited in place; nothing before the game made its config.
        Check(!RetroAchievementsAccount.ReadEnabled(game), "off without a config");
        try { RetroAchievementsAccount.WriteEnabled(game, true); Check(false, "no partial config.ini"); }
        catch (InvalidOperationException) { checks++; }
        Check(!File.Exists(config), "config.ini not created by the launcher");
        File.WriteAllText(config, "# the game's own file\r\n[General]\r\nAutosave = 0\r\n[Graphics]\r\nWidescreen = 1 # kept\r\n[KeyMap]\r\nSave = F5\r\n");
        RetroAchievementsAccount.WriteEnabled(game, true);
        var text = File.ReadAllText(config);
        Check(text == "# the game's own file\r\n[General]\r\nAutosave = 0\r\nRetroAchievements = 1\r\n[Graphics]\r\nWidescreen = 1 # kept\r\n[KeyMap]\r\nSave = F5\r\n",
              "RetroAchievements = 1 added under [General], every other line and CRLF kept");
        Check(RetroAchievementsAccount.ReadEnabled(game), "reads on");
        RetroAchievementsAccount.WriteEnabled(game, false);
        Check(File.ReadAllText(config) == text.Replace("RetroAchievements = 1", "RetroAchievements = 0"), "turned off in place");
        Check(!RetroAchievementsAccount.ReadEnabled(game), "reads off");
        File.WriteAllText(config, "[General]\nRetroAchievements = true\n");
        Check(RetroAchievementsAccount.ReadEnabled(game), "true counts as on, as in the game");

        // Sign out removes the token.
        RetroAchievementsAccount.DeleteAccount(game);
        Check(!File.Exists(token) && RetroAchievementsAccount.ReadAccount(game) == null, "sign out removes the token");
        RetroAchievementsAccount.DeleteAccount(game);   // twice is fine

        // Refusals: wrong password, odd replies, names that would break the token file, no network.
        var wrong = RetroAchievementsAccount.SignInAsync("Player_1", "nope", FakeServer.Json("{\"Success\":false,\"Error\":\"Invalid User/Password combination. Please try again\"}", HttpStatusCode.Unauthorized)).GetAwaiter().GetResult();
        Check(!wrong.Ok && wrong.Message.StartsWith("Invalid User/Password") && wrong.Token == "", "server's error shown");
        Check(!RetroAchievementsAccount.SignInAsync("Player_1", "x", FakeServer.Json("<html>busy</html>", HttpStatusCode.BadGateway)).GetAwaiter().GetResult().Ok, "non-JSON refused");
        Check(!RetroAchievementsAccount.SignInAsync("Player_1", "x", FakeServer.Json("[1,2]")).GetAwaiter().GetResult().Ok, "non-object refused");
        Check(!RetroAchievementsAccount.SignInAsync("Player_1", "x", FakeServer.Json("{\"Success\":true,\"User\":\"a b\",\"Token\":\"t\"}")).GetAwaiter().GetResult().Ok, "a name with a space refused");
        Check(!RetroAchievementsAccount.SignInAsync("Player_1", "x", FakeServer.Json("{\"Success\":true,\"User\":\"a\",\"Token\":\"t\\nx\"}")).GetAwaiter().GetResult().Ok, "a token with a newline refused");
        Check(!RetroAchievementsAccount.SignInAsync("Player_1", "x", FakeServer.Json("{\"Success\":true,\"User\":\"a\"}")).GetAwaiter().GetResult().Ok, "no token refused");
        var offline = new FakeServer((_, _) => throw new HttpRequestException("no route"));
        Check(RetroAchievementsAccount.SignInAsync("Player_1", "x", offline).GetAwaiter().GetResult() is { Ok: false } off && off.Message.Contains("Could not reach"), "offline: a plain message");
        var empty = FakeServer.Json("{}");
        Check(!RetroAchievementsAccount.SignInAsync(" ", "x", empty).GetAwaiter().GetResult().Ok && !RetroAchievementsAccount.SignInAsync("a", "", empty).GetAwaiter().GetResult().Ok && empty.Seen.Count == 0,
              "empty user or password: nothing sent");
        try { RetroAchievementsAccount.WriteAccount(game, "a\nb", "t"); Check(false, "unsafe name written"); } catch (ArgumentException) { checks++; }
        Check(!File.Exists(token), "nothing written for an unsafe name");
        File.WriteAllText(token, "only one line");
        Check(RetroAchievementsAccount.ReadAccount(game) == null, "a broken token file is not an account");
        Check(RetroAchievementsAccount.GameId == 945, "game 945 (USA ROM)");
        return checks;
    }
}
