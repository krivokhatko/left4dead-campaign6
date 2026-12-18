# Compatibility and tests

[Documentation](README.md) · [Player guide](playing.md) · [Dedicated servers](dedicated-server.md) · [How it works](how-it-works.md) · [Contributing](../CONTRIBUTING.md)

## Supported game builds

| Component | Tested platform | Steam build |
| --- | --- | --- |
| Left 4 Dead 1 (app 500) | Windows x86 | `26742518` |
| Dedicated server (app 222840) | Windows x86, Linux i386 | `26742533` |

The plugins and the launchers stop on any other build. See [version pins](how-it-works.md#version-pins).
If a Steam update breaks compatibility, [report the build](https://github.com/krivokhatko/left4dead-campaign6/issues/new/choose)
rather than editing the hashes.

Five- and six-slot teams have been exercised with bots, including a Windows
Steam client connected to a Linux server. A complete campaign with six
independent Steam accounts is still on the [test list](#limits).

## Automated checks

The [build workflow](../.github/workflows/build.yml) runs without a Steam account.
It checks launcher syntax, compiles the three plugins and runs the following tests:

- [Documentation check](../tests/check_links.py): relative links, images and
  heading anchors in the Markdown pages, and repository links in the issue
  templates. A link must point to a file that Git tracks, with the same letter case.
- [C++ tests](../tests/PluginTests.cpp): team size, checkpoint capacity, bot and guest replacement,
  late joins, dead bots, simultaneous takeovers, a full client pool, mode selection, rescue positions, duplicate and stale player indices,
  chapter summary layout, HUD spacing across five aspect ratios, the seasonal
  date boundaries and the hat mesh's vertices and indices.
- [Launcher checks](../tests/test_launchers.py): Windows shortcut arguments and
  the settings in the shared host profile.
- [Windows launcher tests](../tests/LauncherTests.cs): Steam libraries, guest and host
  arguments, password rotation, adapter selection, the invite copied at launch,
  edited invites, failed launches, the update link for an unsupported build,
  plugin identity and safe removal. The form tests use a simulated game,
  clipboard and browser.
- [Package checks](../tests/check_package.py): ZIP contents, x86 executable format,
  launcher-to-plugin hash matching, standalone DLLs, and one product name and
  version in all Windows files. On a release tag the
  workflow checks the Linux pin and verifies provenance for all five files.

See [local checks](../CONTRIBUTING.md#local-checks) for build commands.

## Reports from similar projects

Reports about other plugins, including L4D2 reports, are test cases to investigate,
not evidence that the same engine bug occurs in L4D1.

### v1.7.1 review: direct joins, bot handoff and checkpoints

| Report or changelog | What happened in Campaign6 |
| --- | --- |
| [Valve, March 2009: joining a dead survivor while another was alive](https://store.steampowered.com/oldnews/2337?l=english) | A related but different problem: v1.7.0 sent three takeover commands even with **no** live bots. The roster test now expects silence, including when the last bot dies just before confirmation. A rescue starts a fresh sequence. L4D1 still picks the bot. |
| [MultiSlots: fifth player waiting or reconnecting](https://forums.alliedmods.net/archive/index.php/t-132408-p-2.html) | After three failed additions with four humans playing, a replacement spectator in the same slot got no attempts. The regression test swaps just the game user ID and checks a new, bounded set of attempts. It also checks that a new guest gets a fresh settling period. |
| [SuperVersus: limits not updated](https://forums.alliedmods.net/printthread.php?t=92713&pp=40&page=31) and [MultiSlots: conflicting configuration](https://github.com/fbef0102/L4D1_2-Plugins/blob/master/l4dmultislots/readme.md) | The stock Linux console did not accept a direct `survivor_limit` override. But after activation, a config could set `sv_allow_lobby_connect_only 1` on a hibernating v1.7.0 server while the advertised count still looked right. The loopback test now challenges both settings for direct invites and advertised capacity on two maps, then checks that the host regains control on pause. |
| [Valve, August 2017: items lost between levels](https://store.steampowered.com/news/31278/) and [MultiSlots: missing bot equipment](https://forums.alliedmods.net/archive/index.php/t-132408-p-2.html) | The checkpoint test now gives the local survivor pain pills in Subway and checks for them in the game's restore log on Sewer, before bot restoration. This case passed. It does not verify every item or ownership across several human players. |
| [AutoTakeOver #97](https://github.com/fbef0102/L4D1_2-Plugins/issues/97) and [MultiSlots #58](https://github.com/fbef0102/L4D1_2-Plugins/issues/58) | The former describes a player already assigned by L4D2; the latter concerns competing slot plugins. Campaign6 leaves a player already on the team alone and does not load a second slot manager. |
| [Valve, November 2026: remote crash fixes](https://store.steampowered.com/news/app/500) | The current Steam client and a fresh Linux dedicated server installation matched the supported builds. No compatibility pins changed. This check is not a security assessment of Valve's fixes. |

### Earlier checks

| Report | Campaign6 assessment |
| --- | --- |
| [MultiSlots: fifth player stuck spectating](https://forums.alliedmods.net/printthread.php?t=132408&pp=40&page=12) | Reproduced two missed opportunities in the roster logic: a replacement bot with no change in the live count, and a rescue at the last confirmation. Both now allow another takeover sequence. A guest already seen playing on this map is left alone when idle. |
| [SuperVersus: extra bots and idle handoff](https://forums.alliedmods.net/printthread.php?t=92713&pp=40&page=34) | Campaign6 counts dead survivors and existing bots. It could send a fill command on the same sample as a takeover or exhaust its retries before a fifth human arrived. Tests cover both, and the full client pool. No bot is kicked to make room. |
| [SuperVersus: player limits not updating](https://forums.alliedmods.net/printthread.php?t=92713&pp=40&page=35) | A late config could make a six-slot Linux server report four while hibernating. The Linux test now tries that override, checks the actual limit on two maps and checks restoration on pause. |
| [MultiSlots: replacement bots after a chapter change](https://forums.alliedmods.net/printthread.php?t=132408&pp=40&page=12) | The safe-room test checks that the Director restores every bot instead of spawning replacements. Simultaneous remote joins during a transition and individual item ownership still need multiplayer testing. |
| [Death Toll: missing rescue positions](https://forums.alliedmods.net/showthread.php?t=326643&page=2) | Campaign6 already checks again for the late boat. Counting positions is not a test of end-credit attribution. |
| [L4DToolZ #1](https://github.com/accelerator74/l4dtoolz/issues/1) and [MultiSlots #25](https://github.com/fbef0102/L4D1_2-Plugins/issues/25): plugin startup failures | Not the same dependencies. Campaign6 uses neither SourceMod's `sv_maxplayers` lookup nor the missing bot-creation native. |

## Game integration

These checks require a separate game or server installation. They are not part of CI.

| Scenario | Verified behavior |
| --- | --- |
| Windows listen server | Both team sizes retained their player limit and HUD bindings after a chapter change. A local split-screen guest took over a bot and returned it on disconnect. |
| Seasonal hats | On No Mercy's Subway chapter, survivors wore hats in first- and third-person gameplay and both split-screen views. A guest-mode test build with a simulated local date showed no hats on Dec 14, hats on Dec 15 and Jan 5, and no hats on Jan 6, all in the same session. |
| No Mercy safe room | One Steam client and four or five bots went from Subway to The Sewer via the checkpoint. The game restored all four or five bots without replacements. With the team set to 77 HP before crossing, the local HUD showed 77 HP after loading and the bots showed matching, partially filled health bars. |
| Portable Internet host | The packaged launcher started the Steam game on loopback for five and six survivors. On Apartments and Subway, the engine password matched the copied invite and the server query reported a protected game. LAN reported no password. The launcher removed its temporary plugin on exit. |
| Windows dedicated server | One Steam client and four or five bots stayed on the survivor team across Subway and Rooftop. The respective finales had five and six rescue positions. The host profile was read back on both chapters. Both processes exited cleanly after a graceful shutdown. |
| Rejoining an empty server | After the only Windows Steam client quit, the six-slot server hibernated and reset Subway to Apartments. The client rejoined directly and five bots filled the team again. |
| Linux host profile | On local Linux SRCDS, both server sizes reported the configured values across a map change. With difficulty set only at startup, an in-game change from Hard or Impossible to Easy carried over to Rooftop. |
| Team HUD | At 800×600 the bars wrapped into two rows. At 1280×720 and 1920×1080 five teammate bars fit alongside the local health display. |
| Scoreboard | Tab displayed five or six survivor rows with names, portraits, health and medical items. |
| Between chapters | The Subway checkpoint displayed five ranks and survivor panels at 1280×720 and six at 800×600, including the local player. |
| After loading | In The Sewer, Tab showed the full roster in both runs. After closing Tab, all teammates were still on the HUD and the same bots were active. |
| Finale support | The six stock finales supported six rescue positions. Death Toll requires the boat to spawn before positions can be counted. |
| Linux direct connect | A Windows Steam client joined a password-protected six-slot Linux server. Five bots filled the team. |

## Run the game tests on Windows

Install from source first. See [Build from source](building.md). For the
dedicated server test, also [install the server](dedicated-server.md#install-the-windows-dedicated-server).

**Dedicated server and Steam client**

```powershell
.\eng\Dedicated.ps1 -Action Smoke -Players 6 -Port 27179
```

This starts two real processes on local loopback: the dedicated server and a
signed-in Steam client. Run again with `-Players 5` for the smaller team.
It checks the roster and HUD before and after changing from the Subway to the
rooftop, rescue positions and clean exits. Close previous game/server sessions
first. The test can display both windows. Logs and settings backups stay in
ignored `build\dedicated-test-*`.

**Portable launcher**

Extract the player ZIP and follow [host a game from your PC](playing.md#host-a-game-from-your-pc).
For an end-to-end check, use a second Steam account on another PC. Confirm
that a wrong code cannot join, then paste the full invite and confirm **OK**.
Check `status` and the team HUD before and after a chapter change. Exit
the host game, check that **Copy invite** is disabled on the **Host via Internet**
tab, then start again and confirm the new invite has a different password.
Do not post invites or raw logs.

**Listen server from source**

```powershell
.\eng\Campaign6.ps1 -Action Smoke -Players 5 -Port 27169
```

This runs a real game session bound to `127.0.0.1`. Use `-Players 6` for the
full team. It checks the server limits, team size and a second chapter in a
single view. The test fails if a second local player appears.
It also checks the teammate bindings on both maps and the expanded Tab roster on
the second map, using a temporary, uniquely named config for the Tab key command.
The test starts the Steam game, may display its window, and exits it automatically.
It backs up the existing game config, video settings and console log, restores them
on normal exit, and keeps its private test log under ignored `build\smoke-*`.
Game logs can contain Steam IDs.

**Optional split-screen takeover test**

`.\eng\Campaign6.ps1 -Action SplitScreen -Players 6 -Port 27169` deliberately
adds a second local player with `ss_connect`, checks takeover, then disconnects
the guest. Only this test issues the command. Neither ordinary hosting nor
joining through Campaign6 starts split screen.

**Safe-room handoff**

```powershell
.\eng\Campaign6.ps1 -Action Checkpoint -Players 6 -Port 27176
```

Repeat with `-Players 5`. This separate loopback-only test temporarily enables
the game's test commands, sets team health to 77, gives the host pain pills,
moves everyone out of the starting room and into the Subway exit, and closes
the door. Unlike `changelevel`,
this exercises the game's checkpoint save and restore. The test checks the
native restore log for every bot, rejects replacement bots on Sewer and checks
both HUDs. It also requires the extra ranks to have names and scores and
their footer panels to be visible. It checks the host's pain pills during the
restore, not every player's inventory. Keep the game in focus if possible:
the test waits in game frames. Normal hosting and the
`Smoke` test keep cheats off.

A split-screen guest is **not** a second Steam account or proof of six remote
clients. For a full network test, join with five friends, verify six humans on
team 2, play through a safe room and a rescue, and check that a seventh human
cannot join.

## Native Linux build

The [Linux build](../eng/build-linux.sh) targets Valve's 32-bit SRCDS on
x86-64 Ubuntu. See [compiler prerequisites](building.md#build-the-linux-plugin).
The [loopback test](../tests/integration/linux-smoke.sh) checks the three-, five- and six-slot limits before
and after a map change without a connected client. Use a disposable installation
of app 222840 and its SteamCMD directory on the Linux filesystem. From the source root:

```bash
bash tests/integration/linux-smoke.sh /path/to/server /path/to/steamcmd
```

The test verifies the [Valve checksums](../server/valve.sha256) before starting
SRCDS on `127.0.0.1:27182`. Use a clean server with no other plugins: the test
tries to override the advertised limit and require a lobby on both maps, then
pauses plugin 0 to check that the original settings and bounds return. It
writes its logs to `build/linux/`.

## Limits

A bot or a split-screen guest does not exercise an independent Steam connection.
Five or six simultaneous human players, rejection of an extra player, direct play
across multiple PCs on a Windows listen server, per-player inventory beyond the host's test item,
and full finale escapes and credit attribution remain unverified. Counting rescue
positions does not establish who receives credit for escaping. The profile
tests check live settings, not latency improvements on a particular network.

Did you play with a full team? [Send a game report](https://github.com/krivokhatko/left4dead-campaign6/issues/new/choose).
Tell us the chapter, the number of human players and how many reached the rescue vehicle.
