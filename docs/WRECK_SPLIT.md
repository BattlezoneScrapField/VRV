# Split wrecks

The owner's request (2026-10-22): a wreck sometimes breaks apart. A quarter
of the wrecks split in two; the harder the killing blow, the likelier a
split, and the heaviest blows split it in three; the hull breaks where the
last hit struck, the piece broken off is bigger for a harder blow, the
pieces fly apart; now and then it breaks straight through the middle.

## Where it stands

Built (the foundation):

- `src/shared/WreckSplit.h`: the decision, engine-free and tested
  (`tools/tests/ClassicWrecksTests.cpp`, `Test-ClassicWrecks.ps1`).
- The killing blow: `NoteWreckBlow` (`ClassicWrecks.cpp`) keeps each craft's
  last hit on its hull, from the damage callback of every mission DLL.
- At a craft's death `SpawnClassicWreck` decides its wreck's plan with three
  lockstep random numbers and writes it to VRV.log (the first 24 a mission):
  `Wreck split: vrv_wreck_ivscout two along, cut at 0.625, the front broken
  off, kick 3.2 m/s (blow 0.30 of the hull, place from owner: 0.00 0.00 1.00)`.

Not built: the pieces. The wreck still lands whole: its pieces need meshes
cut from the craft's, and the cut needs one probe in the game first (below).

## The rules (`DefaultRules`)

- Power: the killing blow's hull damage over the craft's max hull.
- A split at all: 25 %, rising with the square of power to 85 % at power
  0.6 (a heavy blow) and above.
- Three pieces: half of a heavy blow's splits, in thirds of the length; the
  struck third is the one at the blow.
- Two pieces: the piece struck breaks off. Struck at an end (or anywhere
  outside the middle third of the length): that end, a quarter of the hull
  from a light blow up to half from a heavy one. Struck in the side within
  the middle third: the left or right side, cut at 0.3 or 0.5 of the width.
  A tenth of the splits go straight through the middle. Where the blow's
  place is unknown, either end by chance.
- The pieces fly apart at 4 m/s times 0.5 + power (2 .. 6 m/s), on top of
  the wreck's usual throw.
- The long axis is the hull box's z unless x is longer, never its height.
  Cut positions snap to the cuts the meshes are made at: along 0.25, 0.375,
  0.5, 0.625, 0.75; across 0.3, 0.5, 0.7.

## The killing blow

- The damage callback (`SetPreDamageCallback`) is now subscribed for every
  mission DLL. `DLLBasePreDamageCallback` runs the mission's own
  `PreDamage` first (Instant and Strategy02: shields), then passes what the
  hull takes (`DAMAGE::value`) to `NoteWreckBlow`.
- Only the lockstep world (0) keeps blows, so every machine decides the
  same split. A craft dies on the turn of its killing blow, so nothing is
  saved; a blow older than 2 s at the death is not counted.
- Where it struck: `DAMAGE` has no hit position. The blow struck the side
  facing what dealt it: the damaging object (`DAMAGE::source`) when it is a
  live object, else its owner (`DAMAGE::owner`). The point where the line
  from the hull box's centre to that object leaves the box, in the box's
  axes (-1 .. 1), is the place (`StruckAt`). Whether `source` is ever the
  ordnance itself (then the place is exact) is not known yet: VRV.log names
  which one gave the place ("place from source" or "from owner").

## The mesh (DOCB, `.msh`)

Measured 2026-10-22 with `tools/Read-DocbMesh.py` on the installed game and
a runtime session:

- Header: `DOCB`, u32 version 1, u32 layout 1, at 48 the length after the
  52-byte header; the root name (u16 length with its 0) and the root box:
  sphere radius, 4x4 frame, three half-extents (`WreckBox.h` reads it).
- Then the whole model once more as one polygon mesh ("head"): after seven
  u32 words, count-prefixed streams of positions (12 bytes), normals (12),
  UVs (8) and vertex colours (4), then faces (a count, 20 bytes each: a u16,
  then three position, three normal and three UV indices) and more not yet
  decoded. ivscout00: 1545 vertices and 1488 faces; 145 KB of the 233 KB
  file.
- At the tail, to END (`f147bbe3`) at the file's end: the node hierarchy
  (`Read-DocbMesh.py` describes its layout): per node a local matrix,
  collision planes (one per triangle), interleaved vertices (position,
  normal, UV: 32 bytes), material groups with their material and textures
  and one u16 index buffer. Read: 719 of 907 stock meshes (the rest mostly
  buildings and animated deploy meshes), 70 of the 77 meshes the projected
  wrecks use (5 fail, all animated: the recyclers `evrecy`/`fvrecy`, the
  artillery `evartl`/`fvartl_skel` and `fvtitan_skel`; 2 not found), with
  1576 nodes and 109,540 triangles.
- A session's dark wreck meshes: 41 files, 16.1 MB, the largest 1.47 MB.

Open: which copy the game draws. The tail holds the materials and the
interleaved Direct3D vertex layout, so it is most likely what is drawn and
the head the collision copy; this is not proven.

## Next: the pieces

1. Probe (one game run): a copy of `ivscout00.msh` whose tail triangles of
   one node are made degenerate (all three indices one vertex), seen on a
   scout in the game; then the same for the head's faces. What vanishes
   tells which copy to cut.
2. Cut in the projection, beside `ProjectDarkWrecks` (`RuntimeFx.h`), from
   the player's own files as the dark wrecks are: a piece keeps the
   triangles whose centre lies on its side (the ragged edge reads as a
   break) and the others become degenerate in place, so the file keeps its
   layout; its root box is patched to the piece's bounds, which also gives
   the piece's contact box (`WreckBox`).
3. Size: 19 pieces per mesh at the cuts above, at full size each, would be
   about 570 MB a session. Fewer cuts (0.25, 0.5, 0.75 along, 0.5 across,
   the middle third: 9 pieces), pieces only for the races in the game, or a
   writer that keeps only a piece's vertices bring it down.
4. Pieces as wrecks: `vrv_wreck_<craft>_<piece>` ODFs, built where the
   whole wreck would be, pushed apart along the cut axis by the plan's kick.
