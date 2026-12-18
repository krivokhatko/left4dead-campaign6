# How it works

[Documentation](README.md) · [Player guide](playing.md) · [Dedicated servers](dedicated-server.md) · [Build from source](building.md) · [Tests](testing.md)

Campaign6 is one small Source server plugin, compiled three ways, and its launchers.
It links no game SDK library, no copied engine code, no SourceMod and no Metamod.
The plugin changes the game only in memory. It restores the stock settings when
the map or the session ends.

## In short

- **In memory only.** The plugin raises the human slot count and lets the game
  restore the whole team at a checkpoint. It uses map-local method tables,
  without patching executable instructions or changing a Valve file on disk.
- **Native panels.** The extra teammate bar and the extra scoreboard rows are
  the game's own panels. No client resource is copied or replaced.
- **Stock rescue vehicles.** In the six stock finales, the plugin adds one or
  two rescue positions and attaches them to existing positions. Moving
  vehicles carry them.
- **Fail closed.** Windows builds check SHA-256 hashes of the game binaries.
  The Linux plugin verifies loaded module build IDs. On an unfamiliar build
  they change nothing.
- **Nothing permanent.** The plugin restores the stock settings on shutdown.
  The portable launcher removes its temporary plugin when the game exits.
  No autoload file, no `autoexec.cfg` edit and no change to Steam launch options.

## The parts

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

| Part | Source | Runs in | Function |
| --- | --- | --- | --- |
| `campaign6.dll` | [`src/plugin/`](../src/plugin) | `left4dead.exe` | Team rules on a listen server. HUD and scoreboard on each client that loads it. |
| `campaign6_server.dll` | [`src/plugin/`](../src/plugin) | Windows `srcds.exe` | Team rules. Compiled without VGUI or client HUD code. |
| `campaign6_server.so` | [`src/plugin/`](../src/plugin) | Linux i386 `srcds_linux` | Team rules. Compiled without VGUI or client HUD code. |
| `Campaign6.exe` | [`src/launcher/`](../src/launcher) | Windows desktop | Finds Steam, checks the game build, adds the plugin for one session, starts the game and removes the plugin on exit. |
| Source scripts | [`Campaign6.ps1`](../eng/Campaign6.ps1), [`Dedicated.ps1`](../eng/Dedicated.ps1) | PowerShell | Install, check and start a listen server or a Windows dedicated server. |

