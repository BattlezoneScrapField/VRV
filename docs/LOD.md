# LOD models in Battlezone Combat Commander 2.0.185

VRV gives every detailed model of the game two coarser copies and lets the
engine draw them far from the camera (T-677 to T-683). This page is what was
found in the engine, how the copies are made and what they buy. It is also the
note for an official patch (T-684): everything here works on the public
2.0.185 executable without its source.

## What the engine already has

The engine reads, draws and switches LOD models; it only never got any.

- **ODF** (read at RVA 0x1f2440): sections `[Lod1]` and `[Lod2]`, keys
  `geometryName`, `radius` (defaults 2.0 and 1.0) and `distance` (defaults 1000
  and 2000). Stock ODFs carry the lines commented out
  (`//geometryName = "ivtankL1.fbx"`). A class without `[Lod1]` inherits its
  parent's. A LOD naming the main model's own mesh is an error ("MUST fix").
- **Fields**: class +0x1a0..+0x1b4; object +0x28c lod1 mesh, +0x290 radius1,
  +0x294 distance1, +0x298 lod2, +0x29c radius2, +0x2a0 distance2, +0x2a4 the
  level drawn.
- **Choice of level**: `radius` is a size on screen in pixels, the object's
  radius × window height / distance (0x1edc13); `distance` is metres from the
  camera. The level is the larger of the two, with 5 % hysteresis. It is
  worked out only for an object in view.
- **Drawn at** 0x2b9198 (level 2 with a lod2 mesh draws it, 0x2b91b5).
- **The gate**: LOD is used only while `options.graphics.objects` (byte
  `*(image+0x4c2ec0)+0x20c2`, High = 2) is below 2. Two places compare it,
  `cmp byte ptr [eax+0x20c2], 2` at 0x2191f1 and 0x2b9198 (the immediate is
  byte +6). At High, the setting where a crowd costs most, LOD never draws.
  Objects Low (0) takes its own path (0x1edced): there the level is at least 1.
- A LOD model is not animated: walkers and people freeze in pose on it.

VRV raises both immediates from 2 to 3 (`src/shared/EngineLodGate.h`), so LOD
draws at every setting. It checks the 7 bytes of both comparisons first and
changes nothing if either differs.

**For a patch**: let LOD draw at High (or make the limit a preference), and
ship LOD meshes for the stock models (made with the tool below) or name them in
the stock ODFs.

**The switch (T-705)**: the game's Esc > Graphic Options page carries a small
VRV block, "VRV LOD models (far objects)", with Off and On (`vrv.lod` in
`VRV-preferences.txt`, on by default). Off makes `PrepareLods` return before any
ODF line is written, so the game draws its full models at every distance; the
value is read from the profile at mission start, so a change takes effect on the
next mission or Restart. Local setting: it never reaches a save or the network.
The block is shown by VRV's own UI timer whenever the Graphic tab is up
(`UnitOrders::RefreshEscape`), so it is there also when the menu opens on that
tab already; the page's click events alone would miss that case.

## How the copies are made

`src/shared/MeshLod.h/.cpp` (VRV's own code) plus meshoptimizer 1.3 (MIT,
`third_party/meshoptimizer`, `meshopt_simplifyWithAttributes`).

