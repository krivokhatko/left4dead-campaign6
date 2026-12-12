## Campaign6 for players and hosts

**Play Left 4 Dead 1 Campaign with five or six people.** The portable launcher includes the full team HUD and scoreboard. No compiler, PowerShell setup or separate mod loader is required.

### New: host a password-protected game from Campaign6.exe

**One Windows ZIP now covers joining, LAN hosting and private Internet / VPN hosting.** No source package or dedicated server is needed to host while you play.

1. Download and extract **Campaign6-Windows.zip**. Sign in to Steam, close Left 4 Dead and open **Campaign6.exe**.
2. Select **Host via Internet / VPN**, choose a campaign and five or six survivors, then click **Host with password**.
3. Once the map loads, reopen the launcher from the taskbar. Choose your VPN adapter or type your reachable public IPv4 address. Click **Copy invite** and share the whole line privately.

Each launch generates a new password. Friends must be able to reach your PC on **UDP 27015**. The launcher doesn't change your router or firewall. Exit the host game to end the session. For trusted local play, **Host on LAN** still works without a password. [Hosting guide](https://github.com/krivokhatko/left4dead-campaign6/blob/v1.4.0/docs/guide.md#listen-server-host-and-join)

**Upgrading:** the Windows launcher replaces the old play and join shortcuts. Existing guests can still paste the new invites. The PowerShell scripts remain available for custom chapters and ports.

### Join a friend

1. Download **Campaign6-Windows.zip** from the assets below and choose **Extract All**. Keep the `plugin` folder next to `Campaign6.exe`.
2. Sign in to Steam. Close Left 4 Dead, then open **Campaign6.exe**.
3. Paste the full invite and click **Join campaign**. Click **OK** if the game shows a pre-filled password.

### Also in this release

- The address list identifies network adapters and puts likely LAN connections first. Steam discovery skips unavailable drives.
- The Linux server plugin now defaults to six survivors when the team size is omitted.
- The [updated documentation](https://github.com/krivokhatko/left4dead-campaign6/blob/v1.4.0/README.md) includes game captures and setup guides. [Real-game checks](https://github.com/krivokhatko/left4dead-campaign6/blob/v1.4.0/docs/testing.md) cover five- and six-slot password-protected hosts on loopback across a chapter change.

### Choose your download

| Asset | Contents |
| --- | --- |
| **Campaign6-Windows.zip** | Windows launcher and x86 client plugin. Requires .NET Framework 4.8 and the original Left 4 Dead on Steam. |
| **Campaign6-…-source.zip** | Source code, build scripts and dedicated server tools. |
| **campaign6.dll** | Standalone Windows client and listen-server plugin, also included in the player ZIP. |
| **campaign6_server.dll** | Standalone Windows dedicated server plugin. |
| **campaign6_server.so** | Standalone Linux i386 dedicated server plugin. |
| **SHA256SUMS** | Checksums for both ZIPs and all three plugins. [Verification instructions](https://github.com/krivokhatko/left4dead-campaign6/blob/main/SECURITY.md#verify-a-release). |

GitHub Actions builds the plugins from source and verifies build provenance for all five downloads. Windows binaries do not have an Authenticode signature. No Valve assets are included.

**Compatibility:** Steam client 26742518 and SRCDS 26742533. Use private direct connections with trusted friends. Custom sessions run with `-insecure` (VAC off). Not for Left 4 Dead 2 or public matchmaking.

[Hosting guide](https://github.com/krivokhatko/left4dead-campaign6/blob/main/docs/guide.md) · [Linux server](https://github.com/krivokhatko/left4dead-campaign6/blob/main/docs/guide.md#linux-dedicated-server) · [Support development](https://donatello.to/hw-pass)
