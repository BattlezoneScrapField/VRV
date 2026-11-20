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

### The complete suite

`tools/Test-TacticalOrders.ps1` runs every check script (CI and SAIPEN's
declared suite). Each script runs in its own PowerShell process, up to the
number of logical processors at a time, longest first by the last run's times
(`build/test-suite/times.json`). The MSVC environment is loaded once; the
scripts' `VCVARS` points to a shim that keeps it. The first failing script
stops the run, and its output is printed last. Every script's own debug and
release builds and checks are unchanged. Options:

| Option | What it does |
|---|---|
| `-NoFailFast` | run everything and print every failure |
| `-Serial` | one script at a time, the old order |
| `-Only <script>` | just the named scripts (`Test-Terrain.ps1`) |
| `-List` | the scripts whose inputs changed since the last green run, then stop |
| `-Affected` | run only those scripts |

A script's inputs are the files it or its fixtures name, followed through
`#include` (`build/test-suite/stamp.json`, written by a green run). Scripts
that read whole folders (package, maps, catalogue) always count as affected.
Before a long run, use `-List` / `-Affected`. A fixture that cuts a function
out of `DllBase.cpp` or counts a table's rows fails on the first changed name.

Times (T-651, 16 logical processors): one at a time 982 s; in parallel about
2-3 min. `Test-Terrain.ps1` reads every version 5 `.ter` of the game and the
Workshop (969 files, 15 GB) in up to 8 lists at once, each copy checked once.
`Test-PackageData.ps1` runs as two entries, `-Builder release` and
`-Builder native`. A script that writes a file under `vrv/` must leave an
unchanged file alone (`Get-GamePrefs.py`): other scripts may be reading it.
A green run writes nothing else there.

### Native command ABI

`build.cmd` runs `tools/Test-EngineCommandInput.ps1` before compiling any DLL.
The complete CI suite runs the same guard in both PowerShell environments.
It builds and executes the actual x86 trampoline using debug flags and the
production `/O2 /Oy- /MT /D NDEBUG` flags. The test includes callbacks returning
false and true in AL with deliberately nonzero upper EAX bytes, alongside
native submenu dispatch, register/FP preservation, install and removal checks.
Any failure stops the build; do not replace this with a source-text check.

T-327 recurred because the old fixture compiled only without optimization.
That build cleared upper EAX bytes while the release callback could leave them
set. The bridge's `test eax,eax` then treated false as handled and swallowed
native command input. A `bool` result requires `test al,al`; compiler-visible
`false` alone does not prove the assembly bridge observes false. For later
input fixes retain a behavioral red control on the preimage, the release
configuration, and separate physical-key acceptance in the installed game.

`tools\Test-Hunt.ps1` executes the production Hunt controller with 512/2048-unit
selections, independent cohorts, tactical roles, repair and stalled-attack
recovery, and save/handle conversion. It needs MSVC but no game SDK.

`tools\Test-ClassicWrecks.ps1` executes the production wreck callbacks with
flight, terrain bounce, downhill rolling, multiple wrecks and reconstructed
save/join fixtures at 10/20/30/60 TPS. Box fixtures check sideways/nose contact,
scaled and off-centre models, corner clearance throughout rotation, contact
torque and energy dissipation. It needs MSVC but no game SDK; rendered model
contact, native object collision and the final explosion need an in-game check.
The same fixture runs the explosion's sound wave (`ExplosionWave.h`,
[EXPLOSION_WAVE.md](EXPLOSION_WAVE.md)) with a moving and turning camera. In
the game the scenario is `wave`: craft killed round the player at known
distances and sides, VRV.log's `Wave:` lines say when and from where each was
heard, and the kill lines carry the wall clock to find them in a recording of
the speakers (`.saipen/evidence/T-491/harness`).

These checks need neither BZCC nor its SDK and run in GitHub Actions under
Windows PowerShell 5.1 and PowerShell 7:

```powershell
.\tools\Test-Publishable.ps1
.\tools\Test-KeyBindings.ps1
.\tools\Test-AiOverrides.ps1
.\tools\Test-SkirmishCapacity.ps1
.\tools\Test-MpiPreset.ps1
.\tools\Test-MpiMapFiles.ps1
.\tools\Test-EscapeMenu.ps1
```

