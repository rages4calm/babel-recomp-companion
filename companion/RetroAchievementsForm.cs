/// <summary>
/// The launcher's RetroAchievements window: sign in (the password goes to retroachievements.org
/// once and is never kept), the "Use RetroAchievements" switch the game reads from config.ini,
/// sign out, a link to create an account, and how it works.
/// </summary>
internal sealed class RetroAchievementsForm : Form
{
    private readonly string gameDirectory;
    private readonly HttpMessageHandler? handler;   // tests: a fake network
    private readonly Label who = new();
    private readonly TextBox user = new(), password = new();
    private readonly CheckBox use = new();
    private readonly Button signIn, signOut, create;
    private readonly TableLayoutPanel signInRows, layout;
    private readonly TextBox status = new();
    private bool syncing, busy, signedIn;
    private static readonly Color Background = ColorTranslator.FromHtml("#101A23");
    private static readonly Color Surface = ColorTranslator.FromHtml("#1B2B37");
    private static readonly Color Accent = ColorTranslator.FromHtml("#D7B46A");
    private static readonly Color TextColor = ColorTranslator.FromHtml("#F2EBDD");
    private static readonly Color Muted = ColorTranslator.FromHtml("#A7B5BD");

    internal const string HowItWorks =
        "Illusion of Gaia has an official achievement set on retroachievements.org. Sign in here and play: the game " +
        "loads the set and shows each unlock as it happens.\r\n\r\n" +
        "Casual mode only. RetroAchievements does not accept Hardcore from PC ports like this one, because they offer " +
        "save states, rewind and cheats.\r\n\r\n" +
        "These turn it off for the session: cheats (including All 50 Red Jewels and room-clear rewards above 1x), a " +
        "Randomizer seed, New Game+, Apocalypse Gaia and the Spanish, French or German text from an Illusion of Time ROM.\r\n\r\n" +
        "Unlocks need an internet connection. If it drops for a moment, the game keeps trying while you play.\r\n\r\n" +
        "The old built-in achievements were removed. Their progress files were left in UserData\\Achievements but are no longer read.";

