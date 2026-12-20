> Additive structural revision of a historically pinned page (unchanged). No behavioral claim is changed or added; only the exact body digest from the pinned capture is added.
> RVA: `0x230232`
> Historical page: `OBJPROC-EFFECT-EMIT-0x230232.md`
> Historical page SHA-256: `0addb0ee293fe632752c1d16fac4311d395f15195396dce815d026ff6d78e42e`
> Revision ticket: T-610

# Effect emitter at `0x230232`

A 922-byte, 219-instruction per-frame body. For each live element it resolves an
interpolated scale, tests the element's matrix for visibility, allocates a
vertex stream, copies the element matrix scaled by that factor and submits a
textured quad batch.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`.
Body SHA-256: `55d7ae36f7dceb0e6ac967729066e7c0bd6d772c0f705584e0c9e26b86a788ac`.
Disassembly retained at `evidence/deep/coverage/capture-disassembly-0x230232.txt`
(219 lines), census at `evidence/deep/coverage/scout-t101-0x230232.json`.

<!-- procedure-contracts: 0x230232 -->

## Contract

#### RVA `0x230232` (VA `0x1010232`) — scaled matrix, quad batch, texture frame

**Calling convention.** `thiscall` with one stack argument (`ret 4` at
`0x10105c9`); `[ebp+8]` is the view object.

**Scale.** `xmm1 = this+0x5a4 * [element+0xc]`, clamped to `[0, 1]`; the interval
`[this+0x594]`, `[this+0x598]` is interpolated into `[esp+0x18]`, and its square
drives the matrix copy (`0x1010280`–`0x10102e2`).

**Visibility.** The element object at `[element+8]` plus `0x30` is tested with
`FUN_0109bbd0(&matrix, scale)`; only a true return continues
(`0x10102e7`–`0x10102ee`). `FUN_010a7410(this+0x5d0)` checks the stream capacity
and `FUN_0100c8e9(this, &local, element+0x18)` fills the local block; a value at
`[esp+0xbc]` not above `0x11fd04c` skips the element
(`0x10102f4`–`0x1010334`).

**Vertex stream.** `FUN_010a7680(0x24, 1, ...)` allocates
`0x24 * [this+0x5d0]` bytes; a loop copies 0x24 bytes per item from
`[this+0x5b0] + offset` into the stream and advances the destination by 0x24
(`0x101033a`–`0x10103bc`).

**Matrix.** The 4x4 matrix at `[element+8]` is copied to the local block and six
of its floats are multiplied by the interpolated scale `xmm4`
(`0x10103c5`–`0x10104c9`).

**Render object.** `FUN_0110df68(0x140)` plus `FUN_010a93c0` allocate and
construct the object; `FUN_010a9440(ctx+0x540, ctx+0x53c, 0, flags | 0x8210, 1)`
binds it; the source matrix is attached with `FUN_010a9320`
(`0x10104d1`–`0x1010523`).

**Texture frame.** `FUN_01116630` fills the local matrix that is copied into
`+0xd0`, `+0xe0`, `+0xf0` and `+0x100`. The texture index is
`[this+0x5d8] / 3`, pushed with `[this+0x5d4]`, `[this+0x5d0]`, 3 and the
stream pointer into `FUN_010a93e0`; `FUN_010a9500` submits it
(`0x1010523`–`0x101059a`).

## What remains unknown

- `+0x5d0`, `+0x5d4` and `+0x5d8` are counts/frames by use; their exact units are
  not established.
- `FUN_01116630` is unnamed; the matrix it returns is copied but not interpreted.
- `flags | 0x8210`, `0x12f8c9c` and `0x11fd04c` are recorded by value, not by
  meaning.
- The condition tested at `[esp+0xbc]` comes from `FUN_0100c8e9`; that helper's
  output layout is outside the batch.
