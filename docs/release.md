## All five or six survivors, from one chapter to the next

**The safe-room screen now shows the whole team.** In Left 4 Dead 1 Campaign, the chapter rankings and the health strip at the bottom now show you and every teammate instead of stopping at four survivors.

### What changed

- **Checkpoint recovery:** the game now restores saved bots beyond slot four instead of replacing them with fresh, full-health bots. Campaign6 waits for that handoff before filling open slots.
- **Faster starts:** extra bots join a healthy starting team sooner, so their health bars appear sooner too.
- **Late joins:** if a friend misses the first chance to take over a bot, the host retries when another live bot becomes available. Players who went idle after playing are left alone.

[Real-game checks](https://github.com/krivokhatko/left4dead-campaign6/blob/v1.5.0/docs/testing.md#game-integration) covered the No Mercy checkpoint from Subway to The Sewer with one Steam player and four or five bots. All bots returned, and the HUD and Tab scoreboard showed the full team after loading. These were not five or six independent Steam connections.

### How to update

- **Players:** close the game and launcher. Extract [**Campaign6-Windows.zip**](https://github.com/krivokhatko/left4dead-campaign6/releases/download/v1.5.0/Campaign6-Windows.zip) into a fresh folder and open **Campaign6.exe**. Keep the included `plugin` folder beside it. Paste a friend's invite or choose a host tab.
- **Hosts:** use the new Windows ZIP to host while playing, or update the dedicated server plugin while the server is stopped. The host handles checkpoint recovery. Each player needs the new client plugin to see the expanded chapter summary.
- **Source users:** launch and build scripts are now under `eng/`. The launcher and plugins live in `src/launcher/` and `src/plugin/`.

### Choose your download

| Asset | Contents |
| --- | --- |
| **Campaign6-Windows.zip** | Windows launcher and x86 client plugin. Requires .NET Framework 4.8 and the original Left 4 Dead on Steam. |
| **Campaign6-v1.5.0-source.zip** | Source code, build scripts and dedicated server tools. |
| **campaign6.dll** | Standalone Windows client and listen-server plugin, also included in the player ZIP. |
| **campaign6_server.dll** | Standalone Windows dedicated server plugin. |
| **campaign6_server.so** | Standalone Linux i386 dedicated server plugin. |
| **SHA256SUMS** | Checksums for both ZIPs and all three plugins. [Verification instructions](https://github.com/krivokhatko/left4dead-campaign6/blob/v1.5.0/SECURITY.md#verify-a-release). |

GitHub Actions builds the plugins from source and verifies build provenance for all five downloads. Windows binaries do not have an Authenticode signature. The player ZIP contains no Valve game files.

**Code signing policy:** the files of this release are not code-signed. Campaign6 plans to sign later releases through the SignPath Foundation. See the [code signing policy](https://github.com/krivokhatko/left4dead-campaign6/blob/main/docs/code-signing.md).

**Compatibility:** Steam client 26742518 and SRCDS 26742533. Use private direct connections with trusted friends. Custom sessions run with `-insecure` (VAC off). Not for Left 4 Dead 2 or public matchmaking.

[Hosting guide](https://github.com/krivokhatko/left4dead-campaign6/blob/v1.5.0/docs/guide.md) · [Linux server](https://github.com/krivokhatko/left4dead-campaign6/blob/v1.5.0/docs/guide.md#linux-dedicated-server) · [Support development](https://donatello.to/hw-pass)
