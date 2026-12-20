> Additive structural revision of a historically pinned page (unchanged). No behavioral claim is changed or added; only the exact body digest from the pinned capture is added.
> RVA: `0x12f36`
> Historical page: `ANGLE-BAND-GRID-0x12f36.md`
> Historical page SHA-256: `9feddf0fbea377906e5c4d1e405399c393b00a4edb4bb323db055ed3739fb0bf`
> Revision ticket: T-610

# Two-axis angle band grid at `0x12f36`

264 instructions in a 945-byte body (`FUN_00df2f36`, VA `0x00df2f36`), `ret 0x2c`:
eleven dword arguments and a 2,520-byte frame. The body converts an angular span
given in degrees into a segment count, then fills a grid of sixteen-byte points in
two nested loops, evaluating a sine and a cosine per grid node and submitting each
stored edge through one vtable slot.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`.
Body SHA-256: `936502011e620175c0a57e93af7edd2aad94a59f1b660be2bb757c0f49717785`.
Disassembly is retained at `evidence/deep/coverage/capture-disassembly-0x12f36.txt`
(264 lines), census at `evidence/deep/coverage/scout-t107-0x12f36.json`.

<!-- procedure-contracts: 0x12f36 -->

## Contract

**Frame.** `sub esp, 0x9d8` (`0xdf2f3c`) and two scratch regions are addressed at
`esp+0x88` and `esp+0x528` (`0xdf2f5f`, `0xdf2f6a`), each 0x4a0 bytes apart — a
sixteen-byte point array of 74 elements, or two arrays of 37. Points are stored with
`movups [ecx], xmm1` at `0xdf31ca` and indexed by `shl eax, 4` (`0xdf31a9`).

**Angular inputs.** `movss xmm2, [ebp+0x2c]` is multiplied by `0.017453`
(`0x11fd100`, π/180) at `0xdf2fb2`–`0xdf2fb7`: the step argument arrives in degrees
and is converted to radians. The clamps that follow are `1.570796` (π/2, `0x11fd344`
at `0xdf2fe7`), `−1.570796` (`0x11fd834` at `0xdf2ffc`), `3.141593` (π, `0x11fd47c` at
`0xdf3092`) and `6.283185` (2π, `0x11fd554` at `0xdf30af`). `comiss` against those
constants decides whether the span is wrapped, and `mov byte ptr [esp+0x16]` /
`[esp+0x17]` record the decisions (`0xdf2fa3`, `0xdf3027`).

**Basis.** `[ebp+0xc]`, `[ebp+0x10]` and `[ebp+8]` supply the three sixteen-byte
inputs; the body forms `sum` and `|difference|` at `0xdf2fa8` and `0xdf2fcb` (the
latter through the magnitude mask at `0x11fdc60`), and a cross-product-shaped
`shufps 0xc9` pair at `0xdf2fc7`–`0xdf2ff7`.

**Segment counts.** Both axis counts come from the same shape:
`trunc((span_in_radians) / step * 1.0) + 1`, clamped to a minimum of 2
(`cvttss2si` at `0xdf3068` and `0xdf30c8`, `inc`, `cmp … cmovl` against `2` at
`0xdf306d`–`0xdf306f` and `0xdf30cd`–`0xdf30cf`), then the span is divided by
`count − 1` (`divss xmm4, xmm0` at `0xdf3087`, `divss xmm1, xmm0` at `0xdf30e8`).

**Grid fill and submission.** The outer loop is `cmp eax, [esp+0x4c] / jl 0xdf30f9`
(`0xdf32c7`) and the inner one `cmp edi, [esp+0x40] / jl 0xdf3140` (`0xdf329a`).
Each node evaluates `0x111727f` and `0x11172a0` (the same even/odd pair as
`0x12d3c`) on its two angles and sums three scaled blocks into the point at
`0xdf31ca`. `call dword ptr [edx+8]` at `0xdf31dd` submits a point, `0xdf31f7` the
row start, `0xdf320f` the previous point and `0xdf3244`/`0xdf3296` the closing edges
that the flags at `[esp+0x16]`, `[esp+0x17]` and `[ebp+0x30]` select.

**Exit.** Cookie check through RVA `0x72e4c`, `ret 0x2c`.

## What remains unknown

- What vtable slot `+8` does with each point is outside this body.
- The trigonometric callees are identified by pattern (one even, one odd function of
  the same angle) and by the degree/radian constants, not by name.
- The exact edge set the four closing flags emit depends on branch order between
  `0xdf31cd` and `0xdf3296`; the body proves which flags gate which submissions, not
  a named geometric primitive.
- The two scratch arrays are measured by offset and stride; their roles (row cache
  versus previous row) are not distinguished by the store sites alone.
