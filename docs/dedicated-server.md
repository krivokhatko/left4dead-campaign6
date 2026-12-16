# Dedicated servers

[Documentation](README.md) · [Player guide](playing.md) · [Troubleshooting](troubleshooting.md) · [Build from source](building.md)

**A dedicated server does not take a player slot.** Choose five or six survivors
on either platform, or three on Linux. Your slot is included in that number.
Leaving the game doesn't normally stop the server. On the
last disconnect, L4D1 can hibernate and reset the campaign; this is not a
persistent save.

Most groups do not need this page. To play and host on one PC, use
**Campaign6.exe** and the [player guide](playing.md#host-a-game-from-your-pc).

## Choose a server

| Server | Package | Start | Join |
| --- | --- | --- | --- |
| [Windows dedicated server (SRCDS)](#windows-dedicated-server) | Source | **eng/Start Dedicated Server.cmd** | Paste `connect 127.0.0.2:27015` into **Campaign6.exe** for same-PC play, or use the LAN instructions |
| [Linux dedicated server](#linux-dedicated-server) | Linux plugin | Load `campaign6_server.so` in SRCDS | Connect to the Linux host from **Campaign6.exe** |

The team size is not a minimum headcount. Bots fill the open slots.
Players connect directly, without a Steam lobby. They use **Campaign6.exe** from the
[player ZIP](playing.md#before-you-start) for the expanded HUD, or stock L4D1
for the original UI.

These servers use `-insecure`, not VAC-secured matchmaking. Use them only with
trusted friends. No local Windows firewall, router, antivirus or Steam startup
settings are changed. Normal Steam game launches are unchanged.

## Windows dedicated server

The [source release](https://github.com/krivokhatko/left4dead-campaign6/releases/latest)
includes the Windows dedicated server tools, Linux build scripts and the
shared host profile. Run the commands below from the project root. If you
downloaded a release, follow the guide inside that ZIP so the paths match
your version.

### Install the Windows dedicated server

Use PowerShell in the extracted project with VS 2022 x86 C++ tools and the
Windows SDK installed. Run setup once or to explicitly update the server:

```powershell
.\eng\Dedicated.ps1 -Action Setup
.\eng\Dedicated.ps1 -Action Check
```

Setup builds the plugins and validates the Valve signature of SteamCMD, then
requests app **222840** anonymously. It downloads several GB of official game
files into `build\dedicated`, separate from app 500. SteamCMD lives in
`build\steamcmd`. Neither is in Git. A server-only PC doesn't need to run the
desktop Steam game. To play on the same PC, use **Campaign6.exe** from the
[player ZIP](playing.md#before-you-start).
For local source changes, use `.\eng\build.cmd` and
`.\eng\Dedicated.ps1 -Action Install` without downloading the game again.

`.\eng\Dedicated.ps1 -Action Uninstall` removes the verified server plugin and its
two welcome files, not Valve's installation or the client plugin.

### Start and join

1. Open **eng/Start Dedicated Server.cmd** and choose the campaign, player count
   and network. Defaults: No Mercy, six players, **this PC only**.
2. Wait for the map to load in the server console. Enter `status` there to
   check **Windows Dedicated** and **5 max** or **6 max**. An empty server can
   hibernate. Extra survivors appear once the first human is playing.
3. **This PC only:** with Steam signed in, open **Campaign6.exe**, paste
   `connect 127.0.0.2:27015` and click **Join campaign**. The launcher
   connects directly and loads the HUD. The server binds `127.0.0.2` and
   the client binds `127.0.0.3`. Both are local-only. Don't substitute
   `127.0.0.1`: this game can route it back inside the client process.
4. **LAN instead:** choose the LAN option on a trusted network. Paste the
   listed shared-network address, e.g. `connect 192.168.1.25:27015`, into
   **Campaign6.exe**, even on the server PC. Friends can also use a stock
   game console, without the expanded UI. The LAN option is not password
   protected. Neither mode advertises to matchmaking.
5. **Stop gracefully:** while people are connected, enter `sv_shutdown` in
   the **server** console, then have everyone leave. Or have everyone leave
   first and use `quit` once `status` reports zero humans. Do not force
   `quit` mid-session: the engine can tear down the current map before the
   final disconnect. To change chapters instead, use e.g.
   `changelevel l4d_hospital02_subway`.

The automatic welcome screen is off. The optional panels still use local
files, not external web pages. Valve's `host.txt` and `motd.txt` are not replaced.

Examples:

```powershell
# Start a five-player loopback game on a custom port.
# To join on the same PC, paste into Campaign6.exe: connect 127.0.0.2:27179
.\eng\Dedicated.ps1 -Players 5 -Port 27179 -Map l4d_hospital02_subway
# Alternative: six players on a trusted LAN
.\eng\Dedicated.ps1 -Players 6 -Network LAN
```

Add `-Preview` to inspect launch arguments. These scripts use the Windows server DLL.

## Linux dedicated server

For an existing Linux i386 SRCDS installation (Steam app **222840**), use
[`campaign6_server.so`](https://github.com/krivokhatko/left4dead-campaign6/releases/latest/download/campaign6_server.so)
from a [verified release](../SECURITY.md#verify-a-release) or a
[local build](building.md#build-the-linux-plugin). The Windows DLLs are not used.

1. Stop SRCDS. From the server root, run `sha256sum -c /path/to/Campaign6/server/valve.sha256`
   with the [checksum list](../server/valve.sha256) from the matching source tree.
   Stop if any check fails.
2. Put the plugin in `left4dead/addons/`. Copy [`campaign6.cfg`](../server/campaign6.cfg)
   to `left4dead/cfg/` and add `exec campaign6.cfg` to your server configuration.
   Keep your network settings and any private password separate from the shared profile.
3. For a trusted LAN, add these arguments to your usual SRCDS launch command:

   ```text
   -insecure -nomaster -campaign6 -c6players 6 +sv_lan 1 +mp_gamemode coop +plugin_load left4dead/addons/campaign6_server +map l4d_hospital01_apartment
   ```

   Choose `-c6players 5` for five survivors or `-c6players 3` for a trio (Linux
   v1.7.0 or later). A trio uses the stock HUD and bots cover vacancies, but there
   is no fourth survivor when three people play. Load the plugin **before** the map.
   Check [the host console](#in-the-host-console) and connect to the server's LAN
   address from the Windows launcher. The LAN example does not set a password.

## Host settings

The [host profile](../server/campaign6.cfg) applies to both Windows launcher host modes
and the PowerShell hosts. It is not a client autoexec.
The portable launcher embeds the options when built; the source scripts read
the file at launch. No profile is installed in a player's Steam folder.
The standalone plugin files alone do not load it.

| Goal | Host settings | Effect |
|---|---|---|
| Join directly | `sv_gametypes coop`, `sv_allow_lobby_connect_only 0` | Offer Campaign only and accept direct invites without a lobby. |
| Get into the map | `motd_enabled 0` | Skip the automatic message of the day. The separate game password prompt still needs **OK**. |
| Talk to friends | `sv_alltalk 1` | Keep the group together on voice, including spectators. Dedicated hosts also enable voice. Player mute and microphone preferences stay local. |
| Handle older client presets | `sv_minrate 20000`, `sv_maxrate 0`, `sv_mincmdrate 30` | Raise the bandwidth floor from 5,000 to 20,000 bytes/s and request at least 30 commands/s without adding a server bandwidth cap. |
| Send larger updates | `net_splitpacket_maxrate 30000` | Allow up to 30,000 bytes/s for queued fragments instead of 15,000. This is a ceiling, not a constant transfer rate. |
| Keep stock rules | `sv_cheats 0`, `sv_consistency 1` | Keep cheats off and critical-file checks on. These checks are not VAC. |

These defaults target a small private group on broadband. They don't change
simulation timing, force client interpolation, or reduce the distance to the
server. For an Internet game, choose a host close to the group. To diagnose
stutter, try `net_graph 1` in the game console during a busy scene and
`net_graph 0` to hide it. Check for packet loss and choke as well as ping.

Keep one person connected if you need to hold a chapter. The server can
hibernate and reset the map when everyone disconnects. A working invite
doesn't guarantee the same checkpoint.

The [LinuxGSM L4D1 configuration](https://raw.githubusercontent.com/GameServerManagers/Game-Server-Configs/main/l4d/server.cfg)
and [Steam Community L4D1 dedicated guide](https://steamcommunity.com/sharedfiles/filedetails/?id=2614723230)
are useful references for voice, direct connections and mode selection.
The rate values above are Campaign6 choices, not Valve defaults. The
[integration tests](testing.md) check effective settings against
the supported game builds, not a generic Source or L4D2 command list.

## In the host console

These checks apply to a dedicated server console and to the game console of
a host who plays.

- `plugin_print` should list Campaign6. `status` should report **5 max** or **6 max**
  (also **3 max** on Linux), unreserved, and the port. Use `-c6players` to select
  the size, not `sv_visiblemaxplayers`: Campaign6 keeps the advertised limit in
  sync with the team. While the plugin is active, it also keeps
  `sv_allow_lobby_connect_only` at zero for direct invites, even if a later
  config asks for a lobby. The game's bot count in the header can be zero even when individual bot
  entries are listed. Look for the `[Campaign6]` roster lines instead.
- New arrivals may briefly spectate before taking over a bot. If necessary, enter
  `jointeam 2`, then `spec_next` from the guest console to complete a pending takeover.
  This does not revive dead survivors.
- Use the usual chapter progression, or e.g. `changelevel l4d_hospital02_subway`.

## More

- [Player guide: join and host with Campaign6.exe](playing.md)
- [Build from source, install and remove](building.md)
- [How it works and version pins](how-it-works.md)
- [Compatibility and tests](testing.md)
- [Troubleshooting](troubleshooting.md)
