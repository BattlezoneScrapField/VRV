# LOD models for Battlezone Combat Commander

From vacuum34 (VRV), for the official patch (206 and later).

BZCC's engine still reads, switches and draws LOD models (`[Lod1]`/`[Lod2]` in
the ODF), but no model has any, and the engine draws them only below Objects
High. VRV makes two coarser copies of every detailed model from the game's own
baked meshes and opens that switch. On a map with 1388 kinds of objects at High,
Satellite over the whole map went from 13.5-16 to 23 FPS and the close view
from 27-29 to 19-20 ms a frame, with under 1 % of the picture changed.

Everything here was found and tested on the public 2.0.185 executable.

## Contents

| Path | What |
|---|---|
| `LOD.md` | The notes: the engine's LOD code (RVAs, fields, the High gate), how the copies are made, the measurements, and three engine findings from the test (Satellite far plane, the 512-turn freeze, the 4096 object limit) |
| `bin/MeshLodTool.exe` | The maker as a command-line tool (32-bit, no dependencies) |
| `src/shared/MeshLod.h`, `MeshLod.cpp` | The maker: baked mesh reader, simplifier, writer, ODF lines. `MeshLod.h` describes the `.msh` (DOCB 1) layout it reads and writes |
| `src/shared/RuntimeAi.h`, `RuntimeData.h`, `HudTuner.h` | VRV headers the maker uses for ODF parsing and inheritance |
| `src/shared/EngineLodGate.h` | The 2.0.185 patch of the High gate (two bytes) |
| `tools/MeshLodTool.cpp` | The tool's main |
| `tools/tests/MeshLodTests.cpp` | Tests: the engine's own layout, corners, UVs, material borders, bounds; with folders as argument, a sweep of every mesh |
| `third_party/meshoptimizer` | meshoptimizer 1.3 by Arseny Kapoulkine, MIT (`LICENSE.md`): only `simplifier.cpp`, `allocator.cpp`, `meshoptimizer.h` |
| `build.cmd` | Builds the tool and the tests with MSVC (VS 2022, x86) |
| `shots/` | Objects High, camera still: `h1-lod`/`h1-full` over the grid and `h5-sat`/`h5-satfull` Satellite over the map, with and without LOD; `sheet-h.png` the frame-time overlays of every shot |

## Use

    MeshLodTool <out folder> <root>[;<root>...]

Roots in the order the game reads them (the first file of a name wins), for
example `...\BZ2R\bz2r_res`. Out gets `msh\` (the LOD meshes), `odf\` (every
ODF that got the lines, with them set), `lods.list` and `MeshLodTool.log`
(models left alone and why). The stock game alone: 467 classes, 199 models,
47.7 MB in 1.7 s.

To use them in the game: the meshes where the game finds baked meshes, the ODF
lines in the stock ODFs, and the gate at High opened (the engine change the
notes describe, or `EngineLodGate.h` on 2.0.185).

## Permission

vacuum34 wrote this for the game: you may use, change and ship the code, the
tool, the meshes it makes and the notes in official releases of Battlezone
Combat Commander without asking again. meshoptimizer stays under its MIT
license (keep its notice). No VSR code, decompiled or otherwise, is in here.