With MSVC Build Tools, also run `tools\Test-MpiRules.ps1` (no game SDK
required). It executes the production group/spawn policy and the mission's
actual state-transfer/handle-conversion methods against a byte-buffer SDK
shim. It also executes slider normalization and command-panel transitions,
and checks local-input boundaries. These fixtures do not verify the game's
keyboard dispatch, rendered panel or two-client synchronization.

`tools\Test-Defense.ps1` executes production Defend and Secure Pools methods
against cliff, slope, hostile base, guarded pool and interrupted-route fixtures.
It checks safe fallback orders and preserves manual turret commands, including
the base-anchor scan used when the engine's team slot is not filled yet and
the widened post alarm. These fixtures verify decisions; engine pathfinding
still needs an in-game check.

`tools\Test-LocalMaps.ps1` checks the local map pack in `mod\Data\Maps` and,
when a VRV install is found, that every map in it reaches `Core\Maps` and is
listed for Instant Action and MPI. With `-AddonDir` it also checks the profile
overlay. Git never tracks the pack (see [PROVENANCE.md](PROVENANCE.md)); a
clone without it skips the check.

Since 0.3.9 the native Workshop item ships the ten maps listed by
`tools\Get-PackageData.ps1 -OwnedMaps` in `Maps\Missions\Multiplayer\vacuum34`
(the multiplayer list only sees BZN files under `missions\multiplayer`). The
`Maps` folder is mounted after the stock resources and before `Catalogue`;
`New-WorkshopItem.ps1 -Native` lists the maps in the catalogue and refuses to
build without them. Copy the pack into
`mod\Data\Maps` (`tools\Sync-LocalMaps.ps1`) before a Workshop release.

`tools\Install-LocalMaps.ps1` puts the pack into the VRV profile's `addon`
folder, which both configs mount first. With 0.3.9 or later from Workshop it
is not needed: remove an old overlay with `-Remove`, or the maps are listed
twice in multiplayer.

`tools\Test-Automation.ps1` executes the production AutoBuild/Auto Pod and
IA mirror-race color and Jammer methods with missing/restored producers,
parallel/alternating Cap production, manual Off, interval scheduling, native
Jammer team filters and multiple hostile/allied CPU groups. Base AIP fixtures
check logical fronts, explicit map anchors, original plan semantics and local
projection budgets; `-AipSource <directories>` checks installed AIP inventories.

`tools\Test-Preferences.ps1` executes the production settings, local preference
file and HNT5/HNT6 save readers against restart, paused-edit and independent
save fixtures, including Hover Aces and the multiplayer file-write boundary.

`tools\Test-Scavenger.ps1` executes autonomous pool selection through the
actual approach and deploy methods. It checks reservations, occupied pools,
danger, disabled autonomy and retained Hold/Go To/Follow orders.

`tools\Test-ObjectScan.ps1` executes shared enemy searches with reordered
object lists and independently remapped handles. It verifies nearest/random
target agreement, random draw counts and coincident-target handling. A
presence-only query keeps coincident hostiles dangerous without choosing an
ambiguous object identity. These are component checks; two-client engine
acceptance remains separate.

`tools\Test-Terrain.ps1` compiles the editor's Mirror and Shape code
(`TerrainFile.h`, `TerrainShape.h`, `EditorTerrain.h`) in the debug and the
release build and runs it without the game: the .ter file, every symmetry,
the shape filters and each button pressed on a stand-in for the game. With
the game installed, every version 5 .ter of the game and its Workshop items
must read and write back byte for byte. The runs in the game are the test
DLL's scenarios (`EditorTerrainTest.cpp`, `VRV_SCENARIO`): `editormirror`
(save, mirror, restart, Relief, Undo on a test map) and `editorobjects`
(objects built, mirrored, undone, mirrored again, saved and restarted).

`tools\Test-HudBoxes.ps1` runs the objective box's and the scoreboard's
switches (`HudBoxes.h`: the profile's `VRV-boxes.txt`, the copies of
`bzgame_info.cfg` and `bzgame_stats.cfg` for `addon\VRV Boxes`) in the
debug and the release build, on the game's own `bzgame_stats.cfg`: every
part of its StatsPanel is under one switch and only those parts move. It
checks the pages' radios and the Screen page's note that a switch counts
from the next start. In the game the scenario is `boxes`
(`HudBoxesHost.cpp`, local and network games): an objective added and the
scoreboard's parts shown, then both switches set to `VRV_BOXES_SET` (off or
on); the next start shows the result.

