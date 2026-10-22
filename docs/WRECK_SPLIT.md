# Split wrecks

The owner's request (2026-10-22): a wreck sometimes breaks apart. A quarter
of the wrecks split in two; the harder the killing blow, the likelier a
split, and the heaviest blows split it in three; the hull breaks where the
last hit struck, the piece broken off is bigger for a harder blow, the
pieces fly apart; now and then it breaks straight through the middle.
Asked on the way: the open insides should show the ship bits' (chunks')
texture.

## Where it stands

- `src/shared/WreckSplit.h`: the decision, engine-free.
- `src/shared/WreckMesh.h`: reads a baked mesh, cuts a piece out of it and
  writes it back (tail and head, below).
- `RuntimeFx.h` `ProjectWreckPieces`: every dark wreck whose mesh can be cut
  gets seven pieces in the runtime bundle, while they fit under its cap.
- `ClassicWrecks.cpp`: `NoteWreckBlow` keeps each craft's last hits (the
  damage callback of every mission DLL); at the death `SpawnClassicWreck`
  decides the split and builds the pieces in place of the whole wreck.
- Checks: `Test-WreckMesh.ps1` (a synthetic mesh; with `BZCC_DIR`, the
  game's `ivscout00.msh`, whose pieces of each split add up to the whole
  hull's area), `Test-ClassicWrecks.ps1` (the decision, the killing blow,
  the pieces' spawn). In play (test scenarios `split` and `pieces`, 2026-10-22):
  the game loads every piece of every cut mesh; scouts killed by 0.4, 1 and
  2 hulls of damage split as planned.
- Not yet: the chunks' texture on the insides (they show the hull from
  inside, dark); Scion craft (skinned meshes) stay whole.

## The rules (`DefaultRules`)

- Power: the hull damage of the last second before the death over the
  craft's max hull (one bullet of a burst is a hundredth of a hull).
- A split at all: 25 %, rising with the square of power to 85 % at power
  0.6 (a heavy blow) and above.
- Three pieces: half of a heavy blow's splits: the back quarter, the middle
  half and the front quarter.
- Two pieces: the end struck breaks off, a quarter of the hull from a blow
  under 0.3 of the hull, half from a harder one; a tenth of the splits, and
  blows on the middle of the hull's length that the dice send there, go
  straight through the middle. Where the blow's place is unknown, either end
  by chance.
- The pieces fly apart along the hull's long axis at 4 m/s times 0.5 +
  power (2 .. 6 m/s; the piece broken off at the full speed, the other at
  half), on top of the wreck's usual throw.
- The long axis is the mesh root box's z unless x is longer.

## The killing blow

- The damage callback is subscribed for every mission DLL.
  `DLLBasePreDamageCallback` runs the mission's own `PreDamage` first
  (shields), then passes what the hull takes (`DAMAGE::value`) to
  `NoteWreckBlow`.
- Only the lockstep world (0) keeps blows, so every machine decides the
  same split. A craft dies on the turn of its last hit: nothing is saved.
- Where it struck: `DAMAGE` has no hit position. The blow struck the side
  facing what dealt it: the damaging object (`DAMAGE::source`) when it is a
  live object, else its owner. The point where the line from the hull box's
  centre to it leaves the box is the place (`StruckAt`). In play `source`
  gave the place.

## The mesh (DOCB, `.msh`)

