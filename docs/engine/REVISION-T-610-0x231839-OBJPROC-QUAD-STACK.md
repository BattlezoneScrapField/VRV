> Additive structural revision of a historically pinned page (unchanged). No behavioral claim is changed or added; only the exact body digest from the pinned capture is added.
> RVA: `0x231839`
> Historical page: `OBJPROC-QUAD-STACK-0x231839.md`
> Historical page SHA-256: `2adb40eeb39d4abb8f4c536230d5738eb17d73c737f4bbe44cc02d03047ade24`
> Revision ticket: T-610

# Indexed quad stack at `0x231839`

The largest body of the batch (1,647 bytes, 423 instructions). It resolves a
hash-table entry per index, transforms a point and two axes by a 4x4 matrix,
normalises with a fast inverse square root and emits four 0x24-byte vertices per
index before submitting one render object.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`.
Body SHA-256: `1f77f2ee87401894d6de6530b20ccc3f654660ab196650298455af7a59ed84e3`.
Disassembly retained at `evidence/deep/coverage/capture-disassembly-0x231839.txt`
(423 lines), census at `evidence/deep/coverage/scout-t101-0x231839.json`.

<!-- procedure-contracts: 0x231839 -->

## Contract

#### RVA `0x231839` (VA `0x1011839`) — hash lookup, 4x4 transform, four vertices

**Calling convention.** `thiscall` with one stack argument (`ret 4` at
`0x1011ea5`); `[ebp+8]` is the view object.

**Per-element gate.** `[element+8]` must be non-null and `[element+0x38]` must be
non-zero; the latter is clamped to `0xff` by `cmovge` and becomes the index count
(`0x1011874`–`0x10118b1`).

**Culling.** Position `[object+0x30..0x38]` and radius `[object+0x38]`, the view
position `[view+0x570..+0x57c]`, the squared-radius comparison and the
`FUN_0109ba50` test reproduce the visibility pattern of the batch
(`0x10118d5`–`0x101196b`).

**Capacity.** `index_count * 6` and `index_count * 4` are computed, checked by
`FUN_010a7410` and `FUN_010ad5a0`, then `FUN_010a7680` allocates the stream
(`0x1011971`–`0x10119b4`).

**Index resolution.** `[element+0x34]` is the base and `[element+0x38]` the
count; the loop indexes a structure whose `[+8]` is a mask and `[+4]` an array:
`slot = (mask) & index`, `entry = array[slot]`. The entry's `+0xc` is a
normalised alpha, clamped by the constants at `0x11fd27c`
(`0x10119d9`–`0x1011a2f`).

**Transform.** A 4x4 matrix at `[element+8]` is applied to the entry's point
(`+0`, `+4`, `+8`) and two axes (`+0x10..0x18`, `+0x20..0x28`); the result is
normalised by the reciprocal-square-root constant `0x5f375a86` with a single
Newton step using `0x11fd1d4` and `0x11fd330`
(`0x1011a5a`–`0x1011b90`).

**Vertices.** Four 0x24-byte vertices are built around the transformed centre
with the scaled axes and passed to `FUN_00df5687` at
`0x1011ba0`, `0x1011c37`, `0x1011cd1` and `0x1011d66`.

**Submit.** `FUN_0110df68(0x140)`, `FUN_010a93c0`, `FUN_010a9440(..., flags |
0x8210, 1)`, matrix copy with `FUN_010a9320`, then `FUN_010a93e0` with
`index_count * 6 / 3`, `[0x12f8cb8]` and `FUN_010a9500`
(`0x1011e09`–`0x1011e82`).

## What remains unknown

- The hash structure at `[element+0x34]` is measured as mask plus array; its
  ownership and entry type are not established.
- The mapping from the entry's normalised alpha to the emitted colour is not
  readable here.
- `FUN_00df5687` is called with vertex triples but is unnamed.
- The reciprocal-square-root sequence is recognised by its constant, not by a
  named helper.