    internal RetroAchievementsForm(string gameDirectory, HttpMessageHandler? handler = null)
    {
        this.gameDirectory = Path.GetFullPath(gameDirectory);
        this.handler = handler;
        Text = "Illusion of Gaia · RetroAchievements"; BackColor = Background; ForeColor = TextColor;
        Font = new Font("Segoe UI", 11); AutoScaleMode = AutoScaleMode.Dpi;
        ClientSize = new Size(760, 720); MinimumSize = new Size(700, 640); StartPosition = FormStartPosition.CenterParent;
        layout = new TableLayoutPanel { Dock = DockStyle.Fill, ColumnCount = 1, RowCount = 7, Padding = new Padding(28, 20, 28, 20) };
        layout.ColumnStyles.Add(new ColumnStyle(SizeType.Percent, 100));
        layout.RowStyles.Add(new RowStyle(SizeType.Absolute, 46));   // title
        layout.RowStyles.Add(new RowStyle(SizeType.Absolute, 34));   // who
        layout.RowStyles.Add(new RowStyle(SizeType.Absolute, 104));  // user + password
        layout.RowStyles.Add(new RowStyle(SizeType.Absolute, 60));   // buttons
        layout.RowStyles.Add(new RowStyle(SizeType.Absolute, 44));   // use
        layout.RowStyles.Add(new RowStyle(SizeType.Percent, 100));   // how it works
        layout.RowStyles.Add(new RowStyle(SizeType.Absolute, 52));   // status
        Controls.Add(layout);
        layout.Controls.Add(Label("RetroAchievements", 22, Accent, FontStyle.Bold), 0, 0);
        who.Font = new Font("Segoe UI", 12, FontStyle.Bold); who.ForeColor = TextColor; who.Dock = DockStyle.Fill; who.UseMnemonic = false;
        who.AccessibleName = "RetroAchievements account"; layout.Controls.Add(who, 0, 1);

        signInRows = new TableLayoutPanel { Dock = DockStyle.Fill, ColumnCount = 2, RowCount = 2, Margin = Padding.Empty };
        signInRows.ColumnStyles.Add(new ColumnStyle(SizeType.Absolute, 130)); signInRows.ColumnStyles.Add(new ColumnStyle(SizeType.Percent, 100));
        signInRows.RowStyles.Add(new RowStyle(SizeType.Absolute, 50)); signInRows.RowStyles.Add(new RowStyle(SizeType.Absolute, 50));
        Field(user, "RetroAchievements user name", false); Field(password, "RetroAchievements password", true);
        signInRows.Controls.Add(Label("User name", 11, TextColor), 0, 0); signInRows.Controls.Add(user, 1, 0);
        signInRows.Controls.Add(Label("Password", 11, TextColor), 0, 1); signInRows.Controls.Add(password, 1, 1);
        password.KeyDown += (_, e) => { if (e.KeyCode == Keys.Enter) { e.Handled = e.SuppressKeyPress = true; _ = SignInAsync(); } };
        layout.Controls.Add(signInRows, 0, 2);

        var buttons = new FlowLayoutPanel { Dock = DockStyle.Fill, FlowDirection = FlowDirection.LeftToRight, WrapContents = false, Margin = Padding.Empty };
        signIn = Button("Sign in", () => _ = SignInAsync(), 130, true);
        signOut = Button("Sign out", SignOut, 130);
        create = Button("Create an account", OpenCreateAccount, 200);
        var close = Button("Close", Close, 100);
        buttons.Controls.AddRange(new Control[] { signIn, signOut, create, close });
        layout.Controls.Add(buttons, 0, 3);

        use.Text = "Use RetroAchievements"; use.AutoSize = true; use.ForeColor = TextColor; use.Name = "ra.enabled";
        use.AccessibleName = "Use RetroAchievements"; use.Margin = new Padding(2, 10, 0, 0);
        use.CheckedChanged += (_, _) => { if (!syncing) SetEnabled(use.Checked); };
        layout.Controls.Add(use, 0, 4);

        var how = new TextBox { Text = "How it works\r\n\r\n" + HowItWorks, ReadOnly = true, Multiline = true, BorderStyle = BorderStyle.None,
            ScrollBars = ScrollBars.Vertical, Dock = DockStyle.Fill, BackColor = Background, ForeColor = Muted, Font = new Font("Segoe UI", 10),
            AccessibleName = "How RetroAchievements works", Margin = new Padding(0, 8, 0, 8), TabStop = false };
        layout.Controls.Add(how, 0, 5);
        status.ReadOnly = true; status.Multiline = true; status.Dock = DockStyle.Fill; status.BorderStyle = BorderStyle.None;
        status.BackColor = Background; status.ForeColor = Muted; status.AccessibleName = "RetroAchievements status"; status.TabStop = false;
        layout.Controls.Add(status, 0, 6);
        ShowState(null);
    }

    private void Field(TextBox box, string name, bool secret)
    {
        box.AccessibleName = name; box.Name = secret ? "ra.password" : "ra.user"; box.UseSystemPasswordChar = secret;
        box.MaxLength = secret ? 256 : 63; box.BackColor = Surface; box.ForeColor = TextColor; box.BorderStyle = BorderStyle.FixedSingle;
        box.Dock = DockStyle.Fill; box.Margin = new Padding(0, 8, 0, 8);
    }

    /// <summary>Shows what is on disk: the stored account and the config switch.</summary>
    private void ShowState(string? message, bool error = false)
    {
        var account = RetroAchievementsAccount.ReadAccount(gameDirectory);
        bool enabled = false; string? problem = null;
        try { enabled = RetroAchievementsAccount.ReadEnabled(gameDirectory); }
        catch (Exception ex) when (ex is IOException or InvalidDataException or UnauthorizedAccessException) { problem = ex.Message; }
        syncing = true; signedIn = account != null;
        who.Text = account == null ? "Not signed in" : "Signed in as " + account.User;
        signInRows.Visible = account == null; layout.RowStyles[2].Height = account == null ? 104 : 0;   /* signed in: no gap where the fields were */ signIn.Visible = account == null; signOut.Visible = account != null;
        signIn.Enabled = user.Enabled = password.Enabled = !busy;
        use.Checked = enabled; use.Enabled = account != null && problem == null && !busy;
        syncing = false;
        Report(message ?? problem ?? (account == null
            ? "Sign in with your retroachievements.org account. Your password is sent once to get a sign-in token and is never saved."
            : enabled ? "On. Achievements load the next time the game starts." : "Off. Turn on Use RetroAchievements to earn achievements."), error || (message == null && problem != null));
    }