`tools\Test-Crosshair.ps1` runs the crosshair packs' code (`Crosshair.h`:
the reticles, each pack's file names and the reticles it leaves to the game,
the profile's `VRV-crosshair.txt`) in the debug and the release build,
builds every pack again from `crosshair\<pack>\*.png`
(`tools\New-CrosshairPack.ps1`, about 20 s for 26 packs) and wants the
very bytes the item carries, previews too, and the hashes each pack's
section of `crosshair\SOURCES.md` records, and checks the VRV Crosshair page
(a radio a pack, the sheets now, a preview window `Pick<N>` a pack, Reset to
default), its button on VRV Screen, the variable and the DLL's wiring. In
the game the scenario is `crosshair` (`CrosshairHost.cpp`): a screenshot of
the flight, the page opened, the pack set to `VRV_CROSSHAIR_SET` (a pack's
name, or `reset` for the Reset button's command); VRV.log names the preview
shown; the next start shows the pick. An IFace image is drawn as the control's background in
its colour group: `Style("TRANSPARENT")` hides it (seen: no sheets), the
page uses the game's own `GROUPICON`.

Crosshair size (T-505) adds `vrv.crosshair.size` (1..12, default 4), stored
as `size 25` through `size 300` after the existing pack line; old pack-only
files retain 100%. `CrosshairSize.h` scales the reticle records of the
game's physical `bz2r_res/interface/sprite.stb`: U/V/W/H/TW/TH together
preserve normalized UVs while changing the drawn extent. At 100% the
override is removed. Source PNGs ship alongside each pack's original DDS
and are decoded through Windows WIC; the game's physical BC1/BC3 DDS
files supply stock and omitted sheets, bypassing previous generated
overrides. One nearest-neighbour pass makes an uncompressed, single-mip
RGBA DDS at the effective HUD size, preserving the source's colour space.
The same sampler makes cropped Minigun previews in an owned RuntimeSession
(the game-start Minigun and the picked pack's twelve sizes; another pack
makes another session); its stream is unmounted before the mission's
runtime files are released. The Esc menu draws every window menu-scaled, a
unit `min(width / 640, height / 480)` pixels (2.1979 at 1914x1055), and a
window loaded with `IFace_ExecScaled(..., false)` hudScale times bigger
again (4.4 there): the preview window and the remade page are both loaded
menu-scaled. IFace draws `Image()` with nearest texels, so the Minigun's
control is the nearest whole menu units to its flight pixels
(`CrosshairSize.h PreviewSpot`, within half a unit). `Image()` coordinates
count texels: when the game started with resized sheets, the page is made
again once a mission with their side in place of 512 for the Now row.
The generated-file marker captures the game-start selection before a new
projection overwrites it. Test-Crosshair executes all 12 factors at five
HUD scales, checks every output pixel, DDS round trips, sprite UVs and
preference migration in debug and release. The live scenario additionally
accepts `VRV_CROSSHAIR_SIZE` as a percentage.

Colours (T-508, `CrosshairColour.h`) put the reticles and the mouse cursor
in a colour: `vrv.crosshair.colour.*` and `vrv.crosshair.cursor.*` (`mode`
0 as drawn, 1 Hue, 2 Colorize; `hue` 0..359, `sat`, `light` 0..100), stored
as `colour m h s l` and `cursor m h s l` after the size line (files without
them: as drawn). Hue turns each pixel's HSV hue (white stays white),
Colorize gives every pixel the hue at the saturation (the owner's white
reticles take it); both scale the value by light, alpha stays. The game
shows a UNORM picture's colours sRGB encoded (it takes them as linear; a
UNORM 0 170 255 was 0 213 255 on the screen) and an sRGB picture's as they
are, so the tint works on the colours as shown and its sheet is sRGB
(`CrosshairSize.h Colour`): in flight Colorize 200 of pack 0.6 is the
computed colour texel for texel. A coloured sheet is made at the flight's
size as a resized one is (`Resized`), the sprite table only for another
size. The cursor (`cursor.dds` beside the reticles in `addon\VRV
Crosshair`) is made from VRV Extras' Basic Cursor copy when that switch is
on, else from the game's `baked\UI\cursor.dds`; VRV Extras leaves its own
copy out while ours is there (`Extras.h LeaveTaken`) and makes it again
once the colour is plain. A slider's value counts after `kSETTLE_TICKS`
unchanged UI ticks. The page's colours share the packs' place as a second
tab (`vrv.crosshair.tab`, `CrosshairHost.cpp ShowTab`); the After box shows
the Minigun and the cursor (`CursorSpot`, bottom right) in the picked
colours. The page is 373 units high as VRV Orders is: at 395 its title
touched the Esc menu's Play tab; Test-Crosshair wants no taller page and
no two controls of a tab overlapping. The scenario sets
`VRV_CROSSHAIR_TINT` and `VRV_CURSOR_TINT` (`mode,hue,sat,light`), shows
the colours' tab, and VRV.log has `TEST crosshair colours`.

