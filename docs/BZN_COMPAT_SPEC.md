# Map compatibility conversion

The public 2.0.185 map reader does not consume the per-craft `ejectRatio` field
that later builds serialize immediately after `curPilot`. Both files can declare
map version 1196. Passing the later record sequence directly to 185 shifts its
remaining reads; the first independently observed disagreement was a vector
record expected while an extra float remained in the input.

The converter supports reviewed BZN versions 1196, 1197 and 1200
(`saveType = 0`), in binary or text.
It identifies each complete object header and the craft prefix, then verifies the
physics record sequence before changing the extra field. An unrecognized craft
sequence is an error. Geometry, transforms, paths, object identifiers, terrain
references, mission DLL name, and every unrelated byte are preserved.

The reviewed 1197/1200 files also serialize a team mask named `isDamped`
between `isVisible` and `EffectsMask`. The 185 reader does not consume that
record. The converter removes it only after verifying that common-object
record sequence and retains its exact original bits in the sidecar. It does
not claim to implement a newer executable's damping behavior.

Conversion to 185 removes only the extra field and writes a sidecar with original
bytes, positions, object identities, and input/output SHA-256 hashes. Conversion
back to the later layout uses a matching sidecar to restore the exact original
bytes. A genuinely old map without such a sidecar requires an explicit ejection
ratio when adding the field. An edited file does not qualify for offset-based
restoration against an older hash.

The input is never overwritten. The output retains the map's filename, because
the engine can use the embedded `msn_filename` to locate the actual map. Changes
to terrain files or resaving through a running mission are not required.

File-layout compatibility and byte-exact restoration are separate from gameplay
acceptance. A sidecar preserves later-only instance data; it does not add an API
or a new engine behavior to the old executable.

## Usage

Python 3.10 or later is a developer/conversion requirement. The finished
Workshop item contains converted owned maps and restoration metadata; players
do not run Python or an external installer.

```powershell
python tools/bzn_compat.py inspect 'path/to/map.bzn'
python tools/bzn_compat.py convert 'path/to/map.bzn' --to 185 --output-dir 'output'
python tools/bzn_compat.py restore 'output/map.bzn' --output-dir 'restored'
python tools/bzn_compat.py convert-pack '../vac34_maps' --to 185 --output-dir '../converted-vac34'
```

Keep a map and its `.bzn.compat.json` together for restoration. The package
builder places proofs in `VRV Documents/MapCompatibility/<folder>/`; use
`restore --metadata '<proof path>'` for a packaged map. A repeated conversion
retains the original restoration proof. A changed map or mismatched proof
cannot be restored using stale offsets.

Pack conversion copies terrain, sky, water, textures and descriptions exactly.
It refuses overlapping source/output trees and different existing output. A
bad map is rejected during preflight before any output is written. Older map
formats are not rewritten by this converter.

## Terrain downgrade (TER v6 -> v5)

Editors from 2.0.206 onward save the terrain file as `TERR` version 6. The
public 2.0.185 terrain reader rejects any version above 5
(`Unsupported version %d in terrain`, terrain.cpp line 1134 in capture
`public-2.0.185-live.exe`, SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`).
The 2.0.209.1 reader (capture `community-port-209`, SHA-256
`46f72d02ef9dfb75c33a3954e6b3bb1d11def12ed600cd561f43bb2a77e22458`) accepts
version 6 and reads one additional 4-byte field per terrain cluster, after
the version-5 tail (stored at cluster+2908); for older versions that field
is zero-initialized. No other part of the cluster block changed: the v5
per-cluster layout is a flags byte, then heights (1024 bytes or a 4-byte
repeat value), colors (768 or 3), three texture alpha layers (256 or 1
each), one extra layer (256 or 1), and a 4-byte tail.

`tools/ter_v6_to_v5.py` downgrades a version-6 terrain to version 5 by
removing that 4-byte field from every cluster and rewriting the header
version. The walk is validated end to end: the input must parse to exact
end-of-file over the full cluster grid, and the output must re-parse the
same way. When the extra field is zero in every cluster (as in the reviewed
`Lilypad.TER`, all 16384 clusters), the downgrade is lossless. The original
file is never modified.

```powershell
python tools/ter_v6_to_v5.py 'input/Lilypad.TER' 'output/Lilypad.TER' A
```

Version-5 and older terrain files are copied unchanged. The `WAT`, `SKY`
and `TRN` companions of a 2.0.206+ map keep their older formats and need no
conversion. Terrain downgrade and map conversion are separate steps: a
`.bzn` converted for 185 still needs its `.TER` downgraded when the terrain
was saved by a newer editor.

## Engine evidence

All ten converted owned binary maps loaded on the measured public 185
executable. Their original files remain unchanged; all ten restore exactly.
The broader dependency inventory also exposed `admemvolcvsr.bzn`,
`STBolt.bzn` and `vsrterrace2.bzn` with the additional damping field.
The catalogue campaign reached MISSION on all 190 entries. Native startup
preparation subsequently loaded all three newer dependency maps and the
renamed `vsrIX7Forts` as the first playable map in the same process. Native
conversion agrees byte for byte with this developer tool. Conversion and map
loading remain separate from a two-client gameplay verdict.

The native player path uses an owned empty startup mission, `VrvPrepare.dll`,
and a private leased `MapRuntime` overlay. It prepares copies before playable
objects are read, then returns to the menu without a confirmation dialog.
Missing old filename companions receive local aliases only when their matching
source exists; their terrain and asset bytes are unchanged. No third-party map
geometry is added to the Workshop item, and the player needs no Python script.
