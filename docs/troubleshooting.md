# Troubleshooting

[Documentation](README.md) · [Player guide](playing.md) · [Dedicated servers](dedicated-server.md) · [Compatibility](testing.md)

Find the message or the symptom in the tables. If the fix does not help,
[send a report](https://github.com/krivokhatko/left4dead-campaign6/issues/new/choose).
Remove join codes, names, Steam IDs and IP addresses from the report.

## Campaign6.exe

| Message or symptom | Cause | Fix |
| --- | --- | --- |
| Windows shows **Windows protected your PC** | Windows can show this message for a downloaded program that is not code-signed. `Campaign6.exe` is not code-signed. | Make sure that the ZIP came from the [official release page](https://github.com/krivokhatko/left4dead-campaign6/releases/latest). You can also [verify the download](../SECURITY.md#verify-a-release). Then select **More info** and **Run anyway**. Do not disable your antivirus. |
| `Steam game not found` | The launcher did not find Left 4 Dead 1 (app 500) in a Steam library. | Install the game in Steam and run it once. Or select **Browse** and choose `left4dead.exe` in the Steam folder `steamapps\common\left 4 dead`. |
| `Choose the original Left 4 Dead 1 installation.` | The selected folder is not the Steam copy of Left 4 Dead 1. | Select **Browse** again. Left 4 Dead 2 is not supported. |
| `Start Steam and sign in first.` | Steam is not running. | Start Steam and sign in. Then select the launch button again. |
| `Close Left 4 Dead before launching a new session.` | The game is already running. | Exit the game completely. |
| `Unsupported Steam build (…)` | A game file differs from the [tested build](testing.md). | In Steam, verify the integrity of the game files. Then select **check for a Campaign6 update** in the message. The link opens the newest [Campaign6 release](https://github.com/krivokhatko/left4dead-campaign6/releases/latest) in your browser. If Valve updated the game, [report the build](https://github.com/krivokhatko/left4dead-campaign6/issues/new/choose) and play the stock game until a new release is available. |
| `Plugin missing or changed. Extract the entire Windows ZIP into a new folder.` | `plugin\campaign6.dll` is not beside `Campaign6.exe`, or it is not the file from the same release. | Extract the complete ZIP into a new folder. Do not start the launcher from inside the ZIP. |
| `A different file already exists at …` or `Unrecognized plugin. Not removing …` | A file in `left4dead\addons` has the name of the launcher plugin but different contents. The launcher does not overwrite or delete a file that it cannot identify. | Examine the file named in the message. Remove it only if you know that you do not need it. Then start again. |
| `Cannot install into a linked addons folder.` | `left4dead\addons` is a link to a different folder. | Replace the link with a regular folder. |
| `Paste a Campaign6 invite or IPv4:port.` | The text is not an invite that the launcher accepts. | Paste the complete line, for example `password CODE; connect 192.0.2.10:27015`, or an IPv4 address and port. Host names and IPv6 addresses are not accepted. For other commands, leave the field empty and use the game console. |
| The game shows **Server Requires Password** with a filled field | This is normal for a private invite. | Click **OK**. |
| The clipboard does not contain the invite after the game starts | The address field was empty when the game started, the clipboard was busy, or you copied other text later. | Open the launcher from the taskbar. Make sure that the address field shows the address that your friends can reach, then select **Copy invite**. |
| **Copy invite** is disabled on the **Host via Internet** tab | There is no active host session or no address in the address field. | Start **Host with password** and reopen the launcher from the taskbar. Type an IPv4 address that your friends can reach. |
| A friend cannot join the Internet game | The address is unreachable, the map has not loaded yet, or the invite is incomplete or from a previous launch. | Wait for the map to load. Check the [host address and port](playing.md#host-over-the-internet), then copy and send the entire current invite privately. A password does not make a private LAN address reachable over the Internet. |
| The plugin stays in `left4dead\addons` after an interruption | The launcher was not running when the game exited. | Start a session with the same release and exit the game normally. The launcher then removes the plugin. |

## In the game

| Symptom | Cause | Fix |
| --- | --- | --- |
| You are a spectator after you join | The game needs a living bot for a takeover. | If all bots are dead, wait for a rescue or the next chapter. If a live bot is free, allow a few seconds. If necessary, enter `jointeam 2`, then `spec_next` in your game console. Neither command revives a survivor. |
| Missing teammate on the HUD, or only four rows on Tab or between chapters | Stock clients and older plugins can have four-player displays. | Each player needs the updated **Campaign6.exe** package for the extended displays. Updating only the server won't change the guest's UI. |
| Extra health bars appear one at a time on a new game | The server confirms the stock team, then adds one survivor at a time. | A fresh, healthy team usually fills within a second of the first four appearing. Retries and loading other players can take longer. If the full team is already playing, check that you joined with **Campaign6.exe**. |
| Two survivors look the same | L4D1 has four character models. The extra slots reuse Zoey, then Louis. | Use the player names. |
| A LAN guest cannot connect | The address is on a different network, or the host firewall blocks the game. | Use the invite for the network that you share with the host. Ignore virtual adapters. The launchers do not change firewall settings: make sure that the host firewall permits Left 4 Dead on UDP port 27015. A LAN address does not work across the Internet. |
| The local client cannot connect to a dedicated server on the same PC | This game can route `127.0.0.1` back inside the client process. | Paste `connect 127.0.0.2:27015` into **Campaign6.exe**. The server binds `127.0.0.2` and the launcher binds the client to `127.0.0.3`. |
| Stutter | Packet loss, choke or a distant host. | Enter `net_graph 1` in the game console during a busy scene. Check loss and choke as well as ping. Choose a host close to the group. `net_graph 0` hides the graph. |
| The chapter restarted | The server can hibernate and reset the map when everyone disconnects. | Keep one person connected to hold a chapter. A dedicated host can start a chapter with `changelevel`, for example `changelevel l4d_hospital02_subway`. |
| The team stays at four survivors | The mode is not Campaign, or no human is on the survivor team yet. | Only `mp_gamemode coop` is supported. The extra survivors appear after the first human is in the game. On the host, `plugin_print` must list Campaign6. |
| `status` shows zero bots | The bot count in the header can be zero even when bots are listed. | Look for the `[Campaign6]` roster lines in the console. |
| `[Campaign6] Wrong plugin for this host. No changes made.` | The client plugin is in a dedicated server, or the server plugin is in the game. | Use `campaign6.dll` for the game and `campaign6_server.dll` or `campaign6_server.so` for SRCDS. |

## Source scripts on Windows

| Message | Fix |
| --- | --- |
| `… cannot be loaded because running scripts is disabled on this system` or `… is not digitally signed` | Windows blocks PowerShell scripts by default, and scripts from a downloaded ZIP. **eng/Start Dedicated Server.cmd** permits its own script. Before a command that you type, run `Set-ExecutionPolicy -Scope Process -ExecutionPolicy Bypass -Force`. The setting applies to that PowerShell window only. |
| `Install Visual Studio Build Tools with the x86 C++ tools and Windows SDK.` | Install the tools. See [requirements](building.md#requirements). |
| `Run .\eng\build.cmd and then .\eng\Campaign6.ps1 -Action Install first.` | Run the two commands. See [build, install and check](building.md#build-install-and-check). |
| `Unrecognized file at … Not loading, replacing, or deleting it.` | A plugin from a different folder or build is installed. Uninstall it from the original folder first: `.\eng\Campaign6.ps1 -Action Uninstall`. |
| `Unsupported …. Expected L4D1 client 26742518 or SRCDS 26742533.` | The game build is not a tested build. See [version pins](how-it-works.md#version-pins). Do not replace the hashes. |
| `Exit Left 4 Dead before installing, removing, or starting Campaign6.` | Exit the game completely. |
| `Run .\eng\Dedicated.ps1 -Action Setup to install Valve app 222840 and compile the plugin.` | Run setup once. See [install the Windows dedicated server](dedicated-server.md#install-the-windows-dedicated-server). |
| `This dedicated server is already running.` | Join it with **Campaign6.exe**, or stop the server before an update. |
