# Font Tool (T-629)

The player chooses the game's interface fonts in the game itself:
Ctrl+. → **HUD colours** → **Fonts >>** (Back returns to HUD colours).

## What the page does

- Five roles, the engine's own: Large, Medium, Small, Tiny, System (`bzgame_init.cfg`
  `CreateFontRedux`; the stock faces are `bgmm` and, for Tiny, `ds`). Tabs at the
  bottom pick the role; PgUp/PgDn do the same.
- Font family: *Game's own (no change)*, *Stock game* (the four stock faces from
  `bz2r_res`), *BZ1 UI* (the BZ1 interface fonts VRV Extras carries) and 93 supplied
  families from the owner's `BZCC_FONTING` collection (31 of them the collection's
  `(backup ...)` variants). Each family offers its faces (`bgmm`, `bzone_legacy`, `ds`,
  `dsm` or BZ1's `bzone`).
- Edit fields (the owner's Asset Studio FONT_TOOL ideas, written again for the DLL):
  size, letter spacing, shift X/Y, outline, brightness %, contrast %, sharp (no AA),
  shadow and its X/Y, each with − and + buttons. Arrows select, Enter edits;
  clicking a row shows its help.
- Preview on the right, pixel for pixel at the current UI scale: the role's text now,
  after the draft, an alphabet line, and the other four roles as they will be.
- Buttons: Reset role, Reset all, **Apply (next mission)**, Copy to every role, Back.

The draft is kept in `<profile>\VRV-fonts.txt` (survives missions and restarts).
Apply writes, per changed role, nine native `BMF` + `BM2` pairs (`vrvfont_<role>_<grid>`,
grids for UI scale 1.0–5.0) into `<profile>\Runtime\Colours\Fonts`, with
`vrv_fonts_applied.txt`.

## How it reaches the game

The engine builds its fonts again at every mission INIT (`Loading default fonts` in the
game log) from `bzgame_init.cfg`. VRV's colour projection (`GamePrefs.h ProjectColours`,
`Runtime\Colours\bzgame_init.cfg`, stream `vrv_colours`) puts a
`CreateFontRedux("<ROLE>", "vrvfont_<role>")` line in for each applied role, marked
`// VRV font`. So applied fonts show **from the next mission or Restart**, never in the
running one. The mission-end remount (`WorkshopBootstrap MountColours`) and Map
Preparation sessions rebuild the lines and copy the files with them.

A role line is written only when its files resolve: a font name the engine cannot load
aborts the game at the first control that uses it (fontsys.cpp 274, T-632).

VRV's own panels use `VRVFONTSAFE` (a stock `ds` copy written with every Apply) when the
engine has registered it, so a strange Tiny font cannot make the settings unreadable.
VRV's text fitting re-reads the active Tiny font at mission start (`VRV.log`
`Fonts: VRV's text fitted to the Tiny font ...`).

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
