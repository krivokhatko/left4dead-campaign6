<p align="center">
  <img src="docs/media/mark.svg" width="106" alt="Campaign6 rescue badge">
</p>

<h1 align="center">Campaign6</h1>

<p align="center"><b>Play Left 4 Dead 1 Campaign with five or six people.</b><br>
See every teammate’s health. Make room for everyone on the rescue ride.</p>

<p align="center">
  <a href="https://github.com/krivokhatko/left4dead-campaign6/actions/workflows/build.yml"><img src="https://github.com/krivokhatko/left4dead-campaign6/actions/workflows/build.yml/badge.svg" alt="Build"></a>
  <a href="https://github.com/krivokhatko/left4dead-campaign6/releases/latest"><img src="https://img.shields.io/github/v/release/krivokhatko/left4dead-campaign6?color=b8ea60" alt="Latest release"></a>
  <a href="LICENSE"><img src="https://img.shields.io/badge/license-MIT-63bcb2" alt="MIT license"></a>
  <a href="https://donatello.to/hw-pass"><img src="https://img.shields.io/badge/Donate-Donatello%20%E2%99%A5-ffb000" alt="Support the author on Donatello"></a>
</p>

<p align="center">
  <a href="https://github.com/krivokhatko/left4dead-campaign6/releases/latest/download/Campaign6-Windows.zip"><img src="https://img.shields.io/badge/Download_for_Windows-Player_ZIP-b8ea60?style=for-the-badge&amp;labelColor=142a31" alt="Download Campaign6 for Windows"></a>
</p>

<p align="center">
  <img src="docs/media/evacuation.svg" width="100%" alt="Illustration: six teammates reach the pickup point. Two more teammates join the four-person health display.">
</p>

<p align="center">
  <b><a href="#quick-start">Quick start</a></b> ·
  <a href="#what-you-get">What you get</a> ·
  <a href="#pick-a-host">Hosting</a> ·
  <a href="#how-it-works">How it works</a> ·
  <a href="#faq">FAQ</a> ·
  <a href="docs/README.md">Documentation</a>
</p>

Five friends show up for a four-player campaign. Who sits out? **Nobody.**

Campaign6 adds a fifth and a sixth survivor to the original Left 4 Dead. Your friends join with the Steam game they already own. One download. No installer. No mod loader.

<p align="center">
  <img src="docs/media/hud-six-wide.jpg" width="100%" alt="Game capture at 1920×1080. Five teammate health bars and your own health are in one row at the bottom of the screen.">
</p>
<p align="center"><sub>Game capture, not a mock-up: a six-survivor team at 1920×1080, with bots in the open slots. Five teammate bars are on the left and your own health is on the right. On narrow screens <a href="docs/guide.md#what-changes-on-screen">the bars wrap into two rows</a>.</sub></p>

## What you get

| | Stock Left 4 Dead 1 | With Campaign6 |
|---|---|---|
| **Campaign team** | 4 survivors | **5 or 6 survivors**, humans or bots |
| **Teammate health bars** | 3 teammates | **4 or 5 teammates**. The bars wrap on narrow screens |
| **Tab scoreboard** | 4 rows | **5 or 6 rows** |
| **Between chapters** | 4 ranks and health panels | **5 or 6** scores and health panels |
| **Rescue positions in a finale** | 4 | **5 or 6** in all six stock finales, without map edits |
| **How friends join** | Lobby for four players | One pasted invite in the launcher. No lobby |

- **Start with a small group.** Five or six is the team size, not a minimum headcount. Start with two people and four bots, then let more friends take over mid-chapter.
- **See who needs help.** Names, health, medical items and status stay together. Your own health stays on the right. Hold Tab for the full roster.
- **Host your way.** Play and host on one PC, or run a dedicated server on Windows or Linux.
- **Keep the stock game.** Supplies, difficulty, voice lines and credits stay stock. Launch normally from Steam for the stock game.

> [!IMPORTANT]
> **Left 4 Dead 1, Campaign mode only.** Use direct connections with trusted friends. Custom sessions run with `-insecure` (VAC off), not public matchmaking. This does not expand the Steam lobby or support Left 4 Dead 2.

## Quick start

### Join a friend on Windows

