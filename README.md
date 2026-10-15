<p align="center">
  <img src="docs/assets/vrv-banner.svg" alt="VRV — Vacuum Recycler Variant for Battlezone Combat Commander" width="100%">
</p>

<p align="center">
  <a href="https://github.com/vacterro/vacuum_recycler_variant/releases/tag/v0.0.1"><img src="https://img.shields.io/badge/release-0.0.1%20%C2%B7%20test-5ce0b1?style=flat-square&amp;labelColor=101c30" alt="0.0.1 test release"></a>
  <a href="https://github.com/vacterro/vacuum_recycler_variant/actions/workflows/checks.yml"><img src="https://github.com/vacterro/vacuum_recycler_variant/actions/workflows/checks.yml/badge.svg" alt="PowerShell checks"></a>
  <img src="https://img.shields.io/badge/platform-Windows%20%C2%B7%20x86-8bb8ff?style=flat-square&amp;labelColor=101c30" alt="Windows x86">
</p>

<p align="center">
  <a href="https://github.com/vacterro/vacuum_recycler_variant/releases/download/v0.0.1/VRV-0.0.1.zip"><strong>Download 0.0.1</strong></a>
  &nbsp; · &nbsp;
  <a href="docs/TESTING.md">Tester guide</a>
  &nbsp; · &nbsp;
  <a href="CHANGELOG.md">Changelog</a>
  &nbsp; · &nbsp;
  <a href="https://github.com/vacterro/vacuum_recycler_variant/issues/new/choose">Report a bug</a>
  &nbsp; · &nbsp;
  <a href="docs/README.ru.md">Русский</a>
</p>

VRV adds skirmish options, smarter computer opponents and new unit orders to
**Battlezone Combat Commander**, using the game data from **Vet Strat Recycler
Variant (VSR)**. Its five mission DLLs are built from the public Battlezone II
1.3 mission sources and new VRV code. You can read and build the source here.

**0.0.1 is the first public test release.** Installer and data-generation checks
pass; gameplay reports across maps and modes are welcome.

## Start playing

You need Battlezone Combat Commander on Steam, Windows PowerShell 5.1 or later,
and [VSR](https://steamcommunity.com/sharedfiles/filedetails/?id=1325933293) with
**all eight required asset packs**, including its map packs. The
[tester guide](docs/TESTING.md#you-need) lists their names and Workshop IDs.
Let Steam finish downloading them, then start and close the game once.

1. Download **[VRV-0.0.1.zip](https://github.com/vacterro/vacuum_recycler_variant/releases/download/v0.0.1/VRV-0.0.1.zip)** from the release assets.
2. Extract the complete archive outside the game's `VRV` folder.
3. Open the extracted `VRV-0.0.1` folder and run **`install.cmd`**.
4. Start Steam, then run **`VRV.bat`** from the game folder. In Instant Action,
   choose a map labelled **`[VRV]`**.

The installer finds the game through Steam. You can also select its folder:

```powershell
.\install.cmd -BzDir "D:\SteamLibrary\steamapps\common\BZ2R"
```

VRV uses a separate pilot and saves under
`Documents\My Games\Battlezone Combat Commander\VRV`. Create a new pilot on
first launch. To remove the mod, close the game and run `uninstall.cmd`.
Your VRV profile is kept. Reinstall after a VSR update to regenerate maps and
AI settings from the updated files.

## What changes

| Feature | In the game |
|---|---|
| **More skirmishes** | Installed multiplayer strategy maps become Instant Action maps: 179 with the tested VSR packs. |
| **Up to 14 computers** | FFA maps use their available bases; each computer has its own race and alliance group. |
| **Smarter opponents** | Escort, service, patrol and base-defence behaviours, plus an optional named AI Commander. |
| **New orders** | Scavengers get **Find Pool**; service trucks get **Heal All**. Go To units answer incoming fire; **Ctrl+Space** gives a forced Go To. |
| **VSR modes** | Strategy options, ST Capture, MPI, portals, attached weapons and Cerberi Demon carriers. Feature status is tracked in the [behaviour spec](docs/BEHAVIOR_SPEC.md). |
| **Mission fixes** | Fixes to the public 1.3 mission code, with [changes by file](docs/CHANGES.md) and [bug notes](docs/BUGFIX_LIST_GBD.md). |

### Testing 0.0.1

Try several maps, different races and alliances, and two or more missions in
one game session. For multiplayer, every player needs the same VRV version
and the required VSR data. The [tester guide](docs/TESTING.md#please-test)
has the checklist and log locations.

Known limitations:

- Reactive Go To is disabled in network games.
- Heal All uses command slot 6, where the engine puts Hunt.
- Saves from earlier test builds are incompatible; start a new game.
- Some VSR behaviours still need gameplay coverage. See the
  [behaviour spec](docs/BEHAVIOR_SPEC.md) and [release notes](CHANGELOG.md).

## Build and contribute

Build requirements: Visual Studio 2022 Build Tools with the C++ workload
(MSVC x86), plus an installed copy of BZCC for its SDK headers and import library.

```powershell
git clone https://github.com/vacterro/vacuum_recycler_variant.git
cd vacuum_recycler_variant
$env:BZCC_DIR = 'D:\SteamLibrary\steamapps\common\BZ2R'
.\build.cmd release
```

The five DLLs are written to `build\release`. To create and verify a player package:

```powershell
.\tools\New-Release.ps1
.\tools\Test-Release.ps1
```

The package includes an installer, tester notes, documentation and payload
checksums; `dist\VRV-0.0.1.zip.sha256` identifies the archive. GitHub Actions
runs the self-contained key-binding, AI and skirmish checks on Windows
PowerShell 5.1 and PowerShell 7. Building the DLLs and testing the full package
also require the local BZCC SDK.

See [development notes](docs/DEVELOPMENT.md) for commands, source layout and
multiplayer constraints, and [CONTRIBUTING.md](CONTRIBUTING.md) for bug reports
and pull requests.

## Credits and source origins

VRV is maintained by [vacterro / vacuum34](https://github.com/vacterro).
Thanks to the Battlezone II 1.3 team for the public mission sources, the VSR
team (General BlackDragon, Feared_1 and others) for VSR, and AI_Unit (JJ173)
for BZCC Stock Expansion ideas and attributed taunt content.

VSR and stock game assets are loaded from the player's installation. Source
origins and upstream terms are recorded in [PROVENANCE.md](docs/PROVENANCE.md)
and [CREDITS.md](CREDITS.md).
