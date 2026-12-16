using System;
using System.Diagnostics;
using System.Drawing;
using System.IO;
using System.Linq;
using System.Reflection;
using System.Runtime.InteropServices;
using System.Text.RegularExpressions;
using System.Windows.Forms;
using Campaign6;

internal static class LauncherTests
{
    private static void Check(bool ok, string name)
    {
        if (!ok) throw new Exception("Failed: " + name);
    }

    private static void Reject<T>(Action run) where T : Exception
    {
        try { run(); }
        catch (T) { return; }
        throw new Exception("Expected " + typeof(T).Name);
    }

    // An invisible form with a simulated game, clipboard and browser.
    private static Launcher Open(string root, Func<string, string, Process> start, Action<string> copy, Action<string> page)
    {
        var ui = new Launcher(start, copy, page);
        ui.ShowInTaskbar = false;
        ui.Opacity = 0;
        ui.StartPosition = FormStartPosition.Manual;
        ui.Location = new Point(-10000, -10000);
        ui.Show();
        Application.DoEvents();
        ui.SetGame(root);
        return ui;
    }

    private static ComboBox Address(Launcher ui)
    {
        return ui.Controls.OfType<Panel>().SelectMany(p => p.Controls.OfType<ComboBox>())
            .Single(b => b.AccessibleName == "Host address");
    }

    private static Button Copy(Launcher ui)
    {
        return ui.Controls.OfType<Panel>().SelectMany(p => p.Controls.OfType<Button>()).Single(b => b.Text == "Copy invite");
    }

    // A successful launch locks the form until the game exits. Use a new form for each case.
    private static void CheckLaunchCopy(string root, Launcher.Mode mode, bool selected, bool busy)
    {
        string copied = null;
        using (var process = Process.GetCurrentProcess())
        using (var ui = Open(root, (folder, launch) => process, line => {
            if (busy) throw new ExternalException("Simulated busy clipboard");
            copied = line;
        }, page => { }))
        {
            ui.SelectMode(mode);
            var address = Address(ui);
            address.Items.Clear();
            address.Items.Add(new Game.Adapter("192.0.2.10", "Ethernet"));
            address.SelectedIndex = selected ? 0 : -1;
            var buttons = ui.Controls.OfType<Button>().ToList();
            buttons.Single(b => b.Text == (mode == Launcher.Mode.Lan ? "Host campaign" : "Host with password")).PerformClick();
            Check(buttons.All(b => !b.Enabled), "game started: " + mode);
            Check((copied != null) == (selected && !busy), "invite at launch only with an address and a free clipboard: " + mode);
            busy = false;
            address.SelectedIndex = 0;
            Copy(ui).PerformClick();
            Check(copied != null && copied.EndsWith("connect 192.0.2.10:27015") &&
                  copied.StartsWith("password ") == (mode == Launcher.Mode.Internet), "invite after launch: " + mode);
        }
    }

