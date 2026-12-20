> Additive structural revision of a historically pinned page (unchanged). No behavioral claim is changed or added; only the exact body digest from the pinned capture is added.
> RVA: `0x12b5a`
> Historical page: `MATRIX-ROW-POINT-SUBMIT-0x12b5a.md`
> Historical page SHA-256: `7ee1ee7a7a25c537df9a9aaf57cf4cbd165754462df3cbce163f4c869f6e3085`
> Revision ticket: T-610

# Three-pass matrix-row point submission at `0x12b5a`

135 instructions in a 482-byte body (`FUN_00df2b5a`, VA `0x00df2b5a`). The body
reads a sixteen-float block at `[esi]` (`+0x0`, `+0x10`, `+0x20`, `+0x30`), combines
each of its four rows with an axis selector and one float argument, and submits the
resulting point through vtable slot `+8` three times — once per axis.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`.
Body SHA-256: `b0f7208b66e85375a75bcbda2dd3cccd5507811d9a1452eb051f70d596e60554`.
Disassembly is retained at `evidence/deep/coverage/capture-disassembly-0x12b5a.txt`
(135 lines), census at `evidence/deep/coverage/scout-t107-0x12b5a.json`.

<!-- procedure-contracts: 0x12b5a -->

## Contract

**Inputs.** `esi = [ebp+8]` is the sixteen-float source; `[ebp+0xc]` is a float
stored into the selector block of every pass (`0xdf2b94`, `0xdf2c38`, `0xdf2cc7`);
`ecx` is the receiver whose vtable is re-read at each call (`0xdf2bc8`,
`0xdf2c48`, `0xdf2cd7`).

**Per-axis selectors.** The three selectors are the constants at `0x11fdac0`
(`{0.7, 0, 0, 0}`), `0x11fdb00` (`{0, 0.7, 0, 0}`) and `0x11fdb90`
(`{0, 0, 0.7, 0}`) — `0xdf2b6e`, `0xdf2c0b`, `0xdf2c9a`. Each pass moves that
constant onto the stack and writes the float argument into one of its components,
so the selector supplies `0.7` on the pass's own axis and the caller's value on
another.

**Row combination.** Each pass multiplies rows `[esi]`, `[esi+0x10]` and
`[esi+0x20]` by the selector block (`mulps` at `0xdf2ba2`, `0xdf2bae`, `0xdf2bc0`
and the two repeats), packs the products with `unpcklps` / `unpckhps` / `movlhps` /
`movhlps`, sums them with three `addps` (`0xdf2bf2`–`0xdf2c00`), and folds the fourth
row in through `andps` with the magnitude mask at `0x11fdc60` (`0xdf2be2`,
`0xdf2c71`, `0xdf2d00`) and a final `movsd` (`0xdf2be8`, `0xdf2c77`, `0xdf2d06`).
The stored result is the sixteen-byte point at `[esp+0x1c]`.

**Submission.** `call dword ptr [eax+8]` at `0xdf2c08`, `0xdf2c97` and `0xdf2d26`,
each with `ecx = edi` (the receiver) and two pushed pointers: the selector block and
the computed point.

**Exit.** Cookie check through RVA `0x72e4c`, `ret 8`. No global is touched.

## What remains unknown

- What vtable slot `+8` does with the point is outside this body; the body proves
  the arithmetic shape and the number of submissions.
- The meaning of `0.7` (RVA `0x41dac0`, `0x41db00`, `0x41dbb0`) is not established:
  it is a literal scale on one axis, and nothing in this body compares it with a
  limit or derives it from the capture's data.
- Whether the sixteen-float block at `[esi]` is a transform, four vertex records or
  a transpose of either is not decided here; the body reads it as four rows of four
  and never writes it.
- Which selector component receives the float argument is fixed per pass by the
  stack offsets at `0xdf2b99`, `0xdf2c3d` and `0xdf2ccc`; the argument's own meaning
  is not recoverable from this body.