1. Install the [original Left 4 Dead](https://store.steampowered.com/app/500/) in Steam. Run it once, then close the game. Keep Steam signed in.
2. [Download **Campaign6-Windows.zip**](https://github.com/krivokhatko/left4dead-campaign6/releases/latest/download/Campaign6-Windows.zip) and choose **Extract All**. Keep the `plugin` folder beside `Campaign6.exe`.
3. Open **Campaign6.exe**. Paste the full invite into **Server invite** and select **Join campaign**. If the game shows a pre-filled password, click **OK**.

No compiler, installer or administrator access needed. The game detects the team size automatically.

### Host while you play

1. Open **Campaign6.exe**. Choose **Host on LAN** for a trusted local network, or **Host via Internet / VPN** for a password-protected game.
2. Pick a campaign and five or six survivors **including yourself**. Select **Host campaign** or **Host with password**.
3. Once the map loads, open the launcher from the taskbar. Select your shared network adapter or, for Internet play, type your reachable public IPv4 address. Click **Copy invite** and send the whole line privately to your friends.

LAN games have no password. Internet / VPN games get a fresh password on each launch. Your friends need a route to your PC on **UDP 27015**. The launcher doesn't change your router or firewall. [Addresses and invites](docs/guide.md#listen-server-host-and-join)

| Join a game | Host via Internet / VPN |
|---|---|
| <img src="docs/media/launcher-join.png" alt="Campaign6 launcher, Join a game tab, with the Server invite field"> | <img src="docs/media/launcher-internet.png" alt="Campaign6 launcher with a VPN adapter selected and Host with password ready"> |

The launcher accepts Campaign6 invitations and IPv4 addresses with an optional port. Leave the field empty to **Open game console** instead.

**Prefer stock L4D1?** Enable the developer console under **Options → Keyboard/Mouse**, open it with the tilde key and paste the invite. No mod download is required to connect, but the stock UI can omit teammates.

## Pick a host

| If you want to… | Use | Who stays online? |
|---|---|---|
| Play together on a LAN | **Campaign6.exe → Host on LAN** | The host player |
| Host via routed VPN or reachable Internet address | [Campaign6.exe → Host via Internet / VPN](docs/guide.md#listen-server-host-and-join) | The host player |
| Leave the game while friends keep playing | [eng/Start Dedicated Server.cmd](docs/guide.md#dedicated-server) (source package) | A Windows PC running SRCDS |
| Run your own Linux dedicated server | [campaign6_server.so](docs/guide.md#linux-dedicated-server) | Your Linux host running SRCDS |

```mermaid
flowchart LR
    subgraph player["Each player · Windows"]
        exe["Campaign6.exe"] --> game["Left 4 Dead 1<br>with the team HUD"]
    end
    subgraph host["One host · your choice"]
        lan["Your PC<br>listen server"]
        srcds["Windows PC<br>dedicated server"]
        linux["Linux host<br>dedicated server"]
    end
    game -- "direct connect" --> host
```

The launchers use the same [private Campaign settings](docs/guide.md#private-campaign-settings). Join directly without a lobby or automatic welcome screen. Voice chat includes the whole group. Guest launches don't change server settings.

## How it works

Campaign6 is one C++ Source server plugin and a small launcher. It uses no external mod loader and no third-party library.

- **In memory only.** The plugin raises the human slot count and lets the game restore the whole team at a checkpoint. It uses map-local method tables, without patching executable instructions or changing a Valve file on disk.
- **Native panels.** The extra teammate bar and the extra scoreboard rows are the game's own panels. No client resource is copied or replaced.
- **Stock rescue vehicles.** In the six stock finales, the plugin adds one or two rescue positions and attaches them to existing positions. Moving vehicles carry them.
- **Fail closed.** Windows builds check SHA-256 hashes of the game binaries. The Linux plugin verifies loaded module build IDs. On an unfamiliar build they change nothing.

Read the details in [How it works](docs/how-it-works.md).

## Safe to try

- **Nothing permanent.** The plugin restores the stock settings on shutdown. The portable launcher removes its temporary plugin when the game exits. No autoload file, no `autoexec.cfg` edit and no change to Steam launch options.
- **Verified downloads.** GitHub Actions builds each release from source. All five release files have SHA-256 checksums and GitHub build provenance. See [how to verify a download](SECURITY.md#verify-a-release).
- **Tested in the game.** CI compiles the plugins and runs the C++, Python and C# tests on each push. Game tests use a real Steam client, Windows SRCDS and Linux SRCDS. See the [test results and their limits](docs/testing.md).

## FAQ

<details>
<summary><b>Does every player need Campaign6?</b></summary>

No. A guest can join with the stock game through the developer console. The stock HUD can omit a teammate with six survivors, and Tab and the chapter summary list only four players. The launcher adds the full team displays.

</details>

<details>
<summary><b>Does it change my normal game?</b></summary>

No. Campaign6 sessions start the game with `-insecure`, so VAC is off for that session. The session is for private direct connections with people you trust. To return to regular servers, exit the game completely and start it from Steam. Campaign6 does not change Steam launch options or Valve's game files. The launcher adds one plugin file for the session and removes it when the game exits.

</details>

<details>
<summary><b>Does it work with Left 4 Dead 2, Versus or Survival?</b></summary>

No. Campaign6 supports the Campaign mode of the original Left 4 Dead (Steam app 500).

</details>

<details>
<summary><b>Can we start with fewer than five players?</b></summary>

Yes. Five or six is the team size, not a minimum. Bots fill the open slots. A friend who joins later takes over a bot.

</details>

<details>
<summary><b>Who are the fifth and sixth survivors?</b></summary>

The original game has four character models. The extra slots reuse Zoey, then Louis, so two players may look alike. Use names to tell them apart.

</details>

<details>
<summary><b>Do I need to forward a port?</b></summary>

Not on a LAN. For an Internet game, use a routed VPN or a host your friends can already reach on UDP 27015. The launchers do not change router or firewall settings.

</details>

<details>
<summary><b>What happens when Valve updates the game?</b></summary>

The version checks reject unfamiliar engine builds, and the stock game continues to work from Steam. [Report the build](https://github.com/krivokhatko/left4dead-campaign6/issues/new/choose) rather than editing the hashes.

</details>

More answers: [Troubleshooting](docs/troubleshooting.md).

## Downloads

| Download | Use it for |
|---|---|
| [**Campaign6-Windows.zip**](https://github.com/krivokhatko/left4dead-campaign6/releases/latest/download/Campaign6-Windows.zip) | Playing on Windows. Includes the launcher and client plugin. |
| [**Campaign6-…-source.zip**](https://github.com/krivokhatko/left4dead-campaign6/releases/latest) | Full source, build scripts and dedicated server tools. |
| [campaign6.dll](https://github.com/krivokhatko/left4dead-campaign6/releases/latest/download/campaign6.dll) | Standalone Windows client and listen-server plugin with HUD. |
| [campaign6_server.dll](https://github.com/krivokhatko/left4dead-campaign6/releases/latest/download/campaign6_server.dll) | Windows dedicated server plugin. |
| [campaign6_server.so](https://github.com/krivokhatko/left4dead-campaign6/releases/latest/download/campaign6_server.so) | [Linux i386 dedicated server plugin](docs/guide.md#linux-dedicated-server). |

The standalone plugins are for custom installations. Players only need the player ZIP. Both ZIPs and all three plugins have [SHA-256 checksums](https://github.com/krivokhatko/left4dead-campaign6/releases/latest/download/SHA256SUMS) and GitHub build provenance. The Windows launcher targets .NET Framework 4.8 and is not Windows code-signed. See [how to verify a download](SECURITY.md#verify-a-release).

To [build from source](docs/building.md), use Visual Studio 2022 with the x86 C++ tools and Windows SDK. Run `.\eng\build.cmd` for the plugins, or `.\eng\Package-Windows.ps1` for the complete player ZIP.

## Compatibility

Tested on Steam client **26742518** (Windows) and dedicated server **26742533** (Windows and native Linux, x86). Version checks reject unfamiliar engine builds. If a Steam update breaks compatibility, [report the build](https://github.com/krivokhatko/left4dead-campaign6/issues/new/choose) rather than editing the hashes.

Five- and six-slot teams have been exercised with bots, including a Windows Steam client connected to a Linux server. A complete campaign with six independent Steam accounts is still on the [test list](docs/testing.md#limits). A report from a full team is especially helpful.

### Remove Campaign6

**Portable launcher:** exit the game normally. The launcher removes its temporary HUD plugin. Delete the extracted folder to remove the launcher.

**Source installation:** close the game, open PowerShell in the original project folder and run `.\eng\Campaign6.ps1 -Action Uninstall`. For the standalone server, see [server removal](docs/guide.md#install-the-windows-dedicated-server).

## Documentation

| Page | Contents |
|---|---|
| [Hosting guide](docs/guide.md) | Each host mode step by step, host settings, console commands |
| [Linux dedicated server](docs/guide.md#linux-dedicated-server) | Verify the server build and load the Linux plugin |
| [Troubleshooting](docs/troubleshooting.md) | Messages and symptoms with their fixes |
| [How it works](docs/how-it-works.md) | What the plugin changes, version pins, references |
| [Build from source](docs/building.md) | Compile, install, check and remove |
| [Compatibility and tests](docs/testing.md) | Tested builds, automated checks, game tests and limits |

All pages are in the [documentation index](docs/README.md).

## Support the project

Campaign6 is free and open source. If a sixth seat saved your game night, [support development](https://donatello.to/hw-pass).

<a href="https://donatello.to/hw-pass"><img src="https://img.shields.io/badge/Donate%20on%20Donatello-%E2%99%A5-ffb000?style=for-the-badge&amp;labelColor=111c20" alt="Donate on Donatello"></a>

A game report helps as much as a donation. [Tell us](https://github.com/krivokhatko/left4dead-campaign6/issues/new/choose) the chapter, the number of human players and how many made it onto the rescue vehicle. [Contributions](CONTRIBUTING.md) and [private security reports](SECURITY.md) are welcome.

## License

[MIT](LICENSE) for the code and original artwork here. This is an independent fan project, not affiliated with or endorsed by Valve. Left 4 Dead, Steam and the game assets belong to Valve. No game files are distributed here. The game captures in the documentation show Valve's game and are not covered by the MIT license. See [implementation notes and references](docs/how-it-works.md#references-not-dependencies).
