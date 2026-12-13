## The invite is ready when the game starts

**A host no longer goes back to the launcher for the invite.** When you start a game on a host tab with an address, the launcher copies the invite. Paste it into a message to your friends while the map loads.

### What changed

- **Invite at launch:** the launcher copies the invite when the host game starts. An Internet invite contains the new session password. **Copy invite** still copies it again, also for a corrected address. If the clipboard is busy, the game starts and the launcher tells you to select **Copy invite**.
- **Update link:** if Steam has a game build that Campaign6 does not support, the message in the launcher links to the newest release.
- **Host via Internet:** the tab has a shorter name and a clearer hint. Friends must be able to reach your PC on UDP port 27015.
- **File properties:** `Campaign6.exe` and the two Windows plugins show the product name and the version.
- **Documentation:** a new [player guide](https://github.com/krivokhatko/left4dead-campaign6/blob/v1.6.0/docs/playing.md), a separate page for [dedicated servers](https://github.com/krivokhatko/left4dead-campaign6/blob/v1.6.0/docs/dedicated-server.md) and a [code signing policy](https://github.com/krivokhatko/left4dead-campaign6/blob/main/docs/code-signing.md).

The plugin code is the same as in v1.5.0. The Linux plugin is identical to the v1.5.0 file. The two Windows plugins differ only in the added version data.

[Automated tests](https://github.com/krivokhatko/left4dead-campaign6/blob/v1.6.0/docs/testing.md#automated-checks) cover the new launcher behavior with a simulated game, clipboard and browser. A local build of the Windows server plugin loaded in a dedicated server of build 26742533, without a client. There was no new test with a Steam client or with several players for this release.

### How to update

- **Hosts who play:** close the game and the launcher. Extract [**Campaign6-Windows.zip**](https://github.com/krivokhatko/left4dead-campaign6/releases/download/v1.6.0/Campaign6-Windows.zip) into a fresh folder and open **Campaign6.exe**. Keep the included `plugin` folder beside it.
- **Guests:** the update is optional. A friend with the v1.5.0 download can join a v1.6.0 host, because the plugin code did not change.
- **Dedicated servers:** no update is necessary. The server plugin code did not change.
- **Source users:** `docs/guide.md` is now `docs/playing.md` and `docs/dedicated-server.md`. `eng/Package-Windows.ps1` has the steps `-Step Build` and `-Step Package`. `python tests/check_links.py` checks the documentation links.

### Choose your download

| Asset | Contents |
| --- | --- |
| **Campaign6-Windows.zip** | Windows launcher and x86 client plugin. Requires .NET Framework 4.8 and the original Left 4 Dead on Steam. |
| **Campaign6-v1.6.0-source.zip** | Source code, build scripts and dedicated server tools. |
| **campaign6.dll** | Standalone Windows client and listen-server plugin, also included in the player ZIP. |
| **campaign6_server.dll** | Standalone Windows dedicated server plugin. |
| **campaign6_server.so** | Standalone Linux i386 dedicated server plugin. |
| **SHA256SUMS** | Checksums for both ZIPs and all three plugins. [Verification instructions](https://github.com/krivokhatko/left4dead-campaign6/blob/v1.6.0/SECURITY.md#verify-a-release). |

GitHub Actions builds the plugins from source and verifies build provenance for all five downloads. Windows binaries do not have an Authenticode signature. The player ZIP contains no Valve game files.

**Code signing policy:** the files of this release are not code-signed. Campaign6 plans to sign later releases through the SignPath Foundation. See the [code signing policy](https://github.com/krivokhatko/left4dead-campaign6/blob/main/docs/code-signing.md).

**Compatibility:** Steam client 26742518 and SRCDS 26742533. Use private direct connections with trusted friends. Custom sessions run with `-insecure` (VAC off). Not for Left 4 Dead 2 or public matchmaking.

[Player guide](https://github.com/krivokhatko/left4dead-campaign6/blob/v1.6.0/docs/playing.md) · [Dedicated servers](https://github.com/krivokhatko/left4dead-campaign6/blob/v1.6.0/docs/dedicated-server.md) · [Linux server](https://github.com/krivokhatko/left4dead-campaign6/blob/v1.6.0/docs/dedicated-server.md#linux-dedicated-server) · [Support development](https://donatello.to/hw-pass)