`tools\Test-Extras.ps1` runs the extras' code (`Extras.h`: the switches,
VRV's list `vrv_extras.txt` as the DLL reads it, the silent sounds VRV
writes, the profile's `VRV-extras.txt`) in the debug and the release build,
builds the copies again from `extras\` (`tools\New-Extras.ps1`, about 2 s)
and wants the very bytes the item carries, each of Less Sound's 477 silent
sounds in the shape it was published, Basic Cursor's arrow tip on the
hotspot in all 16 frames, an old icon's pixels as its TGA has them, and the
hashes `extras\SOURCES.md` records; then the VRV Extras page, its button on
VRV Screen, the variables and the DLL's wiring. The page (T-495) is cards of
vacuum34's mods on two tabs, each with the picture the owner made for its
Workshop page (`tools\New-ModPreviews.ps1`: from `___vacuum34` into
`extras\previews\<key>.png`, 256 x 256, and `mod\Data\Previews`, BC7 sRGB
with every mip; without the owner's folder the kept PNGs make them again);
the cards are `$ExtrasCards` in `New-InstantPages.ps1`, a switch's choices,
the radar styles (`vrv.extras.radar`, HudTuner PickFromPage), the boxes,
the crosshair page and the map pack. Test-Extras wants a card for every
choice, every picture's shape, the controls inside their pages and
`extras\FOLDER.md` naming every entry of the owner's folder. In the game the
scenario is `extras` (`ExtrasHost.cpp`): four units of the player's for the
group icons, a screenshot of the flight, the page opened on each tab, the
switches set to `VRV_EXTRAS_SET` (`all`, `reset`, `none` or
`<switch>=<choice>,...`, also `radar=`, `objective=`, `stats=`); VRV.log
counts VRV's copies; the next start shows the choices (the main menu for
Blackout Background and Basic Cursor: the game draws its cursor itself, so a
screenshot has it).

BZ1 User Interface (T-496) is a whole HUD: `extras\bzui` keeps BZui's
folders, `tools\Import-BZui.py` makes it again from a new published copy
(`python -I tools\Import-BZui.py <addonAssets> <2.0.185 bz2r_res> <2.0.206
bz2r_res>`), and Test-Extras checks `extras\bzui.tsv` against every file,
that no 2.0.206-only call is left (`control.base.health`, `KeyName()`, the
radar camera), and that `extras\bzui` is publishable (the multiplayer game
pages carry the studio's header: they stay the game's own). Two of VRV's own
HUD parts follow the HUD the game loads: the command rows the mission adds
(`RuntimeData.h` CommandRows, written to the session as
`vrv_runtime_command.cfg` when the panel is not the game's) and the jet and
shield bands (`GaugeHud.h` StatusBars from `bzgame_weapon.cfg`; VRV.log
`Native HUD: jet and shield bands by the HUD's own bars`). A cfg error in a
file the mission runs (a cut line, an unknown control class) stops that file
and leaves the HUD without its gauges and units: read the game's log for
`Error!` and `Unknown control class` before anything else.

