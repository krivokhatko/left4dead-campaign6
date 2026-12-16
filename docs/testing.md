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
- [C++ tests](../tests/PluginTests.cpp): team size, checkpoint capacity, bot replacement,
  late joins, mode selection, rescue positions, duplicate and stale player indices,
  chapter summary layout and HUD spacing across five aspect ratios.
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

## Game integration

These checks require a separate game or server installation. They are not part of CI.

| Scenario | Verified behavior |
| --- | --- |
| Windows listen server | Both team sizes retained their player limit and HUD bindings after a chapter change. A local split-screen guest took over a bot and returned it on disconnect. |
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
full team. It checks the server limits, team size, a late local split-screen
guest taking over a bot, the bot returning after disconnect, and a second chapter.
It also checks the teammate bindings on both maps and the expanded Tab roster on
the second map, using a temporary, uniquely named config for the Tab key command.
The test starts the Steam game, may display its window, and exits it automatically.
It backs up the existing game config, video settings and console log, restores them
on normal exit, and keeps its private test log under ignored `build\smoke-*`.
Game logs can contain Steam IDs.

**Safe-room handoff**

```powershell
.\eng\Campaign6.ps1 -Action Checkpoint -Players 6 -Port 27176
```

Repeat with `-Players 5`. This separate loopback-only test temporarily enables
the game's test commands, sets team health to 77, moves everyone out of the
starting room and into the Subway exit, and closes the door. Unlike `changelevel`,
this exercises the game's checkpoint save and restore. The test checks the
native restore log for every bot, rejects replacement bots on Sewer and checks
both HUDs. It also requires the extra ranks to have names and scores and
their footer panels to be visible. It does not compare individual inventory items. Keep the game in
focus if possible: the test waits in game frames. Normal hosting and the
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
SRCDS on `127.0.0.1:27182`. It writes its logs to `build/linux/`.

## Limits

A bot or a split-screen guest does not exercise an independent Steam connection.
Five or six simultaneous human players, rejection of an extra player, direct play
across multiple PCs on a Windows listen server, equipment persistence through a natural safe-room transition,
and full finale escapes and credit attribution remain unverified. Counting rescue
positions does not establish who receives credit for escaping. The profile
tests check live settings, not latency improvements on a particular network.

Did you play with a full team? [Send a game report](https://github.com/krivokhatko/left4dead-campaign6/issues/new/choose).
Tell us the chapter, the number of human players and how many reached the rescue vehicle.
