# Hosting guide

[Documentation](README.md) · [Quick start](../README.md#quick-start) · [Troubleshooting](troubleshooting.md)

## Choose a mode

| Mode | Package | Start | Join |
| --- | --- | --- | --- |
| [Trusted LAN](#listen-server-host-and-join) | Player ZIP | **Campaign6.exe → Host on LAN** | Paste the LAN invite into **Campaign6.exe** |
| [Password-protected Internet or routed VPN](#listen-server-host-and-join) | Player ZIP | **Campaign6.exe → Host via Internet / VPN** | Paste the full private invite into **Campaign6.exe** |
| [Separate Windows dedicated server (SRCDS)](#dedicated-server) | Source | **eng/Start Dedicated Server.cmd** | Paste `connect 127.0.0.2:27015` into **Campaign6.exe** for same-PC play, or use the LAN instructions |
| [Linux dedicated server](#linux-dedicated-server) | Linux plugin | Load `campaign6_server.so` in SRCDS | Connect to the Linux host from **Campaign6.exe** |
| Guest on another computer | Player ZIP or none | No server needed | **Campaign6.exe** for the expanded HUD, or stock L4D1 for the original UI |

Five or six is the team size, not a minimum headcount. Bots fill the open slots.
All modes use direct connect, not a Steam lobby. The launchers use the same
[private Campaign settings](#private-campaign-settings).

## Portable player

For a Windows player, [download Campaign6-Windows.zip](https://github.com/krivokhatko/left4dead-campaign6/releases/latest/download/Campaign6-Windows.zip).
Extract the entire ZIP and open **Campaign6.exe**. The launcher finds Steam
libraries automatically. Use **Browse** to choose `left4dead.exe` if needed.

- **Join a game:** paste a Campaign6 invite, `connect 192.0.2.10:27015`, or
  an IPv4 address and port. A missing port defaults to 27015. For other
  formats, open the game console by leaving the input blank.
- **Host on LAN:** choose the map campaign and team size. Select the address
  shared with your friends and click **Copy invite**. This mode has no password.
- **Host via Internet / VPN:** start a game with a new password. Choose the
  reachable address and [copy the private invite](#listen-server-host-and-join).
- **Exit:** the launcher minimizes during play. When the game exits normally,
  it checks and removes its own copy of the plugin from `left4dead\addons`.
  It does not replace a separately installed `campaign6.dll`. After an
  interruption, opening and exiting the same release completes cleanup.

## Source package

The [source release](https://github.com/krivokhatko/left4dead-campaign6/releases/latest)
includes the Windows dedicated server tools, Linux build scripts and the
shared host profile. Run the commands below from the project root. If you
downloaded a release, follow the guide inside that ZIP so the paths match
your version.
To join or host while playing, use **Campaign6.exe** from the [player ZIP](#portable-player).

These launchers use `-insecure`, not VAC-secured matchmaking. Use them only with
trusted friends. No local Windows firewall, router, antivirus or Steam startup
settings are changed. Normal Steam game launches are unchanged.

## Private Campaign settings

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

## Dedicated server

**The server does not take a player slot.** Five or six people can play,
including you, and leaving the game doesn't normally stop the server. On the
last disconnect, L4D1 can hibernate and reset the campaign; this is not a
persistent save.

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
[player ZIP](#portable-player).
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

### Linux dedicated server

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

   Choose `-c6players 5` for a smaller team. Load the plugin **before** the map.
   Check [the host console](#in-the-host-console) and connect to the server's LAN
   address from the Windows launcher. The LAN example does not set a password.

## Listen server: host and join

**You play and host on one PC.** You count as a survivor, and closing your game
ends the session for everyone. The [player ZIP](#portable-player) is all you need.

1. Start Steam, sign in and close Left 4 Dead. Open **Campaign6.exe**.
2. Choose **Host on LAN** or **Host via Internet / VPN**. Pick a campaign
   and a team size. Select **Host campaign** or **Host with password**.
3. Wait for the map and the extra survivors. Open the launcher from the
   taskbar and choose the address your friends can reach:

   | Network | Address to use |
   | --- | --- |
   | Trusted LAN, no password | Pick the Ethernet or Wi-Fi adapter on the shared network. |
   | Routed VPN, password | Pick your VPN adapter, not your home Wi-Fi address. Everyone needs to be on the VPN. |
   | Internet, password | Type your reachable public IPv4 address. If an existing port mapping uses a different external port, include it, e.g. `192.0.2.10:27100`. |

4. Click **Copy invite** and send the entire line privately. For Internet / VPN
   it includes the game password. You can correct the address and copy again
   without restarting or changing the password.
5. **Guests:** paste the line in **Campaign6.exe → Join a game** and select
   **Join campaign**. Click **OK** if the game shows a pre-filled password.
   Alternatively, enable the stock game's developer console under **Options →
   Keyboard/Mouse** and paste the line there. The stock UI can omit teammates.

| Trusted LAN | Password-protected host |
| --- | --- |
| <img src="media/launcher-host.png" alt="Host on LAN with an Ethernet adapter selected"> | <img src="media/launcher-internet.png" alt="Host via Internet / VPN with a VPN adapter selected"> |

The game listens on **UDP 27015**. The address and optional external port
change the invitation only. The launcher doesn't look up your public IP,
set up a VPN, forward ports or change firewall rules. If friends can't reach
your PC directly, try a routed VPN.

The launcher generates a fresh game-only password each time you start an
Internet / VPN game. It appears in local game launch arguments and in the
copied invite, not in the address field. If an invite leaks, exit the game
and start a new session. Use the regular Steam shortcut for normal matchmaking.

For a specific starting chapter or custom local port, see the optional
[PowerShell commands](building.md#start-a-game-from-powershell).

## What changes on screen

| Team including you | Wide screen (16:9) | Narrow screen (4:3) | Tab |
| --- | --- | --- | --- |
| 5 | 4 teammates across | 2 above 2 | 5 survivors |
| 6 | 5 teammates across | 2 above 3 | 6 survivors |

<p align="center">
  <img src="media/hud-six-wide.jpg" width="56%" alt="Game capture at 1920×1080. Five teammate health bars are in one row.">
  <img src="media/hud-six-narrow.jpg" width="42%" alt="Game capture at 800×600. Two teammate health bars are above three.">
</p>
<p align="center"><sub>Game captures of a six-survivor team with bots. Left: 1920×1080. Right: 800×600.</sub></p>

Your own health stays on the right. Teammate portraits, names, health, medical
items and status indicators use the game's own panels. The layout reserves room
for your health, adapting to the aspect ratio rather than stretching the art.
For example, 16:10 fits four teammates in one row but wraps five. If enabled,
the network graph moves above the HUD without rewriting its saved position.
This is for a single local viewport per PC. Physical split-screen keeps its
own layout. Lobbies, end credits, voice lines, supplies and difficulty are unchanged.
L4D1 still has four character models: the extra slots reuse Zoey, then Louis.
Between chapters, the ranking card and the strip of health bars both show
the whole team. The ranking changes with the statistic; your own health
appears last in the strip.

## In the host console

- `plugin_print` should list Campaign6. `status` should report **5 max** or **6 max**, unreserved,
  and the port. The game's bot count in the header can be zero even when individual bot
  entries are listed. Look for the `[Campaign6]` roster lines instead.
- New arrivals may briefly spectate before taking over a bot. If necessary, enter
  `jointeam 2`, then `spec_next` from the guest console to complete a pending takeover.
  This does not revive dead survivors.
- Use the usual chapter progression, or e.g. `changelevel l4d_hospital02_subway`.
  Run a new launcher session if the host changes networks.

## More

- [Build from source, install and remove](building.md)
- [How it works and version pins](how-it-works.md)
- [Compatibility and tests](testing.md)
- [Troubleshooting](troubleshooting.md)