Mirrored UI (T-504) is the same switch's third choice, `extras\mirrored`
made by `tools\Import-Mirrored.py` (same arguments; it uses Import-BZui's
merge) and recorded in `extras\mirrored.tsv`. Its command menu is the game's
with `Geom("RIGHT")`: VRV's rows go to the right edge with it (`RuntimeData.h`
RightRows); its hull and ammo bars lie at the bottom's middle (as Horizontal
Gauge's), and StatusBars puts the bands above them (`GaugeBars::across`).
The HUD in the game without the card: `VRV_SCENARIO=hudtarget` (a target
ahead, a screenshot of its view and bars) with `extras\mirrored` copied into
a folder of the profile's `addon`. The game caps the HUD scale by the
window: in the owner's 1914 x 1055 window launch.ini's 3.0 draws at 2.0
(VRV.log `UI scale 2.00 (launch.ini 3.00)`).

The settings pages (T-494, `GamePrefs.h`, `GamePrefsHost.cpp`): the panel's
file `vrv_game_prefs.cfg` is made by the mission DLL from `kLINES` into the
runtime files (`PanelCfg`), with a 4 KB mount file of its own
(`vrv_prefs_mount.cfg`, `ExecRuntimeCfg`) that defines the preview's groups
before the panel is made again: a control takes a group's colours as it is
made. In play a window made again under its name is a new one and the old
one stays drawn: `Remake` hides it first (without that page 1 showed over the
other pages). The HUD's colours reach the next mission through
`<profile>\Runtime\Colours\bzgame_init.cfg` (the game's next-start file,
VRV Extras' copy or the game's own, with VRV's block after it) and the
stream `kCOLOUR_STREAM`, made by the main menu's projected Options screen
(`WriteShellOptions`, its folder made first) and at a mission's end
(`MountColours`, a restart does not pass the menu). An Extras change makes
the file again (`gameprefs::Refresh`). `tools\Test-GamePrefs.ps1` runs
`tests\GamePrefsTests.cpp` in the debug and the release build against
2.0.185's `bzgame_init.cfg` (the lines, a press, the colours, the block,
VRV-prefs.txt, LocalPrefs.ini's lines, the panel's file against the
buttons the DLL finds) and checks `docs\iface\GAMEPREFS.md` is what
`Get-GamePrefs.py` writes. In the game: `VRV_SCENARIO=hudprefs` with the
test DLLs (presets, hue, team colours, the view, Start-up, Close, a
restart, the HUD in the player's colours after it).

The same settings are available through **Esc > Play > Screen > Ctrl+. menu**
and the main menu's **Options > Play > Ctrl+. menu** (T-507). The Esc entry
resumes the mission and asks `HudTunerHost` to show the panel after Esc closes.
`GamePrefs.h::MenuCfg` builds the shell copy from the same settings tables;
`tools\New-GamePrefs.ps1` regenerates the shipped defaults, checked byte for
byte by `Test-GamePrefs.ps1`. The mission writes the player's copy into
`addon\VRV Menu\vrv_shell_prefs.cfg`. Shell edits are adopted once at the next
mission start; startup settings take effect on the subsequent game start.
The shell pages state the applicable delay and name the in-game Ctrl+. key.
`MapPreparation` projects Options and mounts the settings during startup, so
they work on a fresh profile. `WriteMenu` refreshes that process's mounted
copies using the same helper as the preset menu, as well as the profile file.

`tools\Test-HudTuner.ps1` runs the HUD layout panel's code (`HudTuner.h`:
steps, keys, the file, the click map) in the debug and the release build
and checks `vrv_hud_tuner.cfg` against it: the file is what
`New-HudTuner.ps1` writes, every row shows a variable the game has with its
type, every button sends a step its row takes or its group's Reset, no two
controls overlap and the DLL looks for each click where the file puts the
button. The radar styles' line (T-500) is checked the same way: a style a
column with its own code, the keys reach it, and each style's rim
(`mod\Data\Radar`, written by `tools\New-RadarRims.ps1` from `radar\*.png`)
is in the package as the game's own rim is made (BC1 sRGB, 512, mipmaps). In
the game the scenarios are `hudpanel` (presses, keys, the mouse,
clicks, Close and the Esc menu), `hudmouse` (the craft's heading while the
mouse moves, without the panel and with it), `hudbars` (the target's bars
after the target view moved, was reset and came back from layout 1; an
empty layout 2) and `hudstyle` (Gold, Grey and BZ1 pressed: the radar's lines
change at once; `hudstyle2` at the next start: BZ1's rim, then Standard), in
`HudTunerTest.cpp`. They change the profile's
`VRV-hud*.txt`: keep the player's copy and put it back after. `editorpages`
(`EditorTerrainTest.cpp`) opens the editor and screenshots VRV's four tabs.
`editorlive` paints one stroke of the editor's Raise brush with the Mirror
tab's live brush on (the driver drags the mouse; `VRV_LIVE_LINES` 1..8 mirror
lines) and logs, point by point over the whole map, what moved in each
quarter, the worst difference from its mirror and, after the editor's Undo,
what is left; the brush's own line in VRV.log gives the time of its parts.
`VRV_LIVE_PAGE=colour` or `texture` paints magenta on the Color page or
layer 1 with tile 7 on the Texture page instead and compares the colours or
the layer's weights (and block tiles) of the map's middle 320 x 320 cells:
the editor reads a texture weight in about 20 us, so a whole map would hold
the game for a minute.

