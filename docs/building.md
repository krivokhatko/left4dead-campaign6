# Build from source

[Documentation](README.md) · [Dedicated servers](dedicated-server.md) · [How it works](how-it-works.md) · [Tests](testing.md) · [Contributing](../CONTRIBUTING.md)

Players do not need a build. The [portable download](../README.md#start-playing)
includes the launcher and the client plugin. Build from source to use the
PowerShell host launcher, to run a Windows dedicated server or to change the code.

## Requirements

| To build | You need |
| --- | --- |
| Windows plugins (`campaign6.dll`, `campaign6_server.dll`) | Windows, Visual Studio 2022 with the x86 MSVC tools and a Windows SDK |
| Portable player ZIP (`Campaign6.exe` and plugin) | The line above, and MSBuild with the .NET desktop build tools |
| Linux plugin (`campaign6_server.so`) | x86-64 Ubuntu 24.04 with `g++-multilib`. See [local Linux build](#build-the-linux-plugin) |

No package manager and no network access are necessary for the Windows build.

## Build, install and check

Run these commands from the repository root in PowerShell:

```powershell
.\eng\build.cmd
.\eng\Campaign6.ps1 -Action Install
.\eng\Campaign6.ps1 -Action Check
```

`eng/build.cmd` compiles and runs the C++ tests, then builds the two DLLs into `build\`.
`Install` copies `campaign6.dll` into the Steam game and verifies the copy.
`Check` verifies the Steam build and the installed plugin.

Windows blocks PowerShell scripts by default, and scripts from a downloaded ZIP.
If PowerShell refuses to run a script, permit scripts in that window only, then
run the command again:

```powershell
Set-ExecutionPolicy -Scope Process -ExecutionPolicy Bypass -Force
```

**eng/Start Dedicated Server.cmd** does this for its own script.

Steam libraries are found from the registry and app manifest. Use
`-GameRoot '...\steamapps\common\left 4 dead'` if needed.

For the standalone server, see [install the Windows dedicated server](dedicated-server.md#install-the-windows-dedicated-server).

## Start a game from PowerShell

For LAN and password-protected Internet play, the [portable launcher](playing.md#host-a-game-from-your-pc)
is enough. With the source plugin installed, `eng/Campaign6.ps1` also lets you
choose a specific chapter or local port. **eng/Start Dedicated Server.cmd** calls `eng/Dedicated.ps1`.

```powershell
.\eng\Campaign6.ps1 -Action Menu
.\eng\Campaign6.ps1 -Players 5 -Map l4d_airport02_offices -Port 27015
.\eng\Campaign6.ps1 -Map l4d_river01_docks -Internet
```

Add `-Preview` to inspect the play command without starting a server.
The scripts start a host. To join a game, use **Campaign6.exe**. To join with
a plugin that you built, [build the portable player ZIP](#build-the-portable-player-zip)
and use its **Campaign6.exe**.

## Build the portable player ZIP

To build a portable player ZIP instead of installing the client plugin, run:

```powershell
.\eng\Package-Windows.ps1
python tests/check_package.py build/Campaign6-Windows.zip --compare-build --plugins
```

The script compiles the plugins, launcher and tests, then writes
`build\Campaign6-Windows.zip`. No Steam login is needed.
The second command verifies the ZIP against the build.

CI runs the two parts separately, with `-Step Build` and then `-Step Package`.
A [code-signing](code-signing.md) step for the launcher fits between them.

## Build the Linux plugin

On x86-64 Ubuntu 24.04, run these commands from the source directory:

```bash
sudo apt-get update
sudo apt-get install g++-multilib
bash eng/build-linux.sh
```

The script runs the C++ tests and builds `build/campaign6_server.so` for
32-bit SRCDS. It does not install the server or start a game. See the
[Linux hosting instructions](dedicated-server.md#linux-dedicated-server) and the
[optional loopback test](testing.md#native-linux-build).

## Remove

With the game closed, remove only the installed plugin:

```powershell
.\eng\Campaign6.ps1 -Action Uninstall
```

`.\eng\Dedicated.ps1 -Action Uninstall` removes the server plugin and its two welcome
files from the standalone server. It does not remove Valve's installation or the
client plugin.

Run the uninstall commands **before** you delete the `build\` folder. The folder
holds the build output, the install receipts and the dedicated server files.
The installer uses the receipts to recognize its own files.

## Build inputs

Windows, Visual Studio 2022 (x86 MSVC tools, Windows SDK) and the source here.
`eng/build.cmd` compiles and runs the C++ tests, then builds two 32-bit DLLs with
the static Microsoft runtime. No network fetch, third-party DLL, package manager, code
generator or precompiled mod library is involved. The resource compiler of the
Windows SDK adds the product name and version to each DLL. The build reads the
version from `src/launcher/Launcher.cs`.

- The game uses `left4dead\addons\campaign6.dll`.
- The separate server uses `left4dead\addons\campaign6_server.dll` in its own tree.
- There is no autoload VDF, no `autoexec.cfg` edit and no on-disk change to
  any Valve DLL or BSP.
- The launcher checks the installed DLL against the local build.
- The installer refuses to replace a different file unless it recognizes the last
  install. If you are upgrading from a separate folder, uninstall using the
  original folder first.

After a Steam update of the game, a rebuild is not sufficient.
See [version pins](how-it-works.md#version-pins).
