<p align="center">
  <img src="docs/media/mark.svg" width="106" alt="Campaign6 rescue badge">
</p>

<h1 align="center">Campaign6</h1>

<p align="center"><b>The original Left 4 Dead, for five or six friends.</b><br>
Nobody sits out. See every teammate’s health. Make room for everyone on the rescue ride.</p>

<p align="center">
  <a href="https://github.com/krivokhatko/left4dead-campaign6/releases/latest/download/Campaign6-Windows.zip"><img src="https://img.shields.io/badge/Download_for_Windows-Free-b8ea60?style=for-the-badge&amp;labelColor=142a31" alt="Download Campaign6 for Windows"></a>
</p>

<p align="center">
  <a href="https://github.com/krivokhatko/left4dead-campaign6/releases/latest"><img src="https://img.shields.io/github/v/release/krivokhatko/left4dead-campaign6?color=b8ea60" alt="Latest release"></a>
  <a href="LICENSE"><img src="https://img.shields.io/badge/license-MIT-63bcb2" alt="MIT license"></a>
  <a href="https://donatello.to/hw-pass"><img src="https://img.shields.io/badge/Donate-Donatello%20%E2%99%A5-ffb000" alt="Support the author on Donatello"></a>
</p>

<p align="center">
  <img src="docs/media/safe-room.svg" width="100%" alt="Illustration: a flashlight shows spray paint on a safe room wall. The paint reads SURVIVORS. The number 4 is crossed out and a red 6 is next to it. The team display shows six survivors.">
</p>

<p align="center">
  <b><a href="#start-playing">Start playing</a></b> ·
  <a href="#what-you-get">What you get</a> ·
  <a href="#good-to-know">Good to know</a> ·
  <a href="#questions">Questions</a> ·
  <a href="docs/playing.md">Player guide</a>
</p>

Five friends show up for a four-player campaign. Who sits out? **Nobody.**

Campaign6 adds a fifth and a sixth survivor to the original Left 4 Dead. Your friends join with the Steam game they already own. One download. No installer. No mod loader.

<p align="center">
  <img src="docs/media/hud-six-wide.jpg" width="100%" alt="Game capture at 1920×1080. Five teammate health bars and your own health are in one row at the bottom of the screen.">
</p>
<p align="center"><sub>A game capture, not a mock-up: six survivors at 1920×1080, with bots in the open slots. Five teammate bars are on the left and your own health is on the right.</sub></p>

## What you get

| | Left 4 Dead | With Campaign6 |
|---|---|---|
| **Survivors in a campaign** | 4 | **5 or 6**, friends or bots |
| **Teammate health bars** | 3 | **4 or 5** |
| **Scoreboard and chapter results** | 4 players | **5 or 6 players** |
| **Places on the rescue vehicle** | 4 | **5 or 6**, in all six finales |

- **Start with the friends who are online.** Five or six is the team size, not a minimum. Bots fill the open slots. A friend who joins later takes over a bot.
- **See who needs help.** Names, health and medical items of the whole team stay on screen. Hold Tab for the full roster.
- **Pick any of the six campaigns.** No Mercy, Crash Course, Death Toll, Dead Air, Blood Harvest and The Sacrifice.
- **Keep the stock game.** Supplies, difficulty and voice lines stay the same. Start Left 4 Dead from Steam and you play the stock game again.

## Start playing