Found 2026-10-22 with `tools/Read-DocbMesh.py` and 20 game runs on
`ivscout00.msh` (a copy in the profile's `addon`):

- Header: `DOCB`, u32 version 1, u32 layout 1, at 48 the length after the
  52-byte header; the root name and the root box (radius, 4x4 frame,
  half-extents; `WreckBox.h`).
- The head, a second copy of the model, not drawn: 7 words (the last 1 for
  skinned meshes); positions, normals, UVs, colours; faces (u16 group,
  three position, normal and UV indices); one group per material ([IDX]
  between them, u16 0, u16 flags, vertex and index counts, material);
  [IDX] per vertex skin (influences, then weight and node); parts, one per
  node and material (node, vertex count, index count, first triangle,
  material; [IDX] between them); [IDX] the parts' indices; one plane per
  face (normal and d in node space); bind matrices (a node count first);
  node poses. [IDX] is the tag `3f510997`, absent when the groups' flags
  have 0x4000.
- The tail, drawn: the node hierarchy (`Read-DocbMesh.py` describes it). A
  group's first u32 is its node's index; its indices count from its own
  first vertex; a node's planes are one per triangle.
- What the game takes: the tail with its triangles made degenerate, or with
  nodes left without geometry; a head rebuilt from a changed tail. What
  crashes it as it loads: a changed tail under the old head, an emptied
  head, a flame node (flag byte 1, 0x04) emptied or shrunk.
- Of 59 vehicle meshes, 34 can be cut (ISDF style); the Scion `*_skel`
  meshes are skinned (positions, normals and UVs indexed apart) and 10 use
  layouts the reader does not know.

## The pieces

- Cut at a quarter, a half and three quarters of the root box along its long
  axis: b25 f75, b50 f50, b75 f25 and the middle half m50. A triangle across
  a cut is cut there (new vertices on its edges, shared with its neighbour),
  so the pieces of a split fit together; one lying on a cut goes to the
  lower piece. Only the hull is cut (the root, or its child with the most
  triangles beneath it, and on down); every other part (turret, gun, wing,
  nozzle) stays whole with what hangs from it on the piece its middle lies
  in (the owner saw a tank's gun cut off with the hull's front). A node left
  with nothing loses its geometry; flame nodes stay whole on every piece.
  Where the hull was cut, what it keeps is drawn again from inside, so the
  break does not show through it.
- Each piece mesh keeps the craft's root box (a patched box was never
  tried); the piece's own bounds go into its ODF (`[VrvWreck] box`, read by
  `WreckBox` for the wreck physics), and the piece does not collide with
  other objects (two whole-craft boxes would push each other).
- A piece burns (`effectHard1`) only if the wreck's fire point is on it.
- Size: ivscout00 is 226 KB, its front half 110 KB. The bundle's cap is
  128 MB; the pieces take what is left under 120 MB (about 46 MB: 24 of
  the 28 cut meshes, 221 wrecks); a wreck without pieces stays whole.

## The game's crash model beside the pieces

The owner's shots (2026-10-22): a scout's death left the pieces and a whole
scout in its own colours, thrown up and gone on touching the ground: the
game's crash model. The tank of the same test left only its pieces. The
game makes a kind's class from its ODF the first time it needs it and keeps
it; the test save had the scout (the player's ship) but no tank, and a
saved game's objects are made before the mission DLL (`Load` builds it)
mounts VRV's files. So the scout's class had the stock ODF, crash model on,
and `UseVehicleCrashOnDeath = false` of the projection never reached it.
The crash model has no handle (nothing new within 20 m in the game's list
0.2 s after the death), so the DLL cannot remove it.

`NoteKindsBeforeMount` (ClassicWrecks.h) lists the kinds in the world before
the mount; in a local game such a craft keeps the game's own death and gets
no wreck (`Wreck: <kind> was made before VRV's files were mounted` in
VRV.log). Network games build the wreck anyway, the same on every machine.
Still open: whether a new map's own objects (the BZN's player scout) are
made before the mount too (VRV.log `Wreck: kinds made before ...` at the
start of a new game tells), and whether a class made in one mission
survives into the next one of the same game session.

## Next

1. The chunks' texture inside (the owner): the inside walls as their own
   group with the ship bits' material (`iochnk01`), which needs its own
   vertices (the chunk UVs) and a head group for that material.
2. Scion craft: find what the game draws of a skinned mesh, then cut it.
3. Room: pieces for the cut meshes that did not fit (a cache outside the
   per-mission bundle, or pieces only for the races in the game).
