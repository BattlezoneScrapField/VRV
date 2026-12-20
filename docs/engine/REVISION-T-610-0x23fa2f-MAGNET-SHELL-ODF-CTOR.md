> Additive structural revision of a historically pinned page (unchanged). No behavioral claim is changed or added; only the exact body digest from the pinned capture is added.
> RVA: `0x23fa2f`
> Historical page: `MAGNET-SHELL-ODF-CTOR-0x23fa2f.md`
> Historical page SHA-256: `1a8d1e743f9e7890eaad5a44e08c030bdd7a3c0ff863868985831eff9d6616c8`
> Revision ticket: T-610

# MagnetShellClass constructor at `0x23fa2f`

212 instructions in a 912-byte body (`FUN_0101fa2f`, VA `0x0101fa2f`). One caller
(`0x23fa17`); same two-argument shape as `0x23ecd0` (`ret 8`), `[ebp+8]` the defaults source.
The body chains the OrdnanceClass hub at `0x24264c`, installs the MagnetShellClass vtable,
zeroes a 0x48-byte block at `+0x6d0`, and reads the same fifteen magnet/force keys as the mine
variant — minus `fireSound` — into a different, tighter layout.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`.
Body SHA-256: `df81399511f11f04f95c8296e3e97d064ae80c5228cfba49e64806248ef7426c`.
Disassembly is retained at `evidence/deep/coverage/capture-disassembly-0x23fa2f.txt`
(212 lines), census at `evidence/deep/coverage/scout-t109-0x23fa2f.json`.

<!-- procedure-contracts: 0x23fa2f -->

## Contract

**Identity and base chain.** `call 0x102264c` at `0x101fa42` runs the OrdnanceClass hub
(documented at `0x24264c`); `mov dword ptr [ebx], 0x11c1d00` at `0x101fa4f` installs the
MagnetShellClass vtable, whose RTTI resolves to `.?AVMagnetShellClass@@`.

**Zeroing.** `push 0x48` / `lea esi,[ebx+0x6d0]` / `call 0xe5458d` at `0x101fa47`–`0x101fa58`
clears the magnet block.

**Magnet keys (float reader `0xf4b0a5`, section CRC `0xd9231fc6`).** Defaults come from the
same offsets of the `[ebp+8]` source (`edi`): `triggerDelay` `0x0b9bb7c5` → `+0x6d0`
(`0x101fa78`), `fieldRadius` `0xba3b923a` → `+0x6d4` (`0x101faa3`), `objPushCenter`
`0x5224fd71` → `+0x6d8` (`0x101facc`), `objPushEdge` `0xc05b08bc` → `+0x6e0` (`0x101faf5`),
`objDragCenter` `0x20a0a06e` → `+0x6f0` (`0x101fb21`), `objDragEdge` `0xd5bb38fd` → `+0x6f8`
(`0x101fb4d`), `ordPushCenter` `0xe200896e` → `+0x6dc` (`0x101fba9`), `ordPushEdge`
`0x449a267b` → `+0x6e4` (`0x101fbd2`), `ordDragCenter` `0x9084d471` → `+0x6f4` (`0x101fbfe`),
`ordDragEdge` `0x517a163a` → `+0x6fc` (`0x101fc2a`).

**objDrag / ordDrag overrides.** `objDrag` `0xf4d4bef4` (`0x101fb6e`) reads into the
`objDragCenter` slot as scratch and, on `test al,al`, copies into the edge slot `+0x6f8`
(`0x101fb7f`–`0x101fb81`); `ordDrag` `0xb1923f5c` (`0x101fc4b`) does the same into `+0x6fc`
(`0x101fc5c`–`0x101fc5e`).

**Field gradients.** `0x101fc64`–`0x101fcd9` divides the four edge-minus-center differences by
`fieldRadius` (`[ebx+0x6d4]`): `(objPushEdge−objPushCenter)` → `+0x6e8` (`0x101fc83`),
`(ordPushEdge−ordPushCenter)` → `+0x6ec` (`0x101fc9f`), `(objDragEdge−objDragCenter)` →
`+0x700` (`0x101fcbb`), `(ordDragEdge−ordDragCenter)` → `+0x704` (`0x101fcd9`).

**TeamFilter.** int reader `0xf4aad6`, key `0x34cb08bf` → `+0x708` (`0x101fcee`); the clamp at
`0x101fcfb`–`0x101fd05` zeroes values below 0 or above 0x64.

**Force-mass scaling.** `forceMass` `0xafd04914` → `+0x70c` (`0x101fd2a`); `minForceMassScale`
`0x4c893ba9` → `+0x710` (`0x101fd56`) raised to 1e-4 (`maxss xmm0, dword ptr [0x11fd0a0]`,
`0x101fd6a`);
`maxForceMassScale` `0x1364327f` → `+0x714` (`0x101fd95`) raised to min+ε
(`0x101fda6`–`0x101fdb5`). `ret 8` at `0x101fdbc`.

## What remains unknown

- The runtime consumers of this magnet block (`+0x6d0`–`+0x714`) are outside this body; the
  mine variant uses a different layout for the same keys, and whether a shared magnet struct
  exists is not established here.
- Corpus usage is thin: 4 files use MagnetShellClass keys (sonicblast.odf, slamblast.odf among
  them).
- The hub at `0x24264c` fills `+0x610`–`+0x6cc` below this block; how the two blocks interact
  at runtime is outside this batch.