    private void Report(string text, bool error = false) { status.Text = text; status.ForeColor = error ? Color.FromArgb(255, 166, 162) : Muted; }

    /// <summary>Signs in, keeps only the token, and turns RetroAchievements on. Test entry point.</summary>
    internal async Task SignInAsync()
    {
        if (busy) return;
        busy = true; ShowState("Signing in to RetroAchievements...");
        RetroAchievementsAccount.Result result;
        try { result = await RetroAchievementsAccount.SignInAsync(user.Text, password.Text, handler); }
        finally { password.Text = ""; busy = false; }   // the password is not kept, not even in the box
        if (!result.Ok) { ShowState(result.Message, true); return; }
        try {
            RetroAchievementsAccount.WriteAccount(gameDirectory, result.User, result.Token);
            string note = "";
            try { RetroAchievementsAccount.WriteEnabled(gameDirectory, true); }
            catch (Exception ex) when (ex is InvalidOperationException or IOException or InvalidDataException or UnauthorizedAccessException) { note = " " + ex.Message; }
            user.Text = "";
            ShowState(result.Message + (note.Length == 0 ? " RetroAchievements is on for the next game start." : note), note.Length != 0);
        } catch (Exception ex) when (ex is IOException or UnauthorizedAccessException or ArgumentException) {
            ShowState("Signed in, but the sign-in could not be saved beside the game: " + ex.Message, true);
        }
    }

    private void SetEnabled(bool on)
    {
        try { RetroAchievementsAccount.WriteEnabled(gameDirectory, on); ShowState(null); }
        catch (Exception ex) when (ex is InvalidOperationException or IOException or InvalidDataException or UnauthorizedAccessException or Companion.Launcher.Core.SettingsConflictException) {
            ShowState(ex.Message, true);
        }
    }

    private void SignOut()
    {
        try {
            RetroAchievementsAccount.DeleteAccount(gameDirectory);
            try { RetroAchievementsAccount.WriteEnabled(gameDirectory, false); } catch (InvalidOperationException) { }
            ShowState("Signed out. The sign-in token was removed from this computer.");
        } catch (Exception ex) when (ex is IOException or InvalidDataException or UnauthorizedAccessException) { ShowState(ex.Message, true); }
    }

    private void OpenCreateAccount()
    {
        try { System.Diagnostics.Process.Start(new System.Diagnostics.ProcessStartInfo(RetroAchievementsAccount.CreateAccountUrl) { UseShellExecute = true }); }
        catch (Exception ex) when (ex is System.ComponentModel.Win32Exception or InvalidOperationException) { Report("Open " + RetroAchievementsAccount.CreateAccountUrl + " in your browser.", true); }
    }

    // Window tests (tests/ui --retroachievements) drive the form without showing it.
    internal string StatusText => status.Text;
    internal string AccountText => who.Text;
    internal bool UseChecked => use.Checked;
    internal bool UseEnabled => use.Enabled;
    internal bool SignInShown => !signedIn;   // Visible is false until the window is shown
    internal string PasswordText => password.Text;
    internal void Fill(string name, string secret) { user.Text = name; password.Text = secret; }
    internal void Toggle(bool on) => use.Checked = on;
    internal void PressSignOut() => SignOut();

    private static Label Label(string text, float size, Color color, FontStyle style = FontStyle.Regular) =>
        new() { Text = text, Font = new Font("Segoe UI", size, style), ForeColor = color, Dock = DockStyle.Fill, UseMnemonic = false, Margin = Padding.Empty, TextAlign = ContentAlignment.MiddleLeft };
    private static Button Button(string text, Action action, int width, bool primary = false)
    {
        var button = new Button { Text = text, Width = width, Height = 42, FlatStyle = FlatStyle.Flat, BackColor = primary ? Accent : Surface,
            ForeColor = primary ? Background : TextColor, Font = new Font("Segoe UI", 10, FontStyle.Bold), Margin = new Padding(0, 8, 10, 0), UseMnemonic = false,
            AccessibleName = text };
        button.FlatAppearance.BorderColor = primary ? Accent : Color.FromArgb(64, 81, 92); button.Click += (_, _) => action(); return button;
    }
}
