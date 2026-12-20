> Additive structural revision of a historically pinned page (unchanged). No behavioral claim is changed or added; only the exact body digest from the pinned capture is added.
> RVA: `0x23ecd0`
> Historical page: `MAGNET-MINE-ODF-CTOR-0x23ecd0.md`
> Historical page SHA-256: `8c22337ee5b3d8331fcdef43c728e28d437dc36ac564953f7f1ccd479bad958d`
> Revision ticket: T-610

# MagnetMineClass constructor at `0x23ecd0`

227 instructions in a 979-byte body (`FUN_0101ecd0`, VA `0x0101ecd0`). One caller
(`0x23ecb8`); `ecx` is the new object and the body takes two stack arguments (`ret 8`),
`[ebp+8]` being a defaults source of the same layout. The body chains the MineClass layer at
`0x24032e`, installs the MagnetMineClass vtable, zeroes the magnet block, and reads sixteen
ODF keys of the magnet force field through the engine's paramdb accessor family.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`.
Body SHA-256: `dc77363287ef4879e262ab7f5f30f34442694792445f2e30149642e1729d0709`.
Disassembly is retained at `evidence/deep/coverage/capture-disassembly-0x23ecd0.txt`
(227 lines), census at `evidence/deep/coverage/scout-t109-0x23ecd0.json`.

<!-- procedure-contracts: 0x23ecd0 -->

## Contract

**Identity and base chain.** `call 0x102032e` at `0x101ece2` runs the MineClass layer
(documented at `0x24032e`); `mov dword ptr [ebx], 0x11c1b50` at `0x101ecf2` installs the
MagnetMineClass vtable, whose RTTI resolves to `.?AVMagnetMineClass@@`.

**Zeroing.** `0x101ece7`–`0x101ecfb` clears 0x8c bytes at `[ebx+0x2760]` and `0x101ed00`–
`0x101ed0b` clears 0x40 bytes at `[ebx+0x2764]` through the memset helper `0xe5458d`.

**fireSound string and hash.** `0x101ed10`–`0x101ed2c` reads key `0xe099126e` (`fireSound`)
as a 0x40-byte string into `[ebx+0x2764]` through `0xf4ac31`, default taken from
`[defaults+0x2764]`; `call 0x110dd81` at `0x101ed34` hashes the buffer and `0x101ed45` caches
the CRC at `[ebx+0x27a4]`.

**Magnet keys (float reader `0xf4b0a5`, section CRC `0xc07dd136` in `edx`).** Each read takes
its default from the same offset of the `[ebp+8]` source: `triggerDelay` `0x0b9bb7c5` →
`+0x2760` (`0x101ed5e`), `fieldRadius` `0xba3b923a` → `+0x27a8` (`0x101ed89`),
`objPushCenter` `0x5224fd71` → `+0x27ac` (`0x101edb2`), `objPushEdge` `0xc05b08bc` →
`+0x27b4` (`0x101eddb`), `objDragCenter` `0x20a0a06e` → `+0x27c4` (`0x101ee07`),
`objDragEdge` `0xd5bb38fd` → `+0x27cc` (`0x101ee33`), `ordPushCenter` `0xe200896e` →
`+0x27b0` (`0x101ee8f`), `ordPushEdge` `0x449a267b` → `+0x27b8` (`0x101eeb8`),
`ordDragCenter` `0x9084d471` → `+0x27c8` (`0x101eee4`), `ordDragEdge` `0x517a163a` →
`+0x27d0` (`0x101ef10`).

**objDrag / ordDrag overrides.** `objDrag` `0xf4d4bef4` (`0x101ee54`) and `ordDrag`
`0xb1923f5c` (`0x101ef31`) are read into the respective center slot as scratch and, when the
reader returns found (`test al,al`), copied over the edge slot: `mov dword ptr
[ebx+0x27cc], eax` at `0x101ee67` and `mov dword ptr [ebx+0x27d0], eax` at `0x101ef44`.

**Field gradients.** `0x101ef4a`–`0x101efbf` divides the four edge-minus-center differences by
`fieldRadius` (`divss xmm0, [eax]` with `eax = ebx+0x27a8`): `(objPushEdge−objPushCenter)` →
`+0x27bc` (`0x101ef69`), `(ordPushEdge−ordPushCenter)` → `+0x27c0` (`0x101ef85`),
`(objDragEdge−objDragCenter)` → `+0x27d4` (`0x101efa1`), `(ordDragEdge−ordDragCenter)` →
`+0x27d8` (`0x101efbf`).

**TeamFilter.** int reader `0xf4aad6`, key `0x34cb08bf` → `+0x27dc` (`0x101efd4`); the clamp
at `0x101efe1`–`0x101efeb` zeroes any value below 0 or above 0x64.

**Force-mass scaling.** `forceMass` `0xafd04914` → `+0x27e0` (`0x101f00e`); `minForceMassScale`
`0x4c893ba9` → `+0x27e4` (`0x101f03a`) raised to the 1e-4 constant at `0x11fd0a0` (`maxss`,
`0x101f04e`); `maxForceMassScale` `0x1364327f` → `+0x27e8` (`0x101f079`) then raised to
min+ε (`addss xmm0, dword ptr [0x11fd0a0]` at `0x101f08a`, `maxss xmm0, dword ptr [esi]`
at `0x101f095`). `ret 8` at `0x101f0a0`.

## What remains unknown

- The runtime consumers of the magnet block (`+0x2760`–`+0x27e8`) are outside this
  constructor; this body establishes only how the fields are loaded.
- `fireSound`, `TeamFilter` and the force-mass family occur in no corpus ODF (12 files use the
  other MagnetMineClass keys, led by mcurmin.odf, with objDrag/ordDrag in stayput.odf), so
  their in-corpus behaviour is untested.
- The second stack argument `[ebp+0xc]` is only forwarded to `0x24032e`; its meaning is not
  established by this body.
- Whether any other body writes the magnet block is outside this batch.
