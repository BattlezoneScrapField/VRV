> Additive structural revision of a historically pinned page (unchanged). No behavioral claim is changed or added; only the exact body digest from the pinned capture is added.
> RVA: `0x232755`
> Historical page: `OBJPROC-QUAD-STRIP-WRITE-0x232755.md`
> Historical page SHA-256: `fe006be5f0dd1e085804a8917349fb15990c244fa9c92249fd650e886e031434`
> Revision ticket: T-610

# Quad strip writer at `0x232755`

A 463-byte, 124-instruction helper. It expands one segment descriptor into four
0x24-byte vertices, each emitted through `FUN_00df5687`, and returns the address
of the last written vertex.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`.
Body SHA-256: `2c80474925ac648489707e3bdbc03fe21c2a5b0344ab90a4613a3363517dfac6`.
Disassembly retained at `evidence/deep/coverage/capture-disassembly-0x232755.txt`
(124 lines), census at `evidence/deep/coverage/scout-t101-0x232755.json`.

<!-- procedure-contracts: 0x232755 -->

## Contract

#### RVA `0x232755` (VA `0x1012755`) — four vertices, alternating w

**Calling convention.** Custom: `ecx` is the destination base, `edx` the context,
and three stack arguments at `[ebp+8]`, `[ebp+0xc]`, `[ebp+0x10]`; the body is a
plain `ret` (`0x1012923`), so the caller cleans the stack.

**Interpolation.** The context interval `[edx+0x594]`, `[edx+0x598]` is
interpolated by `[ebp+0xc]`; the result feeds `FUN_0100c8e9(edx, &local, ...)`
(`0x1012765`–`0x1012795`).

**Segment.** `[ebp+8]` is the descriptor; its vector at `+0x10..+0x18` and scalar
at `+0` are scaled by the interpolated factor and added to `+0x30..+0x38` to
form the first vertex. Four addresses are written: `ecx+0x24`, `ecx+0x48`,
`ecx+0x6c` and `ecx+0x90` (`0x101279a`–`0x101291d`).

**W values.** The first pair carries `w = 0` at vertex offset `+0x1c`
(`and dword ptr [ebp-0x1c], 0`), the second pair carries `w = 1.0f`
(`0x3f800000`) (`0x10127a0`, `0x1012814`).

**Emission.** Each vertex is passed to `FUN_00df5687` with the local matrix
pointer; the helper returns `ecx+0x90` in `eax` (`0x1012910`–`0x1012923`).

## What remains unknown

- The exact meaning of `[descriptor+0x10]`, `[+0x14]`, `[+0x18]` and `[+0]` is
  only measured as a direction and a scalar.
- `FUN_0100c8e9` supplies the local block but its layout is outside the batch.
- `FUN_00df5687` is unnamed; vertex emission is inferred from the 0x24 stride and
  four consecutive calls.
- The purpose of alternating `w` is not established; it is consistent with a
  quad strip.