- **Input**: the baked mesh (`.msh`, DOCB version 1) the engine wrote from the
  `.xsi`/`.fbx`; the format is described at the top of `MeshLod.h`. Positions
  go to model space (rigid: through the inverse of the node's bone; skinned and a
  few rigid ones are there already, which the header's bounding box tells).
- **Simplifying**: one mesh per material. Vertices on a texture seam or a
  material border are locked by position (`meshopt_SimplifyVertex_Protect`), so
  textures, team colour and the edges between materials stay where they were;
  normals take part as attributes. LOD1 aims at half the triangles with an
  error of 2 % of the model's size, LOD2 at a fifth with 6 % and drops small
  loose parts (antennas, rails) that would only flicker: 3 and 4 pixels of a
  1080-line screen at the distance each starts. On the installed meshes that
  comes to 52 % and 25 % of the triangles.
- **Output**: a baked mesh of one node named after the LOD that names the
  model's own `.material` files: `<model>_vl1.msh`, `<model>_vl2.msh`. The ODF
  names them as `"<model>_vl1.xsi"`: the engine loads the baked file by the stem.
- **What unfolds gets none** (T-690): a model's rest pose is frame 0 of its `deploy` animation,
  the folded one, and a copy has no bones to unfold with. A deployed turret stood folded at range.
  Every model with that animation (`Unfolds`) keeps its own mesh at any range: turrets, artillery,
  Scion morphers, recycler vehicles, dropships and the buildings that unfold. That is 22 of the
  512 stock meshes and 47 of the 847 with the mods; the moves reach 54 % of the radius for
  `ivturr00` and 170 % for `fvartl_skel`, and few of these objects stand on a map at once.
  A scaled class (`geometryScale 1.10`) is baked as `<model>_1.10.msh` and so
  are its LODs (`<model>_vl1_1.10.msh`).
- **What turns a turret gets none** (T-706): the engine aims by turning a node (`turret_x`,
  `turret_y`, or a `barrel`), and a one-node copy cannot turn: a tank aiming away showed its
  barrel forward while the shot left backwards. Every mesh with such a node keeps its own mesh
  at any range (22 of the 512 stock meshes: tanks, rocket tanks, APCs, artillery, turrets).
- **Which models**: 400 triangles or more, and LOD2 at least 20 % simpler. The
  rest are left alone (small props, Cerberi spiders and drones, mines).
- **ODF lines**: `[Lod1] distance = max(60, 12 × radius)`, `radius = 2.0`;
  `[Lod2] distance = max(150, 30 × radius)`, `radius = 1.0`. Three times as far
  for walkers, people and animals (the class at the end of the `classLabel`
  chain), because a LOD does not animate. A class that already names a LOD
  (its own or inherited) is not touched.
- **Where**: the mission DLL makes them into the profile's `LodCache` the first
  time (`lods.list` remembers each model by name and size; 2.4 s for 1388 classes
  and 330 models, 0.3 s after) and puts only the ODF lines into its session.
  Nothing of another mod's models is shipped.

`tools/MeshLodTool.cpp` does the same from folders, without the game:

    MeshLodTool <out> <root>[;<root>...]

The first root that has a file name wins, as in the game. On the stock
`bz2r_res` alone: 1478 ODFs, 516 meshes, 467 classes and 199 models get LOD
(411647 triangles -> 212813 and 103238), 47.7 MB, 1.7 s. It writes
`<out>\msh` (the meshes), `<out>\odf` (each ODF with the lines set),
`lods.list` and `MeshLodTool.log` (each model left alone and why).
`tools/Test-MeshLod.ps1` builds the tests (`tools/tests/MeshLodTests.cpp`) with
debug and release flags and sweeps every installed mesh.

## What it buys (T-683)

1388 classes with LOD built on an empty 2 km map (`t683blank`) in batches of 30,
camera held still, Objects High, the game's own overlay (`vid.framerate`):

| View | with LOD | without |
|---|---|---|
| over the grid, about 1000 objects | 18.8-20.3 ms | 26.8-29.2 ms |
| Satellite over the whole map | 44-47 ms (23 FPS) | 68-69 ms (13.5-16 FPS) |

LOD changed 0.56-0.80 % of the picture's pixels, against 0.06-0.25 % between two
shots of the same state. The empty map draws in 2.4 ms. VRV's wrecks (the
craft's mesh) take their craft's LOD. Animals (`animalland`, `bcrhino`) do not, although
their ODFs get the lines (lod1 stays 0 in game; why is not known).

## Found on the way

- **Satellite cut objects at 500 m** (T-676). The camera record is
  `*(image+0x5fc298)`, far plane +0x3c4 (near +0x3c0): 500 in Satellite (its
  ODF's `farPlane`), 650 in the cockpit. Zoomed out or tilted, buildings 500 m
  from the camera vanished while the ground stayed. `SatelliteView::Update`
  (0x117c7b) rebuilds the projection (0x2be180) when the zoom differs from
  image+0xa87b970: VRV writes its far plane (map diagonal + 2 km, 3 to 20 km)
  and -1 there. Leaving Satellite puts 650 back by itself. The view frame on the
  minimap (0x1a8f46) is a ray from the eye (+0x4c8) to each far-plane corner
  (+0x4d4, step 0xc) cut at the ground; a ray above the horizon ends at the
  corner, so with a far plane that long the line crossed the screen. VRV clamps
  the corner into the panel at the WorldToMap call (0x1a8fc7).
- **The simulation stops for good when it falls 512 turns behind** (25.6 s at
  20 turns a second). A turn runs only inside the player's window of the turn
  ring (check 0x1d4e6c -> 0x1dc563; 512 entries of 0x1f0 bytes,
  `*(*(image+0x4c1a50)+0x1f0)`, per player +0 low, +4 high, step 0x3e010; turn
  done `*(image+0x4c8e18)+0x60`). Normally low = turn - 10, high = turn. After a
  stall of more than about 512 turns low stays where it is, high reaches low +
  1023 and stops, the simulation catches up to high and never moves again: no
  log line, menus work, the world stands, only a restart helps. The first build
  of a class loads its meshes and textures inside one mission `Execute` (about
  0.13 s per class): 180 new classes in one turn stalled 458 turns, a second
  such batch froze the game. A patch could reopen the window after a long stall.
- **4096 objects** is the world's limit: `Too many entities in world. Max =
  4096`, then `abort()` (entities.cpp:969), after a dump of every object with its
  build turn.
