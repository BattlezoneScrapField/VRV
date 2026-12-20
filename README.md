<p align="center">
  <img src="docs/assets/vrv-banner.png" alt="Vacuum Recycler Variant" width="100%">
</p>

<p align="center">
  <a href="docs/releases/v0.5.2.md"><img src="https://img.shields.io/badge/build-0.5.2%20%C2%B7%20candidate-5ce0b1?style=flat-square&amp;labelColor=101c30" alt="0.5.2 candidate"></a>
  <a href="https://gitlab.com/vacuum34/vrv"><img src="https://img.shields.io/badge/source-GitLab-fc6d26?style=flat-square&amp;labelColor=101c30" alt="Source on GitLab"></a>
  <img src="https://img.shields.io/badge/platform-Windows%20%C2%B7%20x86-8bb8ff?style=flat-square&amp;labelColor=101c30" alt="Windows x86">
</p>

<p align="center">
  <a href="https://gitlab.com/vacuum34/vrv/-/releases"><strong>Release downloads</strong></a>
  &nbsp; · &nbsp;
  <a href="docs/TESTING.md">Tester guide</a>
  &nbsp; · &nbsp;
  <a href="docs/CONTROLS.md">Controls</a>
  &nbsp; · &nbsp;
  <a href="CHANGELOG.md">Changelog</a>
  &nbsp; · &nbsp;
  <a href="https://gitlab.com/vacuum34/vrv/-/issues/new">Report a bug</a>
  &nbsp; · &nbsp;
  <a href="docs/README.ru.md">Русский</a>
</p>

VRV adds skirmish options, smarter computer opponents and new unit orders to
**Battlezone Combat Commander**, using the game data from **Vet Strat Recycler
Variant (VSR)**. Its five mission DLLs are built from the public Battlezone II
1.3 mission sources and new VRV code. You can read and build the source here.

