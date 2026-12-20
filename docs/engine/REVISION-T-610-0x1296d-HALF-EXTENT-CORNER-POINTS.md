> Additive structural revision of a historically pinned page (unchanged). No behavioral claim is changed or added; only the exact body digest from the pinned capture is added.
> RVA: `0x1296d`
> Historical page: `HALF-EXTENT-CORNER-POINTS-0x1296d.md`
> Historical page SHA-256: `6a24f01db73eef0426bd0338044d1cfa0300107966447887a7984e8cc7ef4f2d`
> Revision ticket: T-610

# Half-extent point emitter with corner sign flips at `0x1296d`

122 instructions in a 493-byte body (`FUN_00df296d`, VA `0x00df296d`). Three
arguments: two pointers to sixteen-byte vectors and an integer. The body derives a
half-extent vector and a centre from those two vectors, then emits a fixed number of
points through one vtable slot, flipping the sign of one corner component per inner
pass. It writes no global and allocates nothing.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`.
Body SHA-256: `71694d6f650954d8b06c3b0f22a4a623b62f309c9c32194316c67fa4b609c7e6`.
Disassembly is retained at `evidence/deep/coverage/capture-disassembly-0x1296d.txt`
(122 lines), census at `evidence/deep/coverage/scout-t107-0x1296d.json`.

<!-- procedure-contracts: 0x1296d -->

## Contract

**Extremes.** `xmm1 = *b` (`0xdf29a7`) is copied, subtracted by `*a` at `0xdf29b3`
and added to `*a` at `0xdf29b6`, giving the difference and the sum of the two input
vectors. `andps` with the all-ones magnitude mask at `0x11fdc60` (`0xdf29c5`) takes
the absolute value of the difference, and the constant at `0x11fd1d4`
(`{0.5, 0.0, 0.5, 0.0}`) is broadcast twice (`0xdf298a`–`0xdf29c1`, `shufps 0x80`):
the difference is halved (a half-extent) and the sum is scaled by the same constant.

**Corner base.** `xmm1 = [0x11fdbd0]` = `(1.0, 1.0, 1.0, 0.0)` at `0xdf29d5`, and
`0x11fdc50` = `(−1.0, −1.0, −1.0, 0.0)` at `0xdf2b00` seeds the sign pass.

**Inner pass (3 iterations).** `push 3 / pop ecx / cmp edi, ecx / jl` at
`0xdf2af5` bounds `edi` to `0, 1, 2`. Each pass selects component `edi` of the
corner vector (`cdq`, `idiv ecx`, `lea eax, [eax + edx*4]`, `0xdf2a29`–`0xdf2a55`),
flips its sign with `xorps` against the mask at `0x11ff180` (`0xdf2a6c`, stored back
at `0xdf2a73`), scales the extent per axis with `shufps 0x55` and `shufps 0xaa`, adds
the centre vector and stores a sixteen-byte result (`0xdf2ac5`–`0xdf2acd`).

**Submission.** `call dword ptr [eax+8]` at `0xdf2ad5`, with `ecx = this` and the
point and result buffers pushed as pointers. The call is inside the inner loop, so
the body performs three submissions per outer pass.

**Outer pass (4 iterations).** `cmp esi, 4 / jl 0xdf29f5` at `0xdf2b3b`, and after
each pass the sign of component `esi` of the corner vector is flipped
(`0xdf2b14`–`0xdf2b21`). With three inner passes this is twelve submissions in all,
each a different sign combination of the corner vector around the same centre.

**Exit.** Cookie check through RVA `0x72e4c`, `ret 0xc`.

## What remains unknown

- What vtable slot `+8` does with each point — queue a draw, extend a bound, or
  append to a vertex list — is outside this body.
- The integer argument at `[ebp+0x10]` is stored (`0xdf299f`) and later read back
  into `esi` (`0xdf2a77` region); whether it selects the starting sign index or a
  caller id is not decided by these bytes.
- The exact point set the twelve submissions describe depends on the shuffle
  order inside `0xdf2a49`–`0xdf2acd`; the body proves the half-extent/centre
  arithmetic and the sign flips, not a named geometric primitive.
- The fourth float of the centre block is carried through untouched and is never
  compared.
