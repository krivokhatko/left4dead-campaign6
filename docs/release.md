## Linux trios and more reliable late joins

**Three friends can now play without a fourth bot on a Linux dedicated server.** Use `-c6players 3`. Bots cover empty places until all three people are playing. Windows hosts still choose five or six; Windows guests can join all three sizes.

### What changed

- **Joining mid-chapter:** if a guest misses a takeover, the host notices when a new live bot replaces another, even if the number of bots stays the same. A rescue during the last confirmation also gives the guest another chance. The plugin does not force a respawn.
- **Filling the team:** a host waits for a free client slot and avoids adding a bot on the same poll as a takeover. A new arrival can restart previously exhausted attempts.
- **Server listings:** a late map configuration can no longer make a hibernating server advertise four slots instead of the selected size.
- **Local play:** normal hosting and joining use one screen. The optional split-screen test now has its own command. When two local players are present, the shared teammate strip leaves room for both health displays.

### How to update

- **Windows players:** exit Left 4 Dead and the launcher. Extract [**Campaign6-Windows.zip**](https://github.com/krivokhatko/left4dead-campaign6/releases/download/v1.7.0/Campaign6-Windows.zip) into a fresh folder. Keep the included `plugin` folder beside **Campaign6.exe**.
- **Dedicated hosts:** stop the server and update the server plugin for your platform. See the [dedicated server guide](https://github.com/krivokhatko/left4dead-campaign6/blob/v1.7.0/docs/dedicated-server.md). The late-join fixes run on the host, not on guests.
- **Source users:** use `-Action Smoke` for a single-screen listen-server test. Only `-Action SplitScreen` adds a local guest.

### What was tested

The [issue review and tests](https://github.com/krivokhatko/left4dead-campaign6/blob/v1.7.0/docs/testing.md#reports-from-similar-projects) cover bot swaps, rescues, idle players and full client pools. Local Windows tests used one Steam account and bots, including five- and six-slot checkpoint restores and a local guest takeover. Linux SRCDS was checked at three, five and six slots across a map change, a late slot override and plugin pause. These checks do not establish a full campaign with independent human players or finale credit for every survivor.

### Choose your download

| Asset | Contents |
| --- | --- |
| **Campaign6-Windows.zip** | Windows launcher and x86 client plugin. Requires .NET Framework 4.8 and the original Left 4 Dead on Steam. |
| **Campaign6-v1.7.0-source.zip** | Source code, build scripts and dedicated server tools. |
| **campaign6.dll** | Standalone Windows client and listen-server plugin, also included in the player ZIP. |
| **campaign6_server.dll** | Standalone Windows dedicated server plugin. |
| **campaign6_server.so** | Standalone Linux i386 dedicated server plugin. |
| **SHA256SUMS** | Checksums for both ZIPs and all three plugins. [Verification instructions](https://github.com/krivokhatko/left4dead-campaign6/blob/v1.7.0/SECURITY.md#verify-a-release). |

GitHub Actions builds the plugins from source and verifies build provenance for all five downloads. Windows binaries do not have an Authenticode signature. The player ZIP contains no Valve game files.

**Code signing policy:** the files of this release are not code-signed. See the [code signing policy](https://github.com/krivokhatko/left4dead-campaign6/blob/v1.7.0/docs/code-signing.md).

**Compatibility:** Steam client 26742518 and SRCDS 26742533. Use private direct connections with trusted friends. Custom sessions run with `-insecure` (VAC off). Not for Left 4 Dead 2 or public matchmaking.

[Player guide](https://github.com/krivokhatko/left4dead-campaign6/blob/v1.7.0/docs/playing.md) · [Dedicated servers](https://github.com/krivokhatko/left4dead-campaign6/blob/v1.7.0/docs/dedicated-server.md) · [Linux server](https://github.com/krivokhatko/left4dead-campaign6/blob/v1.7.0/docs/dedicated-server.md#linux-dedicated-server) · [Support development](https://donatello.to/hw-pass)