**0.5.2 is the current local candidate: fog of war on the map radar, Defend posts that move out as the ground is held, AutoBuild that falls back to a cheaper rank, and the render speed patch on. 0.5.1 brought drivable constructors, APCs, bombers, Archers and service trucks.** Subscribe through Workshop and select VRV in Mods.
Workshop handles setup. The modern MPI path uses the engine's native
player-order history for tactical orders, settings and automation; live
two-client and late-join acceptance remain open.
Third-person settings now include surface aim rings, matching hitmarkers,
vertical aiming and a stabilized cockpit camera that follows craft roll while
hovering; death ragdolls articulate knees, elbows and a slumping neck, and an
upgraded extractor is a restoration aura for its side.
The [Workshop content inventory](workshop/CONTENT.md) explains the shipped
files, source mapping and prepared-package checksums. The old
The retired `VRV-Setup` scripts and the legacy item templates were deleted:
the repository contains no installer or setup script for players.
Historical 0.3.0 packages contain local imports and belong in the local archive.
The 0.3.17 builder excludes them; see the [content inventory](docs/LICENSING.md#local-inputs-and-the-frozen-030-baseline).

Local Hunt now offers Chaos, Group and Adaptive modes, with separate order
cohorts and complete large-force selections. Secure Pools offers Side, Mid
and Aggressive modes. The lower-right Play-page buttons open Orders or Heal
All; exclusive landing radios remember which page Escape opens.

## Start playing

You need Battlezone Combat Commander on Steam
and [VSR](https://steamcommunity.com/sharedfiles/filedetails/?id=1325933293) with
**all eight required asset packs**, including its map packs. The
[tester guide](docs/TESTING.md#you-need) lists their names and Workshop IDs.
Let Steam finish downloading them, then start and close the game once.

1. Subscribe to **[VRV](https://steamcommunity.com/sharedfiles/filedetails/?id=3820486276)**,
   VSR and all required items. Wait for Steam to finish downloading.
2. Start the game, open **Mods**, select **VRV** and let the game restart.
3. Create a VRV pilot. In Instant Action, choose a map labelled **`[VRV]`**.
   For MPI, create a multiplayer lobby and select a `[VRV] MPI` map.

VRV uses a separate pilot and saves under
`Documents\My Games\Battlezone Combat Commander\VRV`. Create a new pilot on
first launch. To remove the mod, select another mod and unsubscribe.
Your VRV profile is kept. After dependency updates, start a new mission;
the game reads the updated files automatically.

## What changes

| Feature | In the game |
|---|---|
| **More skirmishes** | 189 Instant Action maps: the 179 multiplayer strategy maps of the tested VSR packs plus vacuum34's 10 own maps, which the Workshop item carries since 0.3.9. |
| **Up to 14 computers** | FFA maps use their available bases; each computer has its own race and alliance group. |
| **Smarter opponents** | Escort, service, patrol and base-defence behaviours; flank raids, ambushes and gun towers at their pools, scaled by Difficulty ([AI tactics](docs/AI_TACTICS.md)); plus an optional named AI Commander. **Hover aces** take to the air in a fight like veteran pilots, on the enemy side and on yours; Instant Action page 2 sets each side's chance, height and timing. |
| **New orders** | Scavengers get **Find Pool**; service trucks get **Heal All**; combat craft get **Defend** (7) and **Secure Pools** (8), turrets **Defend Pools** (6). Local tactical keys need no Shift. Go To units answer incoming fire and drive on; **Ctrl+Space** suppresses the response. Hunters engage enemies they pass. |
| **Less unit management** | Your starting force takes its jobs at once, so only the recycler is yours to deploy. Automatic medic roles, scavenger jobs, repair trips and grouping by type. AutoBuild alternates independently selected Recycler/Factory units at Cap; click a producer's label to choose who starts. Both can build in parallel. Auto Pod starts on, and automatic repair defaults to 25% health. |

### Testing 0.3.17

Try several maps, different races and alliances, and two or more missions in
one game session. For multiplayer, every player needs the same VRV version
and the required VSR data. The [tester guide](docs/TESTING.md#please-test)
has the checklist and log locations.

Known limitations:

- Live two-client, late-join, resync and performance acceptance remain open;
  the static audit is in [MPI paper audit](docs/MPI_FULL_AUDIT.md).
- Tactical orders, live Esc settings, AutoBuild and automatic Service Pods
  travel through the engine's native order stream in MPI. Constructor
  `Build Empty Scout` row 6 works in IA and MPI for every stock/VSR/VRV-projected
  Constructor whose native Build list carries Empty Scout; the direct fallback
  for third-party rigs that fill all ten build slots stays IA-only. BZ2 classic
  effects are disabled with more than one player for asset parity; Killfeed
  network rows cover the local death with shared killer/weapon attribution, while
  global remote kill coverage stays out of scope until a public-visibility
  contract exists.
- See [MPI verification](docs/MPI_FIXES.md) for historical coverage and
  [release notes](CHANGELOG.md) for changes by version.

## Build and contribute

Build requirements: Visual Studio 2022 Build Tools with the C++ workload
(MSVC x86), plus an installed copy of BZCC for its SDK headers and import library.

```powershell
git clone https://gitlab.com/vacuum34/vrv.git
cd vrv
$env:BZCC_DIR = 'D:\SteamLibrary\steamapps\common\BZ2R'
.\build.cmd native
```

The five DLLs are written to `build\native`. For the developer packaging step,
set `$orderedInstalledRoots` to the installed VSR directory, the eight asset
roots in `workshop/item/Mod.ini` order, then the game's `bz2r_res` directory:

```powershell
.\tools\New-WorkshopRelease.ps1 -Source $orderedInstalledRoots
```

This creates `dist/workshop/VRV`, `dist/VRV.zip` and its SHA-256 sidecar,
plus an exact file inventory under `workshop/`. Players use Steam and the
game's Mods menu; the package contains no external installer. GitHub Actions
runs the self-contained key-binding, AI and skirmish checks on Windows
PowerShell 5.1 and PowerShell 7. Building the DLLs and testing the full package
also require the local BZCC SDK.

See [development notes](docs/DEVELOPMENT.md) for commands, source layout and
multiplayer constraints, and [CONTRIBUTING.md](CONTRIBUTING.md) for bug reports
and pull requests.

## Credits and source origins

VRV is maintained by [vacterro / vacuum34](https://gitlab.com/vacuum34).
Thanks to Nathan Mates, Ken Miller, General BlackDragon and the Battlezone II
1.3 team for the public mission sources; the VSR team (General BlackDragon,
Zero Angel (Ocelot), Feared_1 and the VSR community) for VSR; the authors of
VSR's asset and map packs and AI plans; and AI_Unit (JJ173) for BZCC Stock
Expansion ideas and attributed taunt content. Everyone is listed in
[CREDITS.md](CREDITS.md).

VSR and stock game assets are loaded from the player's installation. Source
origins are recorded in [PROVENANCE.md](docs/PROVENANCE.md); terms and
permissions in [LICENSING.md](docs/LICENSING.md). The Steam Workshop kit is
in [workshop/](workshop/README.md).
