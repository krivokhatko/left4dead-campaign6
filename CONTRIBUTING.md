# Contributing to Campaign6

A test with a full team is as useful as a patch. Use the [game report](https://github.com/krivokhatko/left4dead-campaign6/issues/new/choose) to tell us what happened. For security issues, follow [SECURITY.md](SECURITY.md).

New to the code? Read [how it works](docs/how-it-works.md) and [build from source](docs/building.md) first. The [documentation index](docs/README.md) lists all pages.

## Local checks

Start with a short branch from `main`. Run commands from the repository root.

| Change | Check |
|---|---|
| C++ on Windows | `.\eng\build.cmd` compiles the tests and two x86 DLLs with Visual Studio 2022. It doesn't install them. |
| Portable Windows player | `.\eng\Package-Windows.ps1` builds the plugins, runs C# launcher tests and assembles the ZIP. Verify with `python tests/check_package.py build/Campaign6-Windows.zip --compare-build --plugins`. |
| C++ on Linux | `bash eng/build-linux.sh` runs the same tests and builds the i386 SRCDS plugin. Use Ubuntu 24.04 with `g++-multilib`. |
| Windows shortcuts and host profile | `python -m unittest discover -v` (Python 3.10+, standard library). No Steam install required. |
| Game integration | See [Windows tests](docs/testing.md#run-the-game-tests-on-windows) and [Linux tests](docs/testing.md#native-linux-build). These are optional, not part of CI. |

If possible test both 5 and 6 slots, a player joining late, a chapter change and the last disconnect. For HUD changes, try 800×600 and 1280×720. Distinguish bots, split-screen players and independent Steam accounts in your report.

## Code map

- `src/plugin/campaign.hpp`, `layout.hpp`, `finale.hpp`: team rules, panel layout and rescue positions. Test changes in `tests/PluginTests.cpp`.
- `src/plugin/plugin.cpp`, `checkpoint.hpp`, `source.hpp`, `build.hpp`, `linux_build.hpp`: engine integration and build checks. Revalidate layouts on a new build. Never change hashes alone.
- `src/plugin/hud.hpp`, `scoreboard.hpp`, `transition.hpp`, `tick.hpp`: Windows UI. Guest mode must not change server rules.
- [`eng/`](eng): builds, packaging, installation and host scripts. Game tests live in [`tests/integration/`](tests/integration).
- `src/launcher/`: portable Windows launcher, Steam library detection and invite validation. Its plugin must not replace the source installation.
- `server/`: shared host profile, welcome files and Valve checksums for Linux SRCDS.

## Pull requests

Keep each change focused. Explain the player-visible effect, what you tested and what you couldn't test. Match the surrounding style and include a regression test when practical. Submit your own work under the [MIT license](LICENSE). Cite relevant sources and discuss external dependencies first. Don't commit game files, SDK dumps, built plugins, credentials, private configuration, screenshots with names or raw logs.

## Publishing a release

1. Run [Build](.github/workflows/build.yml) on the reviewed source. Both platforms compile from source on pushes to `main` and pull requests. Inspect the Linux build log and independently hash `campaign6_server.so` from the `linux-server` artifact.
2. Update the SHA-256 in [eng/linux-release.sha256](eng/linux-release.sha256) from the reviewed Linux build, the assembly version in `src/launcher/Launcher.cs` and [release notes](docs/release.md). Confirm the next CI build still matches the pin. Never take the pin from an untrusted download.
3. Push a new `vMAJOR.MINOR.PATCH` tag at that commit. The release job requires both builds from the same run, checks the tag against the launcher version, verifies the Linux digest, compares the player ZIP to the standalone client and checks plugin exports. It archives tracked source, writes `SHA256SUMS`, attests all five files and verifies their provenance before publishing.
4. Confirm the [download links](README.md#downloads) and [attestations](SECURITY.md#verify-a-release). Verify the source ZIP contains the build scripts and [Linux server checksums](server/valve.sha256).