The launchers use the same [host profile](../server/campaign6.cfg).
See [host settings](dedicated-server.md#host-settings).

## Loading

- Source loads the plugin through `+plugin_load left4dead/addons/campaign6`
  (or `campaign6_server` on a dedicated server) and `ISERVERPLUGINCALLBACKS002`. It requires both `-campaign6` and `-insecure`.
- `-c6players 5` or `-c6players 6` selects the team size. The Linux server also
  accepts `-c6players 3`. The default is six. Other values stop the load. `-c6hudonly` is for a guest:
  it loads only the [team HUD and scoreboard](#team-hud-and-scoreboard).
  The launchers set these options.
- The plugin checks the [version pins](#version-pins) first. On an unknown
  build it does not load. On Windows it logs
  `[Campaign6] Unsupported game build. No changes made.`
- The plugin compares its build type with `IsDedicatedServer`. The client plugin
  does not load in SRCDS, and the server plugin does not load in the game.
- The portable launcher copies its plugin to `left4dead\addons` under a
  versioned name that includes part of the file hash. It does not replace a
  separately installed `campaign6.dll`. It removes only a file with the
  expected hash.

## Team size

- Only `mp_gamemode coop` is supported. The plugin changes the server's human
  slot count and substitutes a private copy of **that map's** game-rules method table,
  overriding only `GetMaxHumanPlayers`. This is a build-specific in-memory change.
  It does not patch executable instructions, modify another process or touch Steam
  authentication. The engine's 18 client records are left available to humans and AI.
- The host sets the upper bound and value of `survivor_limit` to the selected size,
  reports matching visible slots and permits direct connections. While active,
  it sets both bounds of `sv_visiblemaxplayers` to that size so a late config
  cannot advertise four slots while SRCDS hibernates. It also holds
  `sv_allow_lobby_connect_only` at zero so that the first direct invite
  still works after a late config. Pause or shutdown restores the original
  values, bounds and rules table.
- The plugin reads the roster four times per second. After a human is on the
  team, it waits for two matching samples on a fresh, living roster and six
  on retries or after a disconnect. It adds one bot at a time, up to the
  selected size. It waits for a free client record and never issues `sb_add`
  in the same poll as a takeover. After three failed additions it waits for
  a change such as a new arrival or room opening up in the client pool.
  Human user IDs distinguish a new guest from the person who left, even
  when the two samples have identical counts and occupied slots.
- For a new guest, the plugin uses the game's `jointeam` and `spec_next`
  commands, not a forced respawn. Dead bots count toward capacity but
  cannot start a takeover. If the last live bot dies before confirmation,
  the plugin waits for a live bot and starts again. A new or rescued
  live bot allows another attempt. The plugin compares game user IDs by
  slot so a replacement counts even when the total stays the same. An
  unchanged team does not trigger endless retries. Someone already observed
  playing on this map can go idle without being moved back by the plugin.
  Both takeover and bot filling pause during checkpoint restoration.
- L4D1 has four character models. The fifth survivor reuses Zoey and the sixth reuses Louis.
- At a safe-room transition, L4D1 saves the bots but normally stops restoring
  them when four survivors are present. A second map-local method table, on the
  survivor team, makes only that restore check stop at the selected size, including three.
  Other callers see the real count. The game restores its own saved records,
  including health and inventory, before any vacant slots need fresh bots.
  Nothing is saved by the plugin or matched by name or model.
- The SRCDS plugin allows the first remote slot to use normal bot takeover.
  On Windows, after a map has shut down and the plugin unloads, it releases any remaining
  Steamworks client context in SRCDS only if the game-server pipe is already closed.

## Team HUD and scoreboard

- A local VGUI tick receiver uses the replicated survivor roster and the indices
  already bound to the four stock teammate panels. When necessary it creates one
  more native TeammatePanel for the missing index, independent of model or name.
- The layout uses the game's proportional units and reserves room for your own
  health panel. If the teammates do not fit in one row, the bars wrap into two rows.
  If the network graph is on, the plugin moves the live graph above the HUD
  without a change to its saved position.
- During a local split-screen takeover, the game gives each local player a
  health panel and shares one strip for the other survivors. Campaign6 uses
  the four native bindings, not a second copy of the roster. Stacked views
  get two places per half; side-by-side views share the space between the
  local panels. Single-player layout resumes when the guest disconnects.
- Tab uses the scoreboard's own sorted records and one or two additional native
  SurvivorStatsPanel children. The original four-element arrays stay intact.
- The chapter summary is a separate screen. The game already formats more
  than four scores. Campaign6 supplies the missing name, score and highlight
  controls and extends the card by one row per extra survivor. The health
  strip uses the game's own row formatter for the remaining players, with the
  local player last. It stays visible while the next map replaces the roster.
- From **December 15 through January 5**, inclusive, the Windows client draws
  a Santa hat on each visible survivor, including bots. The VGUI tick checks
  the local date, so a game can cross midnight without restarting. The
  [renderer](../src/plugin/hats.hpp) uses a private model-render method table
  and the current head pose from the normal survivor draw. The [mesh](../src/plugin/hat_mesh.hpp)
  is generated once and depth-tested in the world. No model, texture file
  or server download is needed. A client without the update sees the usual game.
- No client resources are copied or replaced. The `-c6hudonly` guest path stops
  here, without binding the host rules or changing server settings.

## Rescue positions

The six shipped Campaign finales ordinarily provide four escape positions. On a stock
finale with exactly four live position entities, the plugin uses `VSERVERTOOLS001`
to add one or two more, attached to existing positions so that moving vehicles carry them.
Each new position is at the midpoint of a pair of stock positions. The plugin
selects the two shortest pairs. It checks again for the late-spawning boat and round resets. No custom map positions
are written to disk.

## Version pins

Tested with Windows client **26742518** and Windows/Linux SRCDS **26742533**,
patch **1.0.4.5**, x86.

- **Windows.** The launchers and plugins verify SHA-256 hashes for the shared engine, server
  and cvar runtime, plus the client/VGUI or dedicated host/Steam API.
  The optional hat renderer also checks `materialsystem.dll` and the model
  and material interfaces. A mismatch disables just the hats.
  The pins are in [`src/plugin/build.hpp`](../src/plugin/build.hpp).
- **Linux.** The [loopback test](../tests/integration/linux-smoke.sh) checks the executable and shared
  objects against [SHA-256 pins](../server/valve.sha256). The [plugin](../src/plugin/linux_build.hpp)
  also checks the GNU build IDs of loaded modules before using Linux-specific layouts.

A Valve update can change object layouts. If the check fails, keep playing normally
through Steam until the interfaces and offsets have been revalidated. Merely changing
the hashes is unsafe. [Report the new build](https://github.com/krivokhatko/left4dead-campaign6/issues/new/choose) instead.

The launcher does not connect to the Internet to look for updates. Its message
for an unsupported build has a link that opens the
[latest release](https://github.com/krivokhatko/left4dead-campaign6/releases/latest)
in the browser.

## Invitations

- The portable launcher accepts a Campaign6 invite (`password CODE; connect IPv4:PORT`)
  or an IPv4 address with an optional `connect` prefix and port. It does not pass
  a raw invite or an arbitrary console command to the game.
- Each Internet listen server gets a fresh disposable code. The code is
  passed to the game on its command line.
- When a host session starts with an address selected, the launcher copies
  the invite to the clipboard. **Copy invite** copies it again, also for a
  corrected address. The code does not change during the session.

## References, not dependencies

- [Valve: standalone server installation via SteamCMD](https://help.steampowered.com/en/faqs/view/5E9C-65C2-C968-98DC)
- [L4D1 dedicated server package 222840](https://steamdb.info/app/222840/depots/)
- [Steamworks client API](https://partner.steamgames.com/doc/api/steam_api) and [game-server API](https://partner.steamgames.com/doc/api/steam_gameserver)
- [L4D1 SDK interface declarations](https://github.com/alliedmodders/hl2sdk/tree/0a8e862697335b12976a124daf728c38e975e381/public)
- [L4DToolZ slot concepts](https://github.com/accelerator74/l4dtoolz/blob/662ff91cfb2fd64c49d82b9123124a6cabeadba1/l4dtoolz_mm.cpp)
- [MultiSlots discussion: joining and bot takeover](https://forums.alliedmods.net/showthread.php?t=132408)
- [Community notes on rescue entities](https://forums.alliedmods.net/showthread.php?t=326643)
- [AlliedModders listen-server plugin notes](https://wiki.alliedmods.net/Using_Metamod%3ASource_on_Listen_Servers)

The plugin is independently implemented here. No community mod binaries or Valve
assets are included. Left 4 Dead and Steam belong to Valve.