    private static void CheckForm(string root, bool preview)
    {
        string copied = null, started = null, opened = null;
        // The test folder has no engine files: the first launch fails as an unsupported build.
        Exception failure = null;
        try { Game.VerifyGame(root); }
        catch (InvalidOperationException error) { failure = error; }
        Check(failure != null, "unsupported test folder");
        using (var process = Process.GetCurrentProcess())
        using (var ui = Open(preview ? @"C:\Steam\steamapps\common\left 4 dead" : root, (folder, launch) => {
            started = launch;
            if (failure != null) throw failure;
            return process;
        }, line => copied = line, page => opened = page))
        {
            var buttons = ui.Controls.OfType<Button>().ToList();
            var address = Address(ui);
            var copy = Copy(ui);
            var status = ui.Controls.OfType<LinkLabel>().Single();
            foreach (Launcher.Mode mode in Enum.GetValues(typeof(Launcher.Mode)))
            {
                ui.SelectMode(mode);
                if (mode != Launcher.Mode.Join)
                {
                    address.Items.Clear();
                    address.Items.Add(new Game.Adapter("192.0.2.10", "Ethernet"));
                    address.SelectedIndex = 0;
                    Check(copy.Enabled == (mode == Launcher.Mode.Lan), "only LAN can copy before launch");
                }
                if (preview)
                {
                    // An Internet host normally types a public address.
                    if (mode == Launcher.Mode.Internet) address.Text = "203.0.113.25";
                    Application.DoEvents();
                    using (var image = new Bitmap(ui.Width, ui.Height))
                    {
                        ui.DrawToBitmap(image, new Rectangle(0, 0, image.Width, image.Height));
                        string name = mode == Launcher.Mode.Join ? "join" : mode == Launcher.Mode.Lan ? "host" : "internet";
                        image.Save(Path.Combine(AppDomain.CurrentDomain.BaseDirectory, name + ".png"));
                    }
                }
                if (mode == Launcher.Mode.Lan)
                {
                    copy.PerformClick();
                    Check(copied == "connect 192.0.2.10:27015", "LAN copy");
                }
            }
            ui.SetGame(root);
            Check(status.Links.Count == 0, "no link in a regular message");
            var play = buttons.Single(b => b.Text == "Host with password");
            address.SelectAll();
            address.SelectedText = "192.0.2.10; quit";
            play.PerformClick();
            Check(started == null, "reject invalid address before launch");
            address.SelectedIndex = 0;
            Check(address.Text == address.Items[0].ToString(), "reselect an adapter after editing");
            copied = null;
            play.PerformClick();
            Check(started != null && !copy.Enabled && copied == null, "no invite after failure");
            Check(status.Links.Count == 1 && status.Text.Substring(status.Links[0].Start, status.Links[0].Length) == Game.UpdateHint,
                "update link on an unsupported build");
            typeof(LinkLabel).GetMethod("OnLinkClicked", BindingFlags.Instance | BindingFlags.NonPublic)
                .Invoke(status, new object[] { new LinkLabelLinkClickedEventArgs(status.Links[0]) });
            Check(opened == Game.Releases, "the link opens the release page");
            string failed = started;
            failure = null;
            play.PerformClick();
            Check(copy.Enabled && started != failed && buttons.All(b => !b.Enabled), "lock mode on success");
            Check(status.Links.Count == 0, "no link after a successful launch");
            Check(copied != null && Game.Join(copied).EndsWith(" +connect 192.0.2.10:27015"), "copy the invite at launch");
            string original = copied;
            copied = null;
            copy.PerformClick();
            Check(copied == original, "copy again without rotating code");
            address.SelectAll();
            address.SelectedText = "192.0.2.12:27100";
            copy.PerformClick();
            Check(copied == original.Replace("192.0.2.10:27015", address.Text), "change destination without rotating code");
            Check(started.Contains(" +sv_password " + copied.Split(' ', ';')[1] + " "), "copied code matches host");
            copied = null;
            address.SelectAll();
            address.SelectedText = "192.0.2.1 +exec other";
            copy.PerformClick();
            Check(copied == null, "reject command in edited address");
            address.Text = "";
            Check(!copy.Enabled, "empty address");
        }
    }

    [STAThread]
    public static int Main(string[] args)
    {
        try { Run(args); return 0; }
        catch (Exception error)
        {
            Console.Error.WriteLine(error);
            return 1;
        }
    }

