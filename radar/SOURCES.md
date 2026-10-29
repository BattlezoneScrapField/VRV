# Radar rims

The cockpit radar's rim (the game's `ihrad00.dds`, the ring with N E S W) for
the HUD panel's radar styles (Ctrl+., `src/shared/HudTuner.h` kSTYLES, T-500).
`tools/New-RadarRims.ps1` writes `mod/Data/Radar/vrv_radar_<style>.dds` from
these two.

| File | From |
|---|---|
| `grey.png` | vacuum34's own Workshop mod **Grey Radar** (item 3715415378, `addonAssets/config/ihrad00.dds`), from `___vacuum34\Grey Radar` |
| `bz1.png` | vacuum34's own Workshop mod **BZ1 Radar** (item 3739580673, `addonAssets/config/ihrad00.dds`), from `___vacuum34\BZ1 Radar` |

Both were turned into PNG as they are (texconv `-ft png -srgb`). The other
styles' rims are `grey.png` in the style's colour (`New-RadarRims.ps1`).
