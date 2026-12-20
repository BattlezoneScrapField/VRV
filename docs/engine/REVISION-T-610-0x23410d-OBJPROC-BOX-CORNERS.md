> Additive structural revision of a historically pinned page (unchanged). No behavioral claim is changed or added; only the exact body digest from the pinned capture is added.
> RVA: `0x23410d`
> Historical page: `OBJPROC-BOX-CORNERS-0x23410d.md`
> Historical page SHA-256: `484d796051fd78f765f2292d4c6effb512f2591424697c2afef94bf0055c2882`
> Revision ticket: T-610

# Box corner builder at `0x23410d`

A 737-byte, 194-instruction body with eight stack arguments (`ret 0x20`). It
builds eight corners from two scaled vectors, optionally clips them against a
plane, writes four 0x24-byte vertices and derives a rotation matrix from a
sine/cosine table pair indexed by ten bits.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`.
Body SHA-256: `fa26d02b813079d434199279ed1abfe32a13fa5b108d60d34d3cdca96d68f3c0`.
Disassembly retained at `evidence/deep/coverage/capture-disassembly-0x23410d.txt`
(194 lines), census at `evidence/deep/coverage/scout-t101-0x23410d.json`.

<!-- procedure-contracts: 0x23410d -->

## Contract

#### RVA `0x23410d` (VA `0x101410d`) — eight corners, plane clip, rotation table

**Calling convention.** Frame-pointer thunk with eight stack arguments
(`ret 0x20` at `0x10143eb`); `[ebx+8]` is a context, `[ebx+0xc]` and
`[ebx+0x10]` are vector pointers, `[ebx+0x14]` an argument count,
`[ebx+0x20]` a scale and `[ebx+0x24]` a source pointer.

**Scale clamp.** When the argument count is below 2 the scale is clamped with
`minss` against `0x11fd5d8` (`0x101412f`–`0x1014144`).

**Corners.** The two vectors at `[ebx+0xc]` and `[ebx+0x10]` are scaled by the
scale factor and combined with the element's base `+0x30..+0x38` to form eight
corner values in the local block (`0x101415d`–`0x1014297`).

**Plane clip.** When byte `[context+0x5bc]` is non-zero, `FUN_01049f18` computes
a plane distance and the two affected corners are raised to at least that
distance with `maxss` (`0x10142a1`–`0x10142e6`).

**Vertices.** Four 0x24-byte vertices are copied from the local block to
`ecx+0`, `ecx+0x24`, `ecx+0x48` and `ecx+0x6c` (`0x10142eb`–`0x1014306`).

**Rotation.** The angle
`([edi+0x28] * [edi+0xc] + [edi+0x2c]) * [0x11fd668]` is converted to double,
added to `[0x1246528]`, and its low ten bits select entries from the tables at
`0x1494ca0` and `0x1495ca0`. The body writes the resulting sine/cosine pairs
into the matrix words at `+0x1c`, `+0x20`, `+0x40`, `+0x44`, `+0x64`, `+0x68`,
`+0x88` and `+0x8c` (`0x101430a`–`0x10143b2`).

**Texture coordinates.** Eight `movsd` stores copy four pairs of doubles from
`[ebx+0x24]` to `ecx+0xc`, `+0x30`, `+0x54` and `+0x78`
(`0x10143ba`–`0x10143dd`).

## What remains unknown

- The table-based rotation is measured (10-bit index, two 1024-entry tables);
  the angle units are not established beyond the multiplier `0x11fd668`.
- `FUN_01049f18` is inferred to be a plane-distance helper from its output use.
- The eight stack arguments are described by offset only.
- The meaning of the byte at `[context+0x5bc]` is not established.
