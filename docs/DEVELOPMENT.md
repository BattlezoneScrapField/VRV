# Developing VRV

## Build

Install Visual Studio 2022 Build Tools with the C++ workload (MSVC x86).
BZCC supplies `ScriptUtils.h`, `AiCmds.h` and `battlezone2.lib`; they are read
from your game installation and are not distributed in this repository.

Run from PowerShell:

```powershell
$env:BZCC_DIR = 'D:\SteamLibrary\steamapps\common\BZ2R'
.\build.cmd release
.\build.cmd debug Strategy02
```

`BZCC_DIR` is required. The script finds Visual Studio through `vswhere.exe`;
set `VCVARS` to a `vcvars32.bat` path if you need a particular installation.
The release build uses x86, a static CRT (`/MT`) and `/fp:precise`.

| Output | Source |
|---|---|
| `Strategy02.dll` | `src/strategy/`, with ST options, ST Capture and MPI |
| `Instant.dll` | `src/instant/`, with the VRV skirmish engine |
| `deathmatch01.dll` | `src/deathmatch/` |
| `mpinstant.dll` | `src/mpinstant/` |
| `StratCTF.dll` | `src/stratctf/` |

Shared mission code is in `src/shared/`. VRV-owned data overrides and the
game config are in `mod/`. The installer generates AI ODFs, key bindings and
skirmish copies from the player's own installed data.

## Checks

These checks need neither BZCC nor its SDK and run in GitHub Actions under
Windows PowerShell 5.1 and PowerShell 7:

```powershell
.\tools\Test-Publishable.ps1
.\tools\Test-KeyBindings.ps1
.\tools\Test-AiOverrides.ps1
.\tools\Test-SkirmishCapacity.ps1
```

`Test-Publishable.ps1` blocks what must never reach GitHub (see
[PROVENANCE.md](PROVENANCE.md)). Turn on the hooks that run it before every
commit and push, once per clone:

```powershell
git config core.hooksPath .githooks
```

With the game installed, also check taunt coverage:

```powershell
.\tools\Test-TauntFiles.ps1 -BzDir $env:BZCC_DIR
```

To package a built release and verify its actual ZIP:

```powershell
.\tools\New-Release.ps1
.\tools\Test-Release.ps1
```

The package test expands the archive into fixture folders. It checks
checksums, x86 DLLs, Steam library discovery, required dependencies,
installation, reinstallation, junction removal and CMD exit codes. Gameplay
needs a separate manual test; see the [tester guide](TESTING.md).

## Install a local build

```powershell
.\install.cmd -BzDir $env:BZCC_DIR
.\install.cmd -BzDir $env:BZCC_DIR -Config debug
.\uninstall.cmd -BzDir $env:BZCC_DIR
```

Close the game first. Launch `VRV.bat` from the game folder and start missions
through the game menus so the shell sets races and AIP options.

Mission DLLs are searched as `missions\<name>.dll` below an added data root,
so the installer places them in `VRV\Core\Missions`. To see which DLL files
the game actually loaded:

```powershell
(Get-Process battlezone2).Modules |
    Where-Object ModuleName -like '*.dll' |
    Select-Object FileName
```

VRV writes `VRV.log` inside its profile. Close the game before copying the log.

## Multiplayer constraints

BZCC uses lockstep multiplayer: all players must run the same mission code
and reach the same state from the same inputs. Keep gameplay deterministic;
avoid branching simulation state on the local player, wall-clock time or
uninitialised memory. Preserve `/fp:precise`.

The DLLs keep the stock file names because maps select them by `dllName`
inside the `.bzn`. VRV is a config mod, and every player must load that config
and the same VRV version.

## Source origins

Read [PROVENANCE.md](PROVENANCE.md) before contributing. VSR features are
implemented from published behaviour descriptions recorded in
[BEHAVIOR_SPEC.md](BEHAVIOR_SPEC.md). Changes against the public 1.3 template
are recorded in [CHANGES.md](CHANGES.md).
