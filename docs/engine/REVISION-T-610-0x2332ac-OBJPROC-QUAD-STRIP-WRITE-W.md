> Additive structural revision of a historically pinned page (unchanged). No behavioral claim is changed or added; only the exact body digest from the pinned capture is added.
> RVA: `0x2332ac`
> Historical page: `OBJPROC-QUAD-STRIP-WRITE-W-0x2332ac.md`
> Historical page SHA-256: `97e511ff4a113495f1b6d83cffcd6402fb732e99a6ea16943314d76df2c6451a`
> Revision ticket: T-610

# Quad strip writer with lifted w at `0x2332ac`

A 469-byte, 125-instruction sibling of `0x232755`. It writes the same four
0x24-byte vertices but lifts the w component of the middle pair by 1.0f
(`0x11fd1d4`), which distinguishes the two strip variants.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`.
Body SHA-256: `20e820b47eaa85aa686386f9ceaa4a8697e4ffff8c73de800eb658908aa6ae1f`.
Disassembly retained at `evidence/deep/coverage/capture-disassembly-0x2332ac.txt`
(125 lines), census at `evidence/deep/coverage/scout-t101-0x2332ac.json`.

<!-- procedure-contracts: 0x2332ac -->

## Contract

#### RVA `0x2332ac` (VA `0x10132ac`) — four vertices, lifted middle w

**Calling convention.** Same custom shape as `0x232755`: `ecx` destination,
`edx` context, stack arguments at `[ebp+8]`, `[ebp+0xc]`, `[ebp+0x10]`, plain
`ret` (`0x1013480`).

**Interpolation.** `[edx+0x594]`, `[edx+0x598]` interpolated by `[ebp+0xc]`,
then `FUN_0100c8e9(edx, &local, ...)` (`0x10132bc`–`0x10132ec`).

**Segment.** The descriptor's direction `[+0x10..+0x18]` and scalar `[+0]` are
scaled and added to `[+0x30..+0x38]`; four vertices are written at `ecx+0x24`,
`ecx+0x48`, `ecx+0x6c` and `ecx+0x90` (`0x10132f1`–`0x1013468`).

**Lifted w.** The first vertex's `+0x1c` is cleared; before the third vertex the
body executes `addss xmm3, [0x11fd1d4]` (1.0f), so the middle pair starts at
`w = 1.0f`; the fourth vertex carries `w = 1.0f` explicitly
(`0x10133bc`, `0x10133c0`, `0x10134b6`).

**Emission.** Four `FUN_00df5687` calls with the local matrix; the helper returns
`ecx+0x90` (`0x10133fd`–`0x1013480`).

## What remains unknown

- The functional difference from `0x232755` beyond the lifted w is not visible in
  this body; the two variants are likely paired strip halves.
- The descriptor field names remain unmeasured.
- `FUN_00df5687` is unnamed; emission is inferred from the 0x24 stride.
- The consumer of the two strip variants is outside the batch.
