# Campaign6 documentation

[← Project home](../README.md)

## Play and host

| I want to… | Read |
| --- | --- |
| Join a friend or host on LAN, VPN or the Internet | [Quick start](../README.md#quick-start) |
| Choose a host mode and run it | [Hosting guide](guide.md) |
| Use an existing Linux server | [Linux dedicated server](guide.md#linux-dedicated-server) |
| Know which settings the host applies | [Private Campaign settings](guide.md#private-campaign-settings) |
| Fix a message or a symptom | [Troubleshooting](troubleshooting.md) |
| Verify a download | [Verify a release](../SECURITY.md#verify-a-release) |

## Build and understand

| I want to… | Read |
| --- | --- |
| Compile the plugins and the launcher | [Build from source](building.md) |
| Know what the plugin changes in the game | [How it works](how-it-works.md) |
| See what is tested and what is not | [Compatibility and tests](testing.md) |
| Change the code or publish a release | [Contributing](../CONTRIBUTING.md) |
| Report a vulnerability | [Security policy](../SECURITY.md) |

## Repository layout

| Path | Contents |
| --- | --- |
| [`src/launcher/`](../src/launcher) | Portable Windows launcher, icon, manifest and player instructions (C#, .NET Framework 4.8) |
| [`src/plugin/`](../src/plugin) | Game and dedicated server plugins: team rules, HUD, scoreboard, rescue positions and version checks (C++17) |
| [`eng/`](../eng) | Build, package, install and host scripts, including [Start Dedicated Server.cmd](../eng/Start%20Dedicated%20Server.cmd) |
| [`server/`](../server) | Shared host profile, welcome files and Linux server checksums |
| [`tests/`](../tests) | Plugin, launcher and package checks |
| [`tests/integration/`](../tests/integration) | Optional tests against a real game or dedicated server |
| `docs/` | Guides, release notes and images |
| `build/` (ignored) | Compiled plugins, player ZIP, install receipts, local server and test logs |

[Release notes](https://github.com/krivokhatko/left4dead-campaign6/releases) are on the releases page.
[`release.md`](release.md) is the text for the current release.
