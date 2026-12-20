> Additive structural revision of a historically pinned page (unchanged). No behavioral claim is changed or added; only the exact body digest from the pinned capture is added.
> RVA: `0x22e350`
> Historical page: `OBJPROC-EFFECT-ANIMATE-0x22e350.md`
> Historical page SHA-256: `5d933ca5618a4c0fd9778d95e0f162acab7e406a39163c53dbd72c7c04e0e69e`
> Revision ticket: T-610

# Effect instance animator at `0x22e350`

A 388-byte, 100-instruction per-frame body that walks the instance array in
reverse, advances each element's clock by the supplied delta, computes a clamped
alpha and derives three scaled output floats from the element's virtual state.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`.
Body SHA-256: `8e1b2693b28f659b62fb549d5dfbf7b5321e6a0be0ffce34f7e0296144aabad9`.
Disassembly retained at `evidence/deep/coverage/capture-disassembly-0x22e350.txt`
(100 lines), census at `evidence/deep/coverage/scout-t101-0x22e350.json`.

<!-- procedure-contracts: 0x22e350 -->

## Contract

#### RVA `0x22e350` (VA `0x100e350`) — clamped alpha, reverse walk, virtual writes

**Calling convention.** `thiscall` with one stack argument (`ret 4` at
`0x100e4d1`); `[ebp+8]` points to a float delta, read at `0x100e36a`.

**Reverse loop.** `[edi+8]` is the count; the body starts at the last array slot
(`[array + count*4 - 4]`) and decrements both the offset and the count
(`0x100e38d`–`0x100e4ba`).

**Dead instance.** When `[element+8]` is zero the body calls the element's
vtable slot 0 with argument 1 (`0x100e4a4`–`0x100e4aa`).

**Alpha.** `alpha = this+0x5a4 * [element+0xc]`, clamped to `[0, 1]` by a
`comiss`/`minss` pair with the constant at `0x11fd27c`
(`0x100e3a8`–`0x100e3ce`).

**Pose interpolation.** `FUN_0100c4aa(this, &out, alpha)` fills the local block at
`[esp+0x14]` (`0x100e3d4`). The interval `[this+0x594]`, `[this+0x598]` is then
interpolated by alpha, and two scale terms are formed as
`[this+0x5c4] / (x*x + 1.0f)` and `[this+0x5c0] / (x + 1.0f)` using the
constants at `0x11fd060` (`0x100e3f2`–`0x100e437`).

**Writes.** `FUN_010ac180` is called before storing the interpolated value at
`[instance+0x1b4]`; the three products `out * local` are stored at
`[instance+0x17c]`, `+0x180` and `+0x184`, followed by the virtual call at
`[vtable+0x18]` (`0x100e43b`–`0x100e48f`).

**Clock.** `[element+0xc] += delta` is the last write per live element
(`0x100e492`–`0x100e49d`).

## What remains unknown

- The three output floats at `+0x17c..+0x184` are written but not named; their
  consumer is outside the batch.
- `FUN_0100c4aa` and `FUN_010ac180` are unnamed; only their argument shapes are
  measured.
- The meaning of the scale formula and of the constants at `0x11fd060` is not
  established.
- Dead-instance destruction is inferred from the virtual slot 0 call, not from a
  readable name.
