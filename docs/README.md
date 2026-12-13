# Campaign6 documentation

[← Project home](../README.md)

## Play

| I want to… | Read |
| --- | --- |
| Join a friend or host a game in three steps | [Start playing](../README.md#start-playing) |
| Use every option of the launcher | [Player guide](playing.md) |
| Host for friends in other homes | [Host over the Internet](playing.md#host-over-the-internet) |
| Fix a message or a symptom | [Troubleshooting](troubleshooting.md) |
| Check a download before I run it | [Verify a release](../SECURITY.md#verify-a-release) |
| Know why the downloads are not code-signed and what Campaign6 sends | [Code signing policy](code-signing.md) |

## Run a server

| I want to… | Read |
| --- | --- |
| Keep a game online without a host player | [Dedicated servers](dedicated-server.md) |
| Use an existing Linux server | [Linux dedicated server](dedicated-server.md#linux-dedicated-server) |
| Know which settings the host applies | [Host settings](dedicated-server.md#host-settings) |

## Understand, build and contribute

| I want to… | Read |
| --- | --- |
| Know what the plugin changes in the game | [How it works](how-it-works.md) |
| Compile the plugins and the launcher | [Build from source](building.md) |
| See the supported game builds and what is tested | [Compatibility and tests](testing.md) |
| Change the code, find a file or publish a release | [Contributing](../CONTRIBUTING.md) |
| Report a vulnerability | [Security policy](../SECURITY.md) |

## Release files

Players only need the player ZIP. The standalone plugins are for custom installations.

| Download | Use it for |
| --- | --- |
| [**Campaign6-Windows.zip**](https://github.com/krivokhatko/left4dead-campaign6/releases/latest/download/Campaign6-Windows.zip) | Playing on Windows. Includes the launcher and client plugin. |
| [**Campaign6-…-source.zip**](https://github.com/krivokhatko/left4dead-campaign6/releases/latest) | Full source, build scripts and dedicated server tools. |
| [campaign6.dll](https://github.com/krivokhatko/left4dead-campaign6/releases/latest/download/campaign6.dll) | Standalone Windows client and listen-server plugin with HUD. |
| [campaign6_server.dll](https://github.com/krivokhatko/left4dead-campaign6/releases/latest/download/campaign6_server.dll) | Windows dedicated server plugin. |
| [campaign6_server.so](https://github.com/krivokhatko/left4dead-campaign6/releases/latest/download/campaign6_server.so) | [Linux i386 dedicated server plugin](dedicated-server.md#linux-dedicated-server). |

Both ZIPs and all three plugins have [SHA-256 checksums](https://github.com/krivokhatko/left4dead-campaign6/releases/latest/download/SHA256SUMS)
and GitHub build provenance. The Windows launcher targets .NET Framework 4.8
and is not Windows code-signed. See [how to verify a download](../SECURITY.md#verify-a-release)
and the [code signing policy](code-signing.md).

[Release notes](https://github.com/krivokhatko/left4dead-campaign6/releases) are on the releases page.
[`release.md`](release.md) is the text for the current release.
