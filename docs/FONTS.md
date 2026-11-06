# Font Tool (T-629)

The player chooses the game's interface fonts in the game itself:
Ctrl+. → **HUD colours** → **Fonts >>** (Back returns to HUD colours).

## What the page does

- Five roles, the engine's own: Large, Medium, Small, Tiny, System (`bzgame_init.cfg`
  `CreateFontRedux`; the stock faces are `bgmm` and, for Tiny, `ds`). Tabs at the
  bottom pick the role; PgUp/PgDn do the same.
- Font family goes on **every role at once** (each with its own face). **Family: one**
  beside the Reset buttons makes the row set the current role only; a new mission
  starts on **Family: all**. The choices: *Game's own (no change)*, *Stock game* (the four stock faces from
  `bz2r_res`), *BZ1 UI* (the BZ1 interface fonts VRV Extras carries) and 93 supplied
  families from the owner's `BZCC_FONTING` collection (31 of them the collection's
  `(backup ...)` variants). Each family offers its faces (`bgmm`, `bzone_legacy`, `ds`,
  `dsm` or BZ1's `bzone`).
- Face and the edit fields are the current role's (the owner's Asset Studio FONT_TOOL
  ideas, written again for the DLL): size, letter spacing, shift X/Y, outline,
  brightness %, contrast %, sharp (no AA), shadow and its X/Y, each with − and +
  buttons. Arrows select, Enter edits; clicking a row shows its help.
- Preview on the right, pixel for pixel at the current UI scale: the role's text, an
  alphabet line, and the other four roles.
- Buttons: Reset role, Reset all, Family: all, Family: one, Copy to every role, Back.

There is no Apply and no draft (T-694). A change goes in by itself 300 ms after the last
press: nine native `BMF` + `BM2` pairs per role (`vrvfont_<role>_<grid>`, grids for UI
scale 1.0–5.0) into `<profile>\Runtime\Colours\Fonts`, with `vrv_fonts_applied.txt`, and
the engine's fonts read them in the running mission. If a face cannot be made, the status
line says why and nothing changes; `VRV-fonts.txt` is no longer read.

## How it reaches the game

The engine builds its fonts again at every mission INIT (`Loading default fonts` in the
game log) from `bzgame_init.cfg`. VRV's colour projection (`GamePrefs.h ProjectColours`,
`Runtime\Colours\bzgame_init.cfg`, stream `vrv_colours`) puts a
`CreateFontRedux("<ROLE>", "vrvfont_<role>")` line in for each applied role, marked
`// VRV font`, for later missions. The mission-end remount (`WorkshopBootstrap MountColours`)
and Map Preparation sessions rebuild the lines and copy the files with them.

In the running mission (`EngineFontSwap.h`, `FontToolHost.cpp LoadChanged`) each changed
role's fonts do what the engine's reload-all does (0x319092) on every resize: free the
atlas (0x319dde), read the file (0x31a27d). A role has two objects, one in each font tree
(image+0xa861870, image+0xa861868), each read at the grid of the file it held. The loader
writes rows only for glyphs in the file, so the old rows are cleared first. Two things make
that possible:

- The directory index behind `AddDirRecurse` is a set of names; an open takes the real file
  at its real size (0x6a22a, GetFileSize 0x32f235). Only a name missing at the mount cannot
  be opened, so `ReserveNames` creates all 90 file names of the five roles before the
  mission's stream is mounted, each a valid font of one empty glyph until Apply fills it.
  A reserved name is not an applied font: `ReadApplied` goes by the manifest's sizes.
- `vrv_runtime`, every layer on it, and `vrv_colours` after the mission all see that folder,
  so the names the fonts now hold stay readable at the next resize and in the main menu.

The engine also keeps a separate `bgmm_16` object for the red target names and the
list of targets. It is not one of the five roles, so Apply and mission start load the
Small role's file into it at the same grid; Reset all puts the stock `bgmm_16` back.

Going back to the game's own font reads `<own base>_<grid>.bmf` the same way. Any failure
leaves that role as it was and the status line says it shows from the next mission.

A role line is written only when its files resolve: a font name the engine cannot load
aborts the game at the first control that uses it (fontsys.cpp 274, T-632).

