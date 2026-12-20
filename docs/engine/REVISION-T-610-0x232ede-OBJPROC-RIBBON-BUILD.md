> Additive structural revision of a historically pinned page (unchanged). No behavioral claim is changed or added; only the exact body digest from the pinned capture is added.
> RVA: `0x232ede`
> Historical page: `OBJPROC-RIBBON-BUILD-0x232ede.md`
> Historical page SHA-256: `b1875afc747a956c8ae985cc28b7e357a7dfd04f8b5e4c86d5fe9759219672b5`
> Revision ticket: T-610

# Ribbon builder at `0x232ede`

A 974-byte, 257-instruction body. It computes one sinusoidal phase from a
per-object rate, culls each element, then builds a ribbon strip between
consecutive points of the element's point array and submits one render object.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`.
Body SHA-256: `3358cc0ad51a8dada900e89582b4e2edbe42454732c3c942de673f03905e28da`.
Disassembly retained at `evidence/deep/coverage/capture-disassembly-0x232ede.txt`
(257 lines), census at `evidence/deep/coverage/scout-t101-0x232ede.json`.

<!-- procedure-contracts: 0x232ede -->

## Contract

#### RVA `0x232ede` (VA `0x1012ede`) — sin phase, segment loop, ribbon strip

**Calling convention.** `thiscall` with one stack argument (`ret 4` at
`0x10132a9`); `[ebp+8]` is the view object.

**Phase.** The engine singleton `0x12a8e18` supplies `+0xb4`; the product
`this+0x5b8 * [engine+0xb4]` is converted to double and passed to the import
slot `0x11337ac` with the constant from `0x11fd3e0`; the float result lands at
`[esp+0x10]` (`0x1012eea`–`0x1012f32`).

**Element gate.** `[element+0x2c]` must exceed 1 (at least two points). The
array is `[element+0x28]`; the first two entries give the segment endpoints
(`0x1012f4f`–`0x1012f7b`).

**Box cull.** The body builds the segment's centre and half extents from the two
points, scales the half extents by `0x11fd1d4` (0.5) and tests the resulting box
against `[view+0x570..+0x57c]`; `FUN_0109ba50` is the final visibility gate
(`0x1012f72`–`0x1013093`).

**Allocation.** `segment_count * 0xc - 0xc` and `segment_count * 4` gate
`FUN_010a7410`, `FUN_010ad5a0` and `FUN_010a7680`; the stream is zeroed with
`FUN_00e5458d` (`0x1013099`–`0x1013110`).

**Segment loop.** The first segment is built from `[element+0x28][0]` with the
radius at `+0x40` and the interpolated value at `+0x44`; each following segment
uses the next point and the previous radius, and every segment calls
`FUN_010132ac` with the scale and the local matrix
(`0x1013115`–`0x1013207`).

**Submit.** `FUN_0110df68(0x140)`, `FUN_010a93c0`,
`FUN_010a9440(..., flags | 0x210, 1)`, matrix copy with `FUN_010a9320`, then
`FUN_010a93e0` with `index_count / 3`, `[0x12f8cc0]` and `FUN_010a9500`
(`0x1013219`–`0x101328c`).

## What remains unknown

- The radius interpolation at `+0x40`/`+0x44` is recorded by offset; the field
  names are not established.
- The sine import at `0x11337ac` is named by its use as a periodic phase, not by
  a readable symbol.
- `FUN_010132ac` is the paired writer; its contract is documented in the
  neighbouring page.
- The ribbon's texture slot `0x12f8cc0` is identified by position only.
