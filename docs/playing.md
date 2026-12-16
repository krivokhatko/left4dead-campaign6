# Player guide

[Documentation](README.md) · [Start playing](../README.md#start-playing) · [Troubleshooting](troubleshooting.md) · [Dedicated servers](dedicated-server.md)

One download is enough to join a game or to host one: **Campaign6.exe** from the
[player ZIP](https://github.com/krivokhatko/left4dead-campaign6/releases/latest/download/Campaign6-Windows.zip).
This page shows each option of the launcher.

| I want to… | Go to |
| --- | --- |
| Join a friend | [Join a game](#join-a-game) |
| Play with friends on my home network | [Host on a LAN](#host-on-a-lan) |
| Play with friends in other homes | [Host over the Internet](#host-over-the-internet) |
| Know what the game shows with five or six survivors | [What changes on screen](#what-changes-on-screen) |
| Update or remove Campaign6 | [Exit, update and remove](#exit-update-and-remove) |

## Before you start

| You need | Notes |
| --- | --- |
| A Windows PC | The launcher uses .NET Framework 4.8. Current Windows 10 and Windows 11 include it. |
| The [original Left 4 Dead](https://store.steampowered.com/app/500/) in Steam | Start it once from Steam, then exit the game. Keep Steam open and signed in. |
| The player ZIP | Select **Extract All**. Keep the `plugin` folder beside `Campaign6.exe`. Do not start the launcher from inside the ZIP. |

The launcher finds your Steam libraries automatically. If it shows
**Steam game not found**, select **Browse** and choose `left4dead.exe`.

Five or six is the team size, not a minimum headcount. Bots fill the open slots.
All games use a direct connection, not a Steam lobby.
Campaign6 sessions run with `-insecure` (VAC off). Play only with trusted friends.
To return to regular servers, exit the game completely and start it from Steam.

## Join a game

1. Start Steam and sign in. Close Left 4 Dead if it is open.
2. Open **Campaign6.exe**. The **Join a game** tab is already selected.
3. Paste the full invite from the host into **Server invite**.
   Select **Join campaign**.
4. If the game shows **Server Requires Password** with a filled field, click **OK**.

<p align="center">
  <img src="media/launcher-join.png" width="60%" alt="Campaign6 launcher, Join a game tab, with the Server invite field">
</p>

The launcher accepts these formats:

| You paste | Example |
| --- | --- |
| An invite with a password | `password CODE; connect 192.0.2.10:27015` |
| An invite without a password | `connect 192.0.2.10:27015` |
| An IPv4 address, with or without a port | `192.0.2.10` or `192.0.2.10:27100` |

Without a port, the launcher uses 27015. It does not accept host names or
IPv6 addresses. For other commands, leave the field empty and select
**Open game console**.

You can be a spectator for a few seconds after you join. The game then gives
you control of a bot. If all the bots are dead, you may have to wait for a
rescue or the next chapter. If a live bot is available but you are still waiting, see
[troubleshooting](troubleshooting.md#in-the-game).

### Join without Campaign6

A guest can also join with the stock game. Enable the developer console under
**Options → Keyboard/Mouse**, open it with the tilde key and paste the invite.
No download is necessary, but the stock screens are made for four players.
The HUD can omit a teammate, and Tab and the chapter summary list only four players.

## Host a game from your PC

**You play and host on one PC.** You count as a survivor, and closing your game
ends the session for everyone. To keep a game online without you, use a
[dedicated server](dedicated-server.md).

1. Start Steam and sign in. Close Left 4 Dead. Open **Campaign6.exe**.
2. Select **Host on LAN** or **Host via Internet**.
3. Pick a campaign and a team of five or six survivors, including yourself.
4. Make sure that the address field shows the address that your friends can
   reach. See [LAN](#host-on-a-lan) or [Internet](#host-over-the-internet).
5. Select **Host campaign** or **Host with password**. The game starts. The
   launcher minimizes and copies the invite to the clipboard.
6. Paste the invite into a private message to your friends. Send the entire line.
7. Wait for the map and the extra survivors. Your friends can then paste the
   invite in [Join a game](#join-a-game).

To copy the invite again, or to use a different address, open the launcher
from the taskbar. Choose the address and select **Copy invite**.

| Host on LAN | Host via Internet |
| --- | --- |
| <img src="media/launcher-host.png" alt="Host on LAN with an Ethernet adapter selected"> | <img src="media/launcher-internet.png" alt="Host via Internet with a public address in the address field"> |

### Host on a LAN

Use this mode for friends on the same home network. The launcher selects the
first address of your network. If the list has more than one address, pick the
Ethernet or Wi-Fi adapter of the shared network and ignore virtual adapters.
A LAN game has no password, so use this mode only on a network that you trust.
A LAN address does not work across the Internet.

### Host over the Internet

Your friends must be able to reach your PC on **UDP port 27015**. Usually this
means that your router forwards this port to your PC.

Type your reachable public IPv4 address in the address field before you start
the game. If the port mapping uses a different external port, include it, for
example `192.0.2.10:27100`.

The launcher makes a new game-only password each time you start an Internet
game. The password is in the invite, not in the address field. If the address
field is empty when the game starts, the launcher copies no invite. Open the
launcher from the taskbar, type the address and select **Copy invite**. You can
also correct the address and copy again. This does not restart the game or
change the password. If an invite leaks, exit the game and start a new session.

The address and the optional external port change the invite only. The
launcher does not look up your public IP address, forward ports or change
firewall rules.

### During the game

- **Late arrivals.** A friend who joins takes over a bot. This can take a few seconds.
- **Voice.** Voice chat includes the whole group.
- **Next chapter.** Use the usual chapter progression through the safe room.
- **A different network.** If the host changes networks, start a new launcher session.
- **Host settings.** The launcher applies a small set of
  [private game settings](dedicated-server.md#host-settings). A guest launch
  does not change server settings.
- **A specific chapter or port.** See the optional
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

## Exit, update and remove

- **Exit.** Quit the game normally. The launcher minimizes during play. When
  the game exits, the launcher checks and removes its own copy of the plugin
  from `left4dead\addons`. It does not replace or remove a separately
  installed `campaign6.dll`.
- **After an interruption.** If the launcher was not running when the game
  exited, the plugin stays in `left4dead\addons`. Start a session with the same
  release and exit the game normally. The launcher then removes the plugin.
- **Update.** Close the game and the launcher. Extract the new ZIP into a new
  folder. Each player needs the new release for its new displays. An update of
  the host only does not change a guest's screen.
- **Remove.** Exit the game, then delete the extracted folder. There is no
  installer and no other file to remove.
- **Back to the stock game.** Start Left 4 Dead from Steam as usual.

## More

- [Troubleshooting](troubleshooting.md)
- [Dedicated servers for Windows and Linux](dedicated-server.md)
- [How it works](how-it-works.md)
- [Verify a download](../SECURITY.md#verify-a-release)
