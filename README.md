# VRV — Vacuum Recycler Variant

VRV is an open-source set of mission DLLs for Battlezone Combat Commander (BZCC, Steam
appid 624970), aimed at playing the Vet Strat Recycler Variant (VSR) game data
with mission code that anyone can read, fix and extend.

The VSR mod ships its own closed-source mission DLLs. VRV replaces them with
code built from the public Battlezone II 1.3 DLL source and new code written
from VSR's published behavior notes. See [docs/PROVENANCE.md](docs/PROVENANCE.md)
for exactly what may and may not go into this repository.

## What VRV adds

- **Every multiplayer strat map is an Instant Action skirmish.** `install.ps1`
  turns each installed VSR strat map into an Instant Action entry named
  `[VRV] <map name>` (179 maps with the current VSR packs). It uses VSR's own
  option pages: one computer slot per available base, up to 14 on FFA maps,
  each with its own race and alliance group, the AIP set and recyclers.
- **Skirmish engine** (`src/instant/InstantMission.cpp`): FFA computers use
  teams 2-15 at the map's `Player_<team>` or `Enemy_<team>` bases; other maps
  keep teams 6-15 and can use free spawnpoints far from the human when the
  map has no labelled computer base. Alliances by group (same group =
  allies, so free-for-all and computer allies both work); per-computer AIP,
  scrap, siege/anti-assault switching and defeat; victory when every hostile
  computer has lost its recycler. Stock IA maps keep the stock behaviour.
- **Safer AIP choice**: an AIP file is used only if it exists; a set that ships
  fewer stages keeps its current plan instead of leaving the computer idle.
- **Bug fixes** in the 1.3 code base, listed in [docs/CHANGES.md](docs/CHANGES.md)
  and, for the VSR author, in [docs/BUGFIX_LIST_GBD.md](docs/BUGFIX_LIST_GBD.md).
- `VRV.log` in the profile folder says which mode ran, where each computer was
  placed and which AIP it got.

## Status

| DLL | Base | VSR behavior |
|---|---|---|
| `Strategy02.dll` | 1.3 public `Strategy02` | not yet (see [docs/BEHAVIOR_SPEC.md](docs/BEHAVIOR_SPEC.md)) |
| `Instant.dll` | 1.3 public `InstantMission` + VRV skirmish engine | VSR IA layout (`Player_1`, `Enemy_6..15`, CPU 2-10 races) done; ODF features not yet |
| `deathmatch01.dll` | 1.3 public `Deathmatch01` | not yet |
| `mpinstant.dll` | 1.3 public `MPInstant` / `StratInstant` | not yet |
| `StratCTF.dll` | 1.3 public `StratCTF` | n/a |

Release notes: [CHANGELOG.md](CHANGELOG.md) (current version in `VERSION`). What changed against the 1.3 source, file by file, is listed in [docs/CHANGES.md](docs/CHANGES.md).

## Build

Requirements: Visual Studio 2022 Build Tools with the C++ workload (MSVC x86),
and an installed copy of BZCC, which provides `ScriptUtils.h`, `AiCmds.h` and
`battlezone2.lib`.

```
build.cmd release            :: all DLLs into build\release
build.cmd debug Strategy02   :: one DLL, debug build
```

`BZCC_DIR` overrides the game folder, `VCVARS` the path to `vcvars32.bat`.

Check map capacity, text/binary wrappers, option bindings and teams-page fit:

```
powershell -NoProfile -File tools\Test-SkirmishCapacity.ps1
```

## Run locally

```
powershell -File install.ps1            :: copies build\release into <BZCC>\VRV
<BZCC>\VRV.bat                         :: starts the game with /config VRV.cfg
powershell -File install.ps1 -Uninstall :: removes everything install.ps1 created
```

The install needs the VSR workshop item and its asset packs downloaded by Steam;
the VRV folder links to them with directory junctions and puts the VRV DLLs in
front, so the game picks VRV code with VSR data. The game runs with its own
profile under `My Games\Battlezone Combat Commander\VRV` (new pilot, separate
saves and logs). The game log does not say which file a mission DLL came from;
check the running process instead:

```
(Get-Process battlezone2).Modules | Where-Object ModuleName -like '*.dll' | Select-Object FileName
```

Mission DLLs are looked up as `missions\<name>.dll` under each added directory,
which is why they live in `VRV\Core\Missions`.

Instant Action lists the generated skirmish maps as `[VRV] <map name>`; the
copies live in `VRV\Core\Missions\Instant\VRV Skirmish` and are rebuilt by
every install from the maps on that machine (nothing from VSR is
redistributed).

Start games through the shell menus. Loading a map straight from the command
line skips the shell setup (races, AIP names), so the mission has nothing to
build and ends at once.

## Multiplayer notes

BZCC runs multiplayer in lockstep: every machine runs the same DLL code on the
same inputs and must reach the same state. Never branch game state on the local
player, never read wall-clock time or uninitialised memory, and keep floating
point at `/fp:precise` (set in `build.cmd`). The DLLs keep the stock file names
because maps select their DLL by name (`dllName` inside the `.bzn`); VRV is
loaded as a config, so all players in a game load the same files.

## Layout

| Path | What |
|---|---|
| `src/shared/` | Shared mission framework from the 1.3 source, ported to the BZCC SDK |
| `src/strategy/` | `Strategy02.dll` |
| `src/instant/`, `src/mpinstant/`, `src/deathmatch/`, `src/stratctf/` | The other mission DLLs |
| `mod/` | Files installed into the game: `VRV.cfg`, later `Data/` overrides |
| `docs/` | Behavior spec, provenance rules, change log |
