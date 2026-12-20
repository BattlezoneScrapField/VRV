> Additive structural revision of a historically pinned page (unchanged). No behavioral claim is changed or added; only the exact body digest from the pinned capture is added.
> RVA: `0x232465`
> Historical page: `OBJPROC-SEGMENT-BUILD-0x232465.md`
> Historical page SHA-256: `3d55ce20c38bb89a299eccf489ce7b43975297d0ef85688c444b280a845b69b6`
> Revision ticket: T-610

# Segment batch at `0x232465`

A 752-byte, 187-instruction body. It culls the element, allocates a stream, then
builds two quad strips per element through `FUN_01012755` and submits one render
object with a fixed texture slot.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`.
Body SHA-256: `f3d476843e6f642be3178be071d05dc1f040884d1b1ee56afa00351724f02dfe`.
Disassembly retained at `evidence/deep/coverage/capture-disassembly-0x232465.txt`
(187 lines), census at `evidence/deep/coverage/scout-t101-0x232465.json`.

<!-- procedure-contracts: 0x232465 -->

## Contract

#### RVA `0x232465` (VA `0x1012465`) — two strips, one submit

**Calling convention.** `thiscall` with one stack argument (`ret 4` at
`0x1012752`); `[ebp+8]` is the view object.

**Culling.** The element object at `[element+8]` contributes position `+0x30`
and radius; the squared distance against `[view+0x570..+0x57c]` and
`FUN_0109ba50` reproduce the batch's visibility test
(`0x10124b4`–`0x1012584`).

**Capacity.** `FUN_010a7410(8)` and `FUN_010ad5a0(0xc)` gate the allocation of
the stream by `FUN_010a7680` (`0x101258a`–`0x10125be`).

**Matrix copy.** The 4x4 matrix at `[element+8]` is copied into the local block,
and `FUN_0101255` is called with the matrix, `element+0x18` and the local
pointer (`0x10125e6`–`0x1012621`).

**Two strip passes.** The body calls `FUN_01012755` twice: the first with the
object at `[esp+0x1c]`, the matrix and a scale derived from
`[ecx+0x34]`; the second with the same matrix after subtracting products of
`[edi+0x5b0]` and the matrix row. The scale for the second pass is
`[ecx+0x34] / [edi+0x5b0]` (`0x1012626`–`0x10126ad`).

**Submit.** `FUN_0110df68(0x140)`, `FUN_010a93c0`, `FUN_010a9440(..., flags |
0x8210, 1)`, matrix copy with `FUN_010a9320`, then
`FUN_010a93e0(..., 8, 0, 4, ..., [0x12f8cbc])` and `FUN_010a9500`
(`0x10126be`–`0x1012728`).

## What remains unknown

- The second pass's parameter arithmetic is recorded by value; the intended
  geometry (offset strip) is inferred.
- `FUN_0101255` and `FUN_01012755` are named only by their call positions.
- The constant `0x12f8cbc` is a texture or state slot by position, not by name.
- The relationship between the element's matrix and the view matrix is not
  established beyond the copy.
