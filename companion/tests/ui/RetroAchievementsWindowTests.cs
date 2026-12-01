using System.Net;
using System.Text;

/// <summary>
/// The RetroAchievements window, driven without ever showing it, against a fake network (never
/// retroachievements.org): sign in writes the token file and turns RetroAchievements on in
/// config.ini, the password box is emptied, the switch edits config.ini in place, a refused
/// sign-in keeps nothing, and Sign out removes the token. One PNG of the window in the scratch
/// folder for a layout look (laid out only with GAIA_UI_SHOW=1 on a hidden desktop).
/// </summary>
internal static class RetroAchievementsWindowTests
{
    private sealed class Fake : HttpMessageHandler
    {
        internal string Reply = "";
        internal readonly List<string> Bodies = new();
        protected override async Task<HttpResponseMessage> SendAsync(HttpRequestMessage request, CancellationToken cancel)
        {
            Bodies.Add(request.Content == null ? "" : await request.Content.ReadAsStringAsync(cancel));
            return new HttpResponseMessage(HttpStatusCode.OK) { Content = new StringContent(Reply, Encoding.UTF8, "application/json") };
        }
    }

    /// <summary>The window's await resumes on its own message loop: pump it, never block it.</summary>
    private static void Pump(Task task)
    {
        var clock = System.Diagnostics.Stopwatch.StartNew();
        while (!task.IsCompleted && clock.ElapsedMilliseconds < 20000) { Application.DoEvents(); Thread.Sleep(5); }
        if (!task.IsCompleted) throw new TimeoutException("sign-in did not finish");
        task.GetAwaiter().GetResult();
    }

    public static int Run(string scratch)
    {
        if (Directory.Exists(scratch) && Directory.EnumerateFileSystemEntries(scratch).Any()) throw new ArgumentException("Supply a fresh scratch folder.");
        var game = Path.Combine(scratch, "game"); Directory.CreateDirectory(game);
        File.WriteAllText(Path.Combine(game, "babel-recomp.exe"), "synthetic fixture - never executed");
        var config = Path.Combine(game, "config.ini");
        File.WriteAllText(config, "[General]\r\nAutosave = 0\r\n[Graphics]\r\nWidescreen = 1\r\n");
        var token = Path.Combine(game, "retroachievements.token");
        int checks = 0;
        void Check(bool yes, string name, object? detail = null) { if (!yes) throw new Exception(name + (detail == null ? "" : ": " + detail)); checks++; Console.WriteLine("ok  " + name); }
        var fake = new Fake();
        using (var form = new RetroAchievementsForm(game, fake)) {
            form.CreateControl();
            Check(form.AccountText == "Not signed in" && form.SignInShown && !form.UseEnabled && !form.UseChecked, "starts signed out, switch waits for a sign-in");
            fake.Reply = "{\"Success\":false,\"Error\":\"Invalid User/Password combination. Please try again\"}";
            form.Fill("Player_1", "wrong password");
            Pump(form.SignInAsync());
            Check(form.StatusText.StartsWith("Invalid User/Password") && !File.Exists(token) && form.PasswordText == "", "refused sign-in keeps nothing, password box emptied", form.StatusText);
            fake.Reply = "{\"Success\":true,\"User\":\"Player_1\",\"Token\":\"AbCdEf0123456789\"}";
            form.Fill("Player_1", "right password");
            Pump(form.SignInAsync());
            Check(fake.Bodies.Count == 2 && fake.Bodies[1].Contains("r=login2") && fake.Bodies[1].Contains("u=Player_1"), "login2 sent to the fake server");
            Check(File.ReadAllText(token) == "Player_1\nAbCdEf0123456789\n", "token file: user and token lines", File.ReadAllText(token));
            Check(!File.ReadAllText(token).Contains("right password") && !File.ReadAllText(config).Contains("right password"), "password never written");
            Check(File.ReadAllText(config) == "[General]\r\nAutosave = 0\r\nRetroAchievements = 1\r\n[Graphics]\r\nWidescreen = 1\r\n", "config.ini: RetroAchievements = 1 under [General], the rest kept", File.ReadAllText(config));
            Check(form.AccountText == "Signed in as Player_1" && !form.SignInShown && form.UseEnabled && form.UseChecked && form.PasswordText == "", "signed in, switch on", form.StatusText);
            form.ClientSize = new Size(760, 720);
            if (Environment.GetEnvironmentVariable("GAIA_UI_SHOW") == "1") { form.Show(); Application.DoEvents(); }
            using (var picture = new Bitmap(form.Width, form.Height)) { form.DrawToBitmap(picture, new Rectangle(Point.Empty, form.Size)); picture.Save(Path.Combine(scratch, "retroachievements.png")); }
            if (form.Visible) form.Hide();
            form.Toggle(false);
            Check(File.ReadAllText(config).Contains("RetroAchievements = 0") && !form.UseChecked, "switch off writes 0");
            form.Toggle(true);
            Check(File.ReadAllText(config).Contains("RetroAchievements = 1"), "switch on writes 1");
        }
        using (var form = new RetroAchievementsForm(game, fake)) {
            form.CreateControl();
            Check(form.AccountText == "Signed in as Player_1" && form.UseChecked, "reopened: still signed in and on");
            form.PressSignOut();
            Check(!File.Exists(token) && File.ReadAllText(config).Contains("RetroAchievements = 0") && form.AccountText == "Not signed in", "sign out removes the token and turns it off");
        }
        Console.WriteLine($"PASS {checks} RetroAchievements window checks (fake network; shown only with GAIA_UI_SHOW=1 on a hidden desktop)");
        return 0;
    }
}
