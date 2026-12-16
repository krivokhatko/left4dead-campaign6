## Direct invites and late joins

**Update the host for these fixes.** A direct invite stays usable when an empty server loads a late configuration, and the host waits for a living bot before it tries to bring a new guest into play.

### What changed

- **Dead bots:** if the last living bot dies during a handoff, the host stops sending takeover commands. A rescue or a new living bot starts a fresh attempt. Dead survivors still keep their places.
- **Replacement guests:** a new guest no longer inherits another player's failed bot additions when they swap places between roster checks. Retries are still limited.
- **Direct invites:** a late config can no longer switch an active Campaign6 server to lobby-only while it advertises the right size. Pausing the plugin restores the host's previous settings.

### How to update

- **Windows players:** exit Left 4 Dead and the launcher. Extract [**Campaign6-Windows.zip**](https://github.com/krivokhatko/left4dead-campaign6/releases/download/v1.7.1/Campaign6-Windows.zip) into a fresh folder. Keep the included `plugin` folder beside **Campaign6.exe**.
- **Dedicated hosts:** stop the server and update the server plugin for your platform. See the [dedicated server guide](https://github.com/krivokhatko/left4dead-campaign6/blob/v1.7.1/docs/dedicated-server.md). The late-join fixes run on the host, not on guests.

### What was tested

The [issue review and tests](https://github.com/krivokhatko/left4dead-campaign6/blob/v1.7.1/docs/testing.md#reports-from-similar-projects) compare community reports and Valve's changelog with Campaign6. Windows tests covered five and six survivors, a local guest taking over and returning a bot, dedicated map changes, rescue positions and a real safe-room transition. The host's pain pills carried over and the game restored every bot without replacements. Linux SRCDS kept direct joins and the selected limit on two maps with three, five and six slots.

Tests used one Steam account and bots. A full campaign with independent human players, everyone's inventory and finale credit remain unverified.

### Choose your download

| Asset | Contents |
| --- | --- |
| **Campaign6-Windows.zip** | Windows launcher and x86 client plugin. Requires .NET Framework 4.8 and the original Left 4 Dead on Steam. |
| **Campaign6-v1.7.1-source.zip** | Source code, build scripts and dedicated server tools. |
| **campaign6.dll** | Standalone Windows client and listen-server plugin, also included in the player ZIP. |
| **campaign6_server.dll** | Standalone Windows dedicated server plugin. |
| **campaign6_server.so** | Standalone Linux i386 dedicated server plugin. |
| **SHA256SUMS** | Checksums for both ZIPs and all three plugins. [Verification instructions](https://github.com/krivokhatko/left4dead-campaign6/blob/v1.7.1/SECURITY.md#verify-a-release). |

GitHub Actions builds the plugins from source and verifies build provenance for all five downloads. Windows binaries do not have an Authenticode signature. The player ZIP contains no Valve game files.

**Code signing policy:** the files of this release are not code-signed. See the [code signing policy](https://github.com/krivokhatko/left4dead-campaign6/blob/v1.7.1/docs/code-signing.md).

**Compatibility:** Steam client 26742518 and SRCDS 26742533. Use private direct connections with trusted friends. Custom sessions run with `-insecure` (VAC off). Not for Left 4 Dead 2 or public matchmaking.

[Player guide](https://github.com/krivokhatko/left4dead-campaign6/blob/v1.7.1/docs/playing.md) · [Dedicated servers](https://github.com/krivokhatko/left4dead-campaign6/blob/v1.7.1/docs/dedicated-server.md) · [Linux server](https://github.com/krivokhatko/left4dead-campaign6/blob/v1.7.1/docs/dedicated-server.md#linux-dedicated-server) · [Support development](https://donatello.to/hw-pass)
