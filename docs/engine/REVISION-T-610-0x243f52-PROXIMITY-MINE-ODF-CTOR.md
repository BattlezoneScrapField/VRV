> Additive structural revision of a historically pinned page (unchanged). No behavioral claim is changed or added; only the exact body digest from the pinned capture is added.
> RVA: `0x243f52`
> Historical page: `PROXIMITY-MINE-ODF-CTOR-0x243f52.md`
> Historical page SHA-256: `41092034983a73cac2a1309b6d524002fe008c3f81535bc3b46768998d405e61`
> Revision ticket: T-610

# ProximityMineClass constructor at `0x243f52`

39 instructions in a 132-byte body (`FUN_01023f52`, VA `0x01023f52`). One caller: `0x243f3a`,
a wrapper that adds only the `call 0xe539be` epilog and returns (`ret 4`). The body chains the
MineClass layer `0x24032e`, installs the ProximityMineClass vtable, zeroes two dwords, and
reads two keys.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`.
Body SHA-256: `ef5ccfad411369f2a143dada608c886daf8bfb6f4d3e993b4ad34c2d53398c94`.
Disassembly is retained at `evidence/deep/coverage/capture-disassembly-0x243f52.txt`
(39 lines), census at `evidence/deep/coverage/scout-t109-0x243f52.json`.

<!-- procedure-contracts: 0x243f52 -->

## Contract

**Identity and base chain.** `call 0x102032e` at `0x1023f64` runs the MineClass layer
(documented at `0x24032e`); `mov dword ptr [edi], 0x11c292c` at `0x1023f6f` installs the
ProximityMineClass vtable, whose RTTI resolves to `.?AVProximityMineClass@@`. Section CRC
`0xfff92d26` in `edx` (`0x1023f78`, `0x1023fb6`).

**Zeroing.** `and dword ptr [eax], 0` / `and dword ptr [eax+4], 0` with `eax = edi+0x2760`
(`0x1023f69`–`0x1023f7d`) clear `+0x2760`/`+0x2764`.

**Trigger and suppress radii.** float reader `0xf4b0a5`: `triggerRadius` `0x18fa8d79` →
`+0x2760` (`0x1023f96`), `suppressRadius` `0x67edefaa` → `+0x2764` (`0x1023fc1`); defaults
from the same offsets of the `[ebp+8]` source (`esi`). `ret 8` at `0x1023fd3`.

## What remains unknown

- The trigger/suppress logic consuming these radii is outside this body; it establishes only
  the loads.
- Corpus: 5 files use ProximityMineClass keys, led by proxmine.odf.
- Why the wrapper at `0x243f3a` exists as a separate frame is not established by this batch.