The live brush (`EngineEditorBrush.h`) replaces the indirect brush call of
the 2.0.185 editor's Height, Color and Texture pages and calls the editor's
own point, tile, rebuild and undo routines at their RVAs in the decrypted
capture (a copy of the running game's image: the exe's `.text` is
encrypted on disk). It is in only while
the editor is open with Live brush on, and each piece is checked by its
first bytes before the patch; a different exe leaves the brush the stock
one (VRV.log `Editor live brush: unavailable`). The copy runs inside the
editor's frame: no IFace call and no log there, the UI tick hands it its
settings and logs the stroke after.

A button's `BorderSize` is drawn outside its `Size`: give a layout the frame
as drawn and write the Size a border less a side (`New-HudTuner.ps1`,
`New-EditorEnvironment.ps1` Frame). Its text is clipped to the Size.

`Test-Publishable.ps1` blocks what must never reach the public repository (see
[PROVENANCE.md](PROVENANCE.md)). Turn on the hooks that run it before every
commit and push, once per clone:

```powershell
git config core.hooksPath .githooks
```

GitLab ([gitlab.com/vacuum34/vrv](https://gitlab.com/vacuum34/vrv)) is the
primary repository and the one to push to. Both remotes hold one branch,
`main`; the old `agent/codex/t406-desync` branch was merged into it and
removed (05.11.2026). The owner's private GitHub repository (`origin`) is
a mirror: GitLab's `main` plus the recordings that the public copy leaves
out (the "Source-only GitLab checkpoint" section of `.gitignore`). Built
DLLs and packages never go to a GitHub release. In a clone with both remotes:

```powershell
git config remote.pushDefault gitlab
git branch --set-upstream-to=gitlab/main main
```

Commit to `main`, then push both remotes in one step. Both pushes only
fast-forward and pass the pre-push hook:

```powershell
.\tools\Sync-Remotes.ps1          # -DryRun shows what would be pushed
```

The engine research notes in `docs/engine/` and `docs/iface/` are published
with the source. Its copied third-party guides in `docs/engine/sources/`
are not (see [PROVENANCE.md](PROVENANCE.md)).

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

Rules learned while making the hover aces network-safe (`shared/HoverAces.cpp`):

- Settings come from `network.session.ivar*`, which the host's lobby sends to
  every player. `options.*` shell variables are local to each machine and are
  read only by `Instant.dll`, which is single player.
- A player joining a running game gets the host's DLL state through
  `Save(false)` / `Load(false)` / `PostLoad(false)`; the SDK notes that sounds
  are "not saved in a .sav file or a network join". Anything that decides
  what the simulation does must be saved, or a joining player starts with
  different state and drifts out of sync.
- Handles change when a game is loaded (`ConvertHandles` in `PostLoad`), so a
  value computed from a handle (a hash, a modulo) is not the same before and
  after a load or a join. Decide such things when the object is built, from
  `GetRandomFloat` (the game's synced random numbers, already drawn in
  `AddObject` for computer units as in the 1.3 source), and save the result.
- The game's save reader fails the whole load when a DLL reads past the end
  of its data (game log `SAVEGAME CORRUPT AT OFFSET`, then `Unable to load
  file`; on screen "Damaged or invalid save file"), and a DLL cannot ask
  where its data ends. New state therefore goes after everything an older
  version saved (`CpuDirector::SaveTail`), and a marker inside the old layout
  says it is there (`m_TailVersion`, the 16th int of the AIP base name in VRV
  0.0.1, which was always 0); a 0.0.1 save loads without it.
- The game reads a save record by record (type and size) and refuses a
  record of another size; everything of VRV after it is then lost
  ("SAVEGAME CORRUPT AT OFFSET" in the game's log, for every read after it).
  A member added inside a saved range (`&i_first + 1 .. &i_last`) or to a
  struct saved raw changes its record's size: give the tail a new tag and
  read the older layout under the older tags (`UnitDefense::LoadTail`,
  `HealAll::LoadTail`). `Test-SaveShape` pins every record's size
  (`-Update` once the older layouts load).
- Scheduling counts turns from a saved counter (`CpuDirector`'s
  `m_TurnCounter`), never from when the DLL last looked: a timer that starts
  when the DLL loads fires on different turns for a joining player.
- Physics from the DLL (`SetVelocity` every turn) is safe when every machine
  computes it from the same game state with the same DLL; VSR's own hover
  physics works in network games the same way.
- A player's key read by the DLL (`GetAsyncKeyState`) exists on one machine
  only. Player input that changes the simulation must come from the
  lockstep world (`GetCurWorld() == 0`): a craft's `GetControls` there are
  the players' synced controls. The jets (`UnitOrders::PlayerJets`) fire on
  Special Weapon that way, on rules shared by all; local keys and the
  player's own settings serve local games and a sole MPI host only.
- A peer's own player (`GetPlayerHandle`, `GetLocalPlayerTeamNumber`) and the
  order of `GetAllGameObjectHandles` are local answers: never decide a
  lockstep outcome from them. Take the subject from synchronized state (the
  engine's named taker, `IsPlayer` on a craft) and order every scan that
  reaches a decision by the shared sequence `h & 0xfffff`, the raw handle
  last; this includes comparisons feeding float sums and slot registration
  (`UnitOrders::GroupRefresh`, `HealAll::FightAround`, `CpuTactics`,
  `UnitDefense::CompareCraftPlace`/`CompareGroundPlace`,
  `ScrapRestoreHost`). A comparator that returns false for equal keys is not
  total: `std::sort` may then expose the scan order. A callback writes only
  under `curWorld == 0` (`PreSnipe`, `PreGetIn`).
- The DLL's `Update` (Execute) runs in the lockstep world (0) only. The game
  simulates visual worlds (1, 2) ahead without the DLL's changes: physics or
  orders the DLL gives show as a small jump when the visual world catches up
  (the player's own craft at a jet burn). Callbacks such as `PreDamage` and
  UI events (`ProcessCommand`) come in every world, on that world's own
  handles (the same 20-bit sequence): never keep or save state for a visual
  world's handle (`UnitOrders::VisualShieldOf`).
- Anything set for `GetLocalPlayerTeamNumber()` is set on one machine for one
  team. With other players it must not touch the simulation
  (`SetUserTarget` of Auto Target runs only while `CanUseTacticalInput()`),
  and what the sole host set before a player joined goes into the join state
  (every team's Secure Pools mode, HNTI).
- A network game loads every object kind before it starts (its svar8 check
  list and their build trees); a kind first built in play stalls every
  machine ("UHOH: MP late-loading"). Preload what the DLL builds itself
  (`PreloadODF`; an effect through a GameObject naming it,
  `WorkshopBootstrap.cpp` `PreloadAssets`).
- Netvars: `ivar105..114` hold the hover aces settings, `ivar56` Concurrent
  scrap, `ivar57` Enhance AI weapons, `ivar124` AI Commander (free host
  integers left: 58, 59, 61, 62). Only 0..127 are host settings (128+ are
  per-player blocks). Before taking another one, search the stock, VSR and
  installed workshop `.inf`/`.cfg`/`.lua` files and the VSR DLL strings for
  it: ivar5/6 are the stock map filter and vehicle list, ivar51-66 belong to
  Battlezone Classic's shell (a separate config mod), ivar116/125/126 to FE
  Remastered's Lua, ivar123-127 to Stock Expansion. Two settings on one
  integer switch each other (T-821); `Test-MpiPreset.ps1` checks the pair.

The DLLs keep the stock file names because maps select them by `dllName`
inside the `.bzn`. VRV is a config mod, and every player must load that config
and the same VRV version.

## Engine command and UI reference

[IFace reference](IFACE_REFERENCE.md) covers console/VarSys commands, C++ and
Lua APIs, CFG controls/events, map launch routes and UI lifecycle constraints.
It includes a public185 registration catalogue, stock/VRV CFG evidence and an
explicit SDK-version comparison. Names with only CFG evidence are kept
separate from native registrations; a name alone does not establish arguments
or runtime availability.

## Menu keys

One native keyboard, `src/shared/MenuKeys.cpp` in `VrvPrepare.dll` (T-680; it replaced
the cfg keyboard of T-658, which covered only pages it was generated for). No page file
knows about it: on each key it walks the engine's live control tree, keeps what the mouse
could reach, and sends the control's own `HandleEvent` what the mouse or the engine's own
keys would send. A page nobody has seen yet works, a mod's too.

- `MenuKeysRules.h`: the rules, pure, every one tested. `MenuKeysSites.h`: all addresses and
  offsets of 2.0.185 and `CheckSites`, which `Install` runs before patching and the test runs
  over the recorded image. Another build of the game only loses the keys (VRV.log `Menu keys:
  unavailable`). The engine's side is in `CLAUDE.md`, "Интерфейс 2.0.185 изнутри".
- Two calls are redirected. The event pump's pop (0x314a3a): a key used here never reaches the
  game's binds, and its release and Enter's `\r` are taken with it. The call after which the
  children are painted (0x3170db): the frame comes after the pages, under the tooltip and cursor.
- Keep `bool` returns in AL: the pump tests `al` only (`DirtyPop` in the test), see "Native
  command ABI". The test runs debug and the exact release flags.
- `Install` runs once per process from `MapPreparation.cpp Setup` and pins the DLL. `Pump` and
  the paint run under a fault guard: a bad read turns the keys off, the game goes on (`Menu keys:
  off`). The actions run after the guard, so a fault in the game's own handler stays the game's.
- What counts as a stop: an active, visible, not INERT control of a class in `kCLASSES`
  that the engine's hit test returns for one of 5 points of it. So a covered control is no
  stop and a modal window leaves only its own.
- When it stands aside: no cursor, a mouse capture, Ctrl or Alt, the console or another
  control with the key focus, a root of `OwnKeysWindow` up (Satellite, the editor), nothing to
  reach. Then every key goes to the game. The flight HUD's roots (`HudWindow`) are never stops.
- `tools/Test-MenuKeys.ps1` runs the module against a fake tree at the engine's real offsets,
  and `tools/tests/MenuKeysCoverage.py` over all page files of VRV, the game and VSR: a new
  control class, a HUD root the keys would take or a menu root that would turn them off fails it.
- `OldMenuKeys.h`: pages the cfg keyboard left in a profile's `addon\VRV Menu` lose their keys in
  the startup mission, in place and at the same size, since the game has already listed them. The
  shell reads those pages once before that, before any DLL can run: `bzshell.cfg` keeps
  `vrv.kb.focus` and the unseen group `VRVKBFOCUS`, or the game aborts on start (T-691).

## Source origins

Read [PROVENANCE.md](PROVENANCE.md) before contributing. VSR features are
implemented from published behaviour descriptions recorded in
[BEHAVIOR_SPEC.md](BEHAVIOR_SPEC.md). Changes against the public 1.3 template
are recorded in [CHANGES.md](CHANGES.md).

## Sounds are mono

The engine plays a stereo WAV used as a 3D sound out of the left speaker only,
wherever its source is. Measured under T-552 with a test tone in place of
`suck.wav`, one scavenger left or right of the camera and the speakers recorded:
a stereo file was 37 and 41 dB louder on the left from both sides; a mono file
followed the position (+32 and -33.5 dB), in 16 and in 32 bit. Every WAV we ship
is mono, and `tools/Test-MonoSounds.ps1` refuses anything else.