You need a Windows PC and the [original Left 4 Dead](https://store.steampowered.com/app/500/) on Steam. Start the game once from Steam, then close it. Keep Steam open and signed in.

### Join a friend

1. [Download **Campaign6-Windows.zip**](https://github.com/krivokhatko/left4dead-campaign6/releases/latest/download/Campaign6-Windows.zip) and select **Extract All**.
2. Open **Campaign6.exe** in the extracted folder.
3. Paste the invite from your friend and select **Join campaign**.

If the game shows a password that is already filled in, click **OK**. The game detects the team size automatically.

### Host a game

1. Open **Campaign6.exe**. Select **Host on LAN** if your friends are on your home network. Select **Host via Internet** if they are not, and type your public IPv4 address.
2. Pick a campaign and a team of five or six. The team includes you. Then start the game.
3. The launcher copies the invite when the game starts. Paste it into a message to your friends. They can join when the map has loaded.

| Join a game | Host a game |
|---|---|
| <img src="docs/media/launcher-join.png" alt="Campaign6 launcher, Join a game tab, with the Server invite field"> | <img src="docs/media/launcher-internet.png" alt="Campaign6 launcher, Host via Internet tab, with a campaign, a team of six and a public address"> |

**Friends in a different home?** They must be able to reach your PC on UDP port 27015. Usually this means port forwarding on your router. The launcher makes a new password for each Internet game and puts it in the invite. It does not change your router or firewall. See [host over the Internet](docs/playing.md#host-over-the-internet).

## Good to know

- **Original Left 4 Dead only.** Campaign6 is for the Campaign mode of the first game. It does not support Left 4 Dead 2, Versus or Survival.
- **Private games with friends.** You connect directly with an invite. Campaign6 does not use public matchmaking or the Steam lobby.
- **VAC is off in a Campaign6 session.** The launcher starts the game with `-insecure`. Play only with people you trust. To return to regular servers, exit the game completely and start it from Steam.
- **Nothing stays behind.** Campaign6 does not change Valve's game files or your Steam launch options. The launcher adds one plugin file for the session and removes it when the game exits.
- **New project.** So far, the larger team is tested with one Steam player and bots in the other slots. A complete campaign with five or six human players is not yet verified. [Tell us](https://github.com/krivokhatko/left4dead-campaign6/issues/new/choose) how your game went.

## Questions

<details>
<summary><b>Does every player need Campaign6?</b></summary>

No. A guest can join with the stock game through the developer console. But the stock screens are made for four players: the HUD can omit a teammate, and Tab and the chapter summary list only four players. The launcher adds the full team displays. See [join without Campaign6](docs/playing.md#join-without-campaign6).

</details>

<details>
<summary><b>Is it safe to run?</b></summary>

GitHub Actions builds each release from the public source in this repository. Each download has a SHA-256 checksum and GitHub build provenance, so you can [verify a download](SECURITY.md#verify-a-release) before you run it. The launcher is not Windows code-signed yet. See the [code signing policy](#code-signing-policy). If you prefer not to run unsigned programs, review and [build the source](docs/building.md).

</details>

<details>
<summary><b>Windows shows “Windows protected your PC”. What now?</b></summary>

Windows can show this message for a downloaded program that is not code-signed. First make sure that the ZIP came from the [official release page](https://github.com/krivokhatko/left4dead-campaign6/releases/latest). You can also [verify the download](SECURITY.md#verify-a-release). Then select **More info** and **Run anyway**. Do not disable your antivirus to run Campaign6.

</details>

<details>
<summary><b>Does it change my normal game?</b></summary>

No. Campaign6 does not change Steam launch options or Valve's game files. A Campaign6 session starts the game with `-insecure`, so VAC is off for that session. The session is for private direct connections with people you trust. To return to regular servers, exit the game completely and start it from Steam.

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

Not on a LAN. For an Internet game, yes, unless your friends can already reach your PC on UDP port 27015. The launcher does not change router or firewall settings.

</details>

<details>
<summary><b>Does it work with Left 4 Dead 2, Versus or Survival?</b></summary>

No. Campaign6 supports the Campaign mode of the original Left 4 Dead (Steam app 500).

</details>

<details>
<summary><b>What happens when Valve updates the game?</b></summary>

Campaign6 checks the version of the game before it changes anything. If the launcher shows **Unsupported Steam build**, it starts nothing, and the stock game continues to work from Steam. The message has a link to the newest [Campaign6 release](https://github.com/krivokhatko/left4dead-campaign6/releases/latest). If there is no new release, [report the build](https://github.com/krivokhatko/left4dead-campaign6/issues/new/choose).

</details>

<details>
<summary><b>How do I remove Campaign6?</b></summary>

Exit the game normally. The launcher then removes its temporary plugin. Delete the extracted folder to remove the launcher. There is no installer and nothing else to clean up.

</details>

Something does not work? Find the message or the symptom in [Troubleshooting](docs/troubleshooting.md).

## More

| I want to… | Read |
|---|---|
| Use every option of the launcher | [Player guide](docs/playing.md) |
| Fix a message or a symptom | [Troubleshooting](docs/troubleshooting.md) |
| Run a server that stays online without me | [Dedicated servers](docs/dedicated-server.md) for Windows and Linux |
| Know what Campaign6 changes in the game | [How it works](docs/how-it-works.md) |
| Build it, test it or change it | [Contributing](CONTRIBUTING.md) |

All pages and release files are in the [documentation index](docs/README.md).

## Support the project

Campaign6 is free and open source. If a sixth seat saved your game night, [support development](https://donatello.to/hw-pass).

<a href="https://donatello.to/hw-pass"><img src="https://img.shields.io/badge/Donate%20on%20Donatello-%E2%99%A5-ffb000?style=for-the-badge&amp;labelColor=111c20" alt="Donate on Donatello"></a>

A game report helps as much as a donation. [Tell us](https://github.com/krivokhatko/left4dead-campaign6/issues/new/choose) the chapter, the number of human players and how many made it onto the rescue vehicle. [Contributions](CONTRIBUTING.md) and [private security reports](SECURITY.md) are welcome.

## Code signing policy

Campaign6 releases are not code-signed yet. Signing starts when the SignPath Foundation accepts the project. For signed releases: free code signing provided by [SignPath.io](https://signpath.io/), certificate by [SignPath Foundation](https://signpath.org/). The full [code signing policy](docs/code-signing.md) has the team roles and the privacy policy.

## License

[MIT](LICENSE) for the code and original artwork here. This is an independent fan project, not affiliated with or endorsed by Valve. Left 4 Dead, Steam and the game assets belong to Valve. No game files are distributed here. The game captures in the documentation show Valve's game and are not covered by the MIT license. See [implementation notes and references](docs/how-it-works.md#references-not-dependencies).