A font's file must also stay visible while the mission runs. The engine opens every font's
file again whenever the display changes, which it does at the end of each mission load and
at each resize. A file the active stream cannot see fails silently: the font loses its atlas
and all its text draws as solid blocks (T-691). A start of the game has the player's fonts
in `vrv_map_ready`; after Apply + Restart only `Runtime\Colours\Fonts` has them, so the
mission's `vrv_runtime` stream lists that folder too. Apply also rewrites the copies this
process has mounted (`PlayNowMenu.h RefreshSessions`), because a name opens the copy mounted
first and Restart would otherwise show the old font.

VRV's own panels use the Tiny role (`OwnFont` is `TINY`), so they follow the
chosen family with no Restart. `VRVFONTSAFE` remains as the legacy name for
pages made by older versions: Apply writes it as the same Tiny face at the
current HUD scale and reloads both of its engine objects, so those pages follow
too. VRV's text fitting re-reads the active Tiny font at mission start (`VRV.log`
`Fonts: VRV's text fitted to the Tiny font ...`) and at each change of it in flight.

Fonts are local display only; they do not touch the simulation (multiplayer-safe).

## The library

`tools\New-FontLibrary.py` reads the supplied fonts (read-only), checks each BMF/BM2,
removes duplicates and writes `mod\Data\Fonts`: `vrv_fonts.list`, `vrv_fonts.sources.json`
and `vrv_f_<24 hex>.vfz` bundles (VFZ1: XPRESS_HUFF + SHA-256 checked by the DLL,
`FontBundle.h`). About 5000 bundles, 93 MB in the Workshop item. Stock and BZ1 UI fonts
are only named, never copied.

Before a public Workshop release most supplied families need a licence check:
`workshop\PERMISSIONS.md`.

## Tests and evidence

- `tools\Test-FontTool.ps1` (in `build.cmd` and `Test-TacticalOrders.ps1`): library parse,
  settings round trip, projection against the real `bzgame_init.cfg`, Apply files, face
  making and the preview canvas, Debug and Release; `--library` builds all families × 5
  roles × 9 scales, `--stock` every stock face.
- `tools\tests\test_font_library.py`: the library builder.
- In-game acceptance (03.11.2026, `.saipen\evidence\T-629\accept`): page opens from HUD
  colours (04), Tiny → Aldrich preview (05), draft kept across missions (08), Apply (09),
  next mission HUD in the applied fonts (13, 14), Reset all + Apply (16b) and the stock
  fonts back in the following mission (17, 18). No aborts in the game logs.
- T-646 (04.11.2026, `.saipen\evidence\T-646ccept`, `ui646.ps1`): the same on the package of that day,
  Large -> BZ1 UI, Tiny -> Aldrich, Apply; after a full restart of the game the HUD has them (06,
  `crop-06-vs-09.png`); Reset all + Apply and the next start has the game's own again (09). The
  main menu's Options > HUD colours note names the page: the shell runs no DLL, so the page itself is in play.
- T-694 (06.11.2026, `.saipen\evidence\T-694\accept`, `trees-*.txt` = both font trees read from the running game, `run1-3.ps1`):
  the family row changes all five roles in both trees with no Restart (03 BZ1 UI, 04, 05 Arial, 13 Bebas Neue; HUD, F1 tabs and
  ammo numbers in the same shot). Family: one changes Tiny alone (12). A new start keeps the choice (10). Alt+Enter both ways (14,
  15), Restart (19) and the debriefing in the main menu keep letters, never blocks. Size +4 on Tiny (32), Copy to every role (33),
  Reset role (34), Reset all back to the game's own in flight (20, 21, 35, 36). No abort in the game logs. Red cases:
  `.saipen\evidence\T-694\mutants.txt`.

## Limits seen in play

- A face wider than the stock one clips the labels of the game's own buttons (Esc menu with Bebas Neue: "Forward" shows
  "orwar", T-694 `17-esc.png`). The buttons are the game's and do not grow; Size − on that role, then Copy to every role, brings them back.
- VRV's own panels follow Tiny now. A Tiny face much wider than the stock one can clip their labels; Size − on Tiny brings them back.
