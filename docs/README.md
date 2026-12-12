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
| [`src/`](../src) | The plugin: team rules, HUD, scoreboard, rescue positions, version pins (C++17) |
| [`windows/`](../windows) | `Campaign6.exe`, the portable launcher (C#, .NET Framework 4.8) |
| [`server/`](../server) | Host profile, welcome files and Linux server checksums |
| [`tools/`](../tools) | Build, package and server setup scripts |
| [`tests/`](../tests) | Unit tests, package checks and game smoke tests |
| `docs/` | This documentation, release notes and images |
| `*.cmd`, `Campaign6.ps1`, `Dedicated.ps1` | Entry points of the source package. They stay in the top folder so that a double-click works after you extract the ZIP. |

[Release notes](https://github.com/krivokhatko/left4dead-campaign6/releases) are on the releases page.
[`release.md`](release.md) is the text for the current release.
