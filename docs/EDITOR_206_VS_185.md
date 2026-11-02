# BZCC 2.0.206.10 vs 2.0.185 Editor Features: Ported vs Engine-Only

This document summarizes the changes introduced in the 2.0.206.10 devtest editor compared to the public 2.0.185 release baseline.

## 1. Ported to 2.0.185 (Config / UI Level)
Features where the underlying engine variable or feature exists in the 2.0.185 executable and can be leveraged by configuration overrides in `vrv/mod/Data/Config/Editor`:
- **Sky & Environment**: `chrome.color`, `dome.color`, `dome.colormask`, `sky.bolt.*`, `sky.fogbreak`, `sky.modulate`, `sky.texturename`, `sky.tilesize`, `splat.*`, `sprites.*`, `sun.*`
- **Fog Control**: `fog.density`, `fog.select`, `fog.toggle`
- **Precipitation**: `rain.cutdist`, `rain.mindist`, `rain.modulate`, `rain.scalefactor`, `rain.domecolor`
- **Stars & Terrain**: `stars.distance`, `options.graphics.terrainlodding`
- **Object Browser**: Faction tabs for Hadean and Cerberi (FE:R units and structures).

## 2. Engine-Only (Requires 2.0.206.10+ Executable)
Features that cannot function on 2.0.185 without engine binary updates:
- **Per-Channel RGBA**: `sky.colorr/g/b/a`, `sun.colorr/g/b/a`, `chrome.colorr/g/b` (185 uses combined vector formats)
- **Volumetric/Local Fog**: `fog.height*`, `fog.local*`, `fog.position*`, `fog.radius*`, `fog.water.*colour`
- **Scrolling Texture Rates**: `*.uspeed`, `*.vspeed`
- **Advanced Rain Physics**: `rain.bead*`, `rain.stringgrids`
- **Dynamic Celestial Rates**: `stars.azimspeed`, `stars.elevspeed`
- **Runtime Mode Toggles**: `editor.environ.exportmode`, `editor.mode.path`, `editor.mode.sky`, `editor.sun.button`, `editor.sprites.button`, `editor.texture.button`

## 3. Reference Material
- Complete name-by-name classification: `reference/BZCC-2.0.206.10/editor_names_206_vs_185.csv`
- Deep comparison notes: `reference/BZCC-2.0.206.10/EDITOR_MERGE_NOTES.md`
