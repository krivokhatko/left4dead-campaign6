# Contributing to Campaign6

[![Build](https://github.com/krivokhatko/left4dead-campaign6/actions/workflows/build.yml/badge.svg)](https://github.com/krivokhatko/left4dead-campaign6/actions/workflows/build.yml)

You do not need to write code to help. A test with a full team is as useful as a patch.

| To help with | Do this |
|---|---|
| A game with five or six human players | Play, then send a [game report](https://github.com/krivokhatko/left4dead-campaign6/issues/new/choose). Tell us the chapter, the number of human players and how many reached the rescue vehicle. |
| A problem | Look in [troubleshooting](docs/troubleshooting.md) first. Then send a [game report](https://github.com/krivokhatko/left4dead-campaign6/issues/new/choose). |
| A new Steam build of the game | [Report the build](https://github.com/krivokhatko/left4dead-campaign6/issues/new/choose). Do not edit the hashes. See [version pins](docs/how-it-works.md#version-pins). |
| The code or the documentation | Read this page, then open a pull request. |
| A security issue | Follow [SECURITY.md](SECURITY.md). Do not open a public issue. |

## Start here

New to the code? Read these pages in this order:

1. [How it works](docs/how-it-works.md): what the plugin changes in the game, and the version pins.
2. [Build from source](docs/building.md): compile, install, check and remove.
3. [Compatibility and tests](docs/testing.md): supported game builds, automated checks, game tests and limits.

The [documentation index](docs/README.md) lists all pages.

To build on Windows, use Visual Studio 2022 with the x86 C++ tools and Windows SDK:

```powershell
.\eng\build.cmd             # C++ tests and both plugins
.\eng\Package-Windows.ps1   # launcher, launcher tests and the complete player ZIP
```

## Local checks

Start with a short branch from `main`. Run commands from the repository root.

| Change | Check |
|---|---|
| C++ on Windows | `.\eng\build.cmd` compiles the tests and two x86 DLLs with Visual Studio 2022. It doesn't install them. |
| Portable Windows player | `.\eng\Package-Windows.ps1` builds the plugins, runs C# launcher tests and assembles the ZIP. Verify with `python tests/check_package.py build/Campaign6-Windows.zip --compare-build --plugins`. |
| C++ on Linux | `bash eng/build-linux.sh` runs the same tests and builds the i386 SRCDS plugin. Use Ubuntu 24.04 with `g++-multilib`. |
| Windows shortcuts and host profile | `python -m unittest discover -v` (Python 3.10+, standard library). No Steam install required. |
| Documentation | `python tests/check_links.py` checks relative links, images and heading anchors in a Git checkout. CI runs it on each push. |
| Game integration | See [Windows tests](docs/testing.md#run-the-game-tests-on-windows) and [Linux tests](docs/testing.md#native-linux-build). These are optional, not part of CI. |

If possible test both 5 and 6 slots, a player joining late, a chapter change and the last disconnect. For HUD changes, try 800×600 and 1280×720. Distinguish bots, split-screen players and independent Steam accounts in your report.

## Repository layout

| Path | Contents |
|---|---|
| [`src/plugin/`](src/plugin) | Game and dedicated server plugins (C++17) |
| [`src/launcher/`](src/launcher) | Portable Windows launcher, icon, manifest and player instructions (C#, .NET Framework 4.8) |
| [`eng/`](eng) | Build, package, install and host scripts, including [Start Dedicated Server.cmd](eng/Start%20Dedicated%20Server.cmd) |
| [`server/`](server) | Shared host profile, welcome files and Valve checksums for Linux SRCDS |
| [`tests/`](tests) | Plugin, launcher, package and documentation checks |
| [`tests/integration/`](tests/integration) | Optional tests against a real game or dedicated server |
| [`docs/`](docs) | Guides, release notes and images |
| `build/` (ignored) | Compiled plugins, player ZIP, install receipts, local server and test logs |

### Code map

- `src/plugin/campaign.hpp`, `layout.hpp`, `finale.hpp`: team rules, panel layout and rescue positions. Test changes in `tests/PluginTests.cpp`.
- `src/plugin/plugin.cpp`, `checkpoint.hpp`, `source.hpp`, `build.hpp`, `linux_build.hpp`: engine integration and build checks. Revalidate layouts on a new build. Never change hashes alone.
- `src/plugin/hud.hpp`, `scoreboard.hpp`, `transition.hpp`, `tick.hpp`: Windows UI. Guest mode must not change server rules.
- `src/plugin/version.rc`: product name and version of the two DLLs. The build takes the version from `src/launcher/Launcher.cs`.
- `src/launcher/`: Steam library detection and invite validation. Its plugin must not replace the source installation.

### Documentation map

Keep each page for its reader. Put technical details in the pages for hosts and developers, not in the project home page.

| Page | Reader | Contents |
|---|---|---|
| [`README.md`](README.md) | Players | What Campaign6 is, how to start, what to know before you play |
| [`docs/playing.md`](docs/playing.md) | Players and hosts | Each option of the launcher, step by step |
| [`docs/troubleshooting.md`](docs/troubleshooting.md) | Players and hosts | Messages and symptoms with their fixes |
| [`docs/dedicated-server.md`](docs/dedicated-server.md) | Server administrators | Windows and Linux servers, host settings, console commands |
| [`docs/how-it-works.md`](docs/how-it-works.md), [`building.md`](docs/building.md), [`testing.md`](docs/testing.md) | Developers | Internals, builds, supported game builds and tests |
| [`docs/code-signing.md`](docs/code-signing.md) | Players and maintainers | Code signing policy: status, team roles and privacy policy |
| [`docs/release.md`](docs/release.md) | Maintainers | Text of the current release |

## Pull requests

Keep each change focused. Explain the player-visible effect, what you tested and what you couldn't test. Match the surrounding style and include a regression test when practical. Submit your own work under the [MIT license](LICENSE). Cite relevant sources and discuss external dependencies first. Don't commit game files, SDK dumps, built plugins, credentials, private configuration, screenshots with names or raw logs.

## Publishing a release

1. Run [Build](.github/workflows/build.yml) on the reviewed source. Both platforms compile from source on pushes to `main` and pull requests. Inspect the Linux build log and independently hash `campaign6_server.so` from the `linux-server` artifact.
2. Update the SHA-256 in [eng/linux-release.sha256](eng/linux-release.sha256) from the reviewed Linux build, the assembly version in `src/launcher/Launcher.cs` and [release notes](docs/release.md). The two DLLs take their version from the launcher. In the release notes, link to the documentation pages of the new tag and keep the line about the [code signing policy](docs/code-signing.md). Confirm the next CI build still matches the pin. Never take the pin from an untrusted download.
3. Push a new `vMAJOR.MINOR.PATCH` tag at that commit. The release job requires both builds from the same run, checks the tag against the launcher version, verifies the Linux digest, compares the player ZIP to the standalone client and checks plugin exports. It archives tracked source, writes `SHA256SUMS`, attests all five files and verifies their provenance before publishing.
4. Confirm the [download links](docs/README.md#release-files) and [attestations](SECURITY.md#verify-a-release). Verify the source ZIP contains the build scripts and [Linux server checksums](server/valve.sha256).
