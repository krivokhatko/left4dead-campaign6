## A little surprise for your crew

Play a campaign **December 15 through January 5** and take a look at your teammates. The surprise returns every year, uses your PC's local date and switches off on January 6. No settings to change, no extra files to install.

### How to update

- **Windows players:** exit Left 4 Dead and the launcher. Extract [**Campaign6-Windows.zip**](https://github.com/krivokhatko/left4dead-campaign6/releases/download/v1.8.0/Campaign6-Windows.zip) into a fresh folder. Keep the included `plugin` folder beside **Campaign6.exe**.
- **Hosts and guests:** each player needs the new client to see the effect. It works with friends and bots. Guests using the stock game or an older client can still join, but will see the usual team.
- **Dedicated hosts:** no server update is needed for this feature. Team sizes, hitboxes and game rules are unchanged.

### What was tested

We checked the effect in the Steam game, including split-screen play. In a guest-mode test build we simulated December 14, December 15, January 5 and January 6 in one session to verify both boundaries. See [the test notes](https://github.com/krivokhatko/left4dead-campaign6/blob/v1.8.0/docs/testing.md#game-integration) for details.

Tests used one Steam account, a second local player and bots, not six independent Steam accounts.

### Choose your download

| Asset | Contents |
| --- | --- |
| **Campaign6-Windows.zip** | Windows launcher and x86 client plugin. Requires .NET Framework 4.8 and the original Left 4 Dead on Steam. |
| **Campaign6-v1.8.0-source.zip** | Source code, build scripts and dedicated server tools. |
| **campaign6.dll** | Standalone Windows client and listen-server plugin, also included in the player ZIP. |
| **campaign6_server.dll** | Standalone Windows dedicated server plugin. |
| **campaign6_server.so** | Standalone Linux i386 dedicated server plugin. |
| **SHA256SUMS** | Checksums for both ZIPs and all three plugins. [Verification instructions](https://github.com/krivokhatko/left4dead-campaign6/blob/v1.8.0/SECURITY.md#verify-a-release). |

GitHub Actions builds the plugins from source and verifies build provenance for all five downloads. Windows binaries do not have an Authenticode signature. The player ZIP contains no Valve game files.

**Code signing policy:** the files of this release are not code-signed. See the [code signing policy](https://github.com/krivokhatko/left4dead-campaign6/blob/v1.8.0/docs/code-signing.md).

**Compatibility:** Steam client 26742518 and SRCDS 26742533. Use private direct connections with trusted friends. Custom sessions run with `-insecure` (VAC off). Not for Left 4 Dead 2 or public matchmaking.

[Player guide](https://github.com/krivokhatko/left4dead-campaign6/blob/v1.8.0/docs/playing.md) · [Dedicated servers](https://github.com/krivokhatko/left4dead-campaign6/blob/v1.8.0/docs/dedicated-server.md) · [Linux server](https://github.com/krivokhatko/left4dead-campaign6/blob/v1.8.0/docs/dedicated-server.md#linux-dedicated-server) · [Support development](https://donatello.to/hw-pass)