    private static void Run(string[] args)
    {
        Application.EnableVisualStyles();
        string dll = args[0];
        Check(Game.Hash(dll) == Pins.Plugin && Pins.Steam.Count == 5, "build pins");
        Check(Game.Join("").Contains(" -console "), "console mode");
        Check(Game.Join("192.0.2.1").EndsWith(" +connect 192.0.2.1:27015"), "default port");
        Check(Game.Join("connect 127.0.0.2:27179").Contains("-ip 127.0.0.3 -port 27015"), "local SRCDS");
        var split = new Regex(@"(?:^|\s)[+-](?:ss_|splitscreen)", RegexOptions.IgnoreCase);
        Check(!split.IsMatch(Game.Join("")) && !split.IsMatch(Game.Join("connect 127.0.0.2:27179")),
              "console and local joins stay single-screen");
        foreach (int length in new[] { 16, 20 })
        {
            string key = new string('b', length);
            string launch = Game.Join("password " + key + "; connect 192.0.2.10:27015");
            Check(launch.EndsWith(" +password " + key + " +connect 192.0.2.10:27015"), "invite");
            Check(launch.Contains("-insecure") && launch.Contains("-c6hudonly") && !launch.Contains("-c6players"), "guest");
            Check(!split.IsMatch(launch), "invite joins stay single-screen");
            Check(!launch.Contains("+sv_") && !launch.Contains("+motd_enabled") &&
                  !launch.Contains("+net_"), "no host settings on guest launches");
        }
        foreach (string input in new[] { "connect", "10.0.0.1; quit", "connect 10.0.0.1:0",
            "connect 10.0.0.1:65536", "10.0.0.1 +exec other", "999.0.0.1", "192.0.2.1\nquit",
            "password bad; connect 10.0.0.1", "password 0000000000000000; exec x", "01.2.3.4" })
            Reject<FormatException>(() => Game.Join(input));
        foreach (int count in new[] { 5, 6 })
            for (int i = 0; i < Game.Campaigns.Length; i++)
            {
                var lan = new Game.HostSession(i, count, false);
                string launch = lan.Arguments;
                Check(launch.Contains("-c6players " + count) && launch.Contains("+sv_lan 1") && !launch.Contains("password") &&
                      launch.Contains("+map l4d_") && !launch.Contains("-c6hudonly"), "LAN");
                Check(launch.Contains("+sv_gametypes coop") && launch.Contains("+sv_allow_lobby_connect_only 0") &&
                      launch.Contains("+net_splitpacket_maxrate 30000") && !launch.Contains("+sv_voiceenable"),
                      "private host profile without archived voice overrides");
                var online = new Game.HostSession(i, count, true);
                Check(!split.IsMatch(launch) && !split.IsMatch(online.Arguments), "hosts stay single-screen");
                string line = online.Invite("192.0.2.10");
                var key = Regex.Match(line, @"\Apassword ([0-9a-f]{16}); connect 192\.0\.2\.10:27015\z");
                Check(key.Success && online.Arguments == launch.Replace("+sv_lan 1", "+sv_lan 0 +sv_password " + key.Groups[1].Value),
                    "same campaign and profile, password before map");
                Check(Game.Join(line).EndsWith(" +password " + key.Groups[1].Value + " +connect 192.0.2.10:27015"),
                    "private invite round trip");
                Check(line != new Game.HostSession(i, count, true).Invite("192.0.2.10"), "new code per launch");
            }
        Reject<ArgumentException>(() => new Game.HostSession(0, 7, false));
        Reject<ArgumentException>(() => new Game.HostSession(-1, 6, true));
        foreach (string input in new[] { "", "host", "::1", "127.0.0.2", "0.0.0.0", "255.255.255.255",
            "192.0.2.1:0", "01.2.3.4", "connect 192.0.2.1", "10.0.0.1:65536", "10.0.0.1\nquit" })
            Reject<FormatException>(() => Game.HostSession.Connect(input));

        string temp = Path.Combine(Path.GetTempPath(), "Campaign6-" + Guid.NewGuid().ToString("N"));
        try
        {
            string steam = Path.Combine(temp, "steam");
            string library = Path.Combine(temp, "Library with spaces");
            string root = Path.Combine(library, @"steamapps\common\left 4 dead");
            Directory.CreateDirectory(Path.Combine(steam, "steamapps"));
            Directory.CreateDirectory(Path.Combine(root, "left4dead"));
            File.WriteAllText(Path.Combine(steam, @"steamapps\libraryfolders.vdf"),
                "\t\"path\"\t\"" + library.Replace(@"\", @"\\") + "\"");
            File.WriteAllText(Path.Combine(library, @"steamapps\appmanifest_500.acf"), "\"installdir\" \"left 4 dead\"");
            File.WriteAllText(Path.Combine(root, "left4dead.exe"), "");
            File.WriteAllText(Path.Combine(root, @"left4dead\steam.inf"), "appID=500\n");
            Check(Game.FindGame(steam) == root, "Steam library detection");
            CheckForm(root, args.Contains("--preview"));
            CheckLaunchCopy(root, Launcher.Mode.Lan, true, false);
            CheckLaunchCopy(root, Launcher.Mode.Lan, true, true);
            CheckLaunchCopy(root, Launcher.Mode.Internet, false, false);
            Reject<InvalidOperationException>(() => Game.VerifyGame(root));
            string target = Game.Target(root);
            string stock = Path.Combine(root, @"left4dead\addons\campaign6.dll");
            Game.Install(root, dll);
            File.WriteAllText(stock, "other build");
            Game.Install(root, dll);
            Game.Remove(root);
            Check(!File.Exists(target) && File.ReadAllText(stock) == "other build", "isolated cleanup");
            Reject<InvalidOperationException>(() => Game.Install(root, stock));
            File.WriteAllText(target, "unknown");
            Reject<IOException>(() => Game.Install(root, dll));
            Reject<IOException>(() => Game.Remove(root));
            Check(File.ReadAllText(target) == "unknown", "unknown file protected");
        }
        finally { if (Directory.Exists(temp)) Directory.Delete(temp, true); }

        if (args.Contains("--steam-check"))
        {
            Game.VerifyGame(Game.FindSteamGame());
            Console.WriteLine("Installed L4D1 verified.");
        }
        Console.WriteLine("Launcher tests passed.");
    }
}
