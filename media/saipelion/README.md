# SAIPELION emblems

The official VRV emblem set, supplied by vacuum34 and kept here byte for byte
as the reviewable source of every main-menu picture the mod ships.

| File | Use |
|---|---|
| `SAIPELION_MAIN.png` | full emblem on the theme colour, source of the VRV main screen |
| `SAIPELION_ALPHA.png` | the emblem with transparency, for overlays and store pages |
| `SAIPELION_BG1.png`, `SAIPELION_BG2.png`, `SAIPELION_BG3.png` | background plates |
| `SAIPELION_GIF.gif` | animated emblem for store and forum pages |
| `animate/SAIPELION_LOADING_*.png` | frame sequence for the loading screen (`SAIPEN2_PREV_*.png` is the older delivery and is still accepted as a fallback) |

The main-menu pictures in `media/` (`SAIPELION_DUET2.png` for Blackout
Background, `SAIPELION_DUET3.png` for the ordinary background) are derived from
this set. `tools/New-UiAssets.ps1` converts them to `Data/UI/vrv_ui_main.tga`
and `Data/UI/vrv_ui_black.tga`. Run `tools/New-LoadingAnimation.ps1` to
rebuild `Data/UI/vrv_load_saipelion.dds` after changing the loading frames.
The loading screen plays the 244 visible frames at 30 FPS on a loop in the
bottom-left corner, inset above the progress bar. Fully transparent frames are
skipped so the emblem stays visible throughout the loop. Each frame keeps its aspect
ratio inside the rectangular 126 x 158 px tile, so a portrait emblem with its
caption letterboxes rather than stretching. The atlas is 2048 x 2560 (16 x 16
tiles of 128 x 160) in BC3.

Artwork © vacuum34, released with VRV. The emblem is not a game asset and
is not taken from any published pack: it is the mod's own mark, and the mod
itself is unofficial.
