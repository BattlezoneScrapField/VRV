> Additive structural revision of a historically pinned page (unchanged). No behavioral claim is changed or added; only the exact body digest from the pinned capture is added.
> RVA: `0x12d3c`
> Historical page: `ARC-BAND-SEGMENTS-0x12d3c.md`
> Historical page SHA-256: `199aa83b00ec5a64f9f145a60caa236e857cef047bb9bd51d61f8083bdbff0de`
> Revision ticket: T-610

# Arc band built from trigonometric steps at `0x12d3c`

141 instructions in a 504-byte body (`FUN_00df2d3c`, VA `0x00df2d3c`), `ret 0x28`:
ten dword arguments. The body converts an angle span into a segment count, then
walks that many steps, evaluating a sine and a cosine per step and submitting a point
for each; when a "closed" flag is set it submits the closing point as well.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`.
Body SHA-256: `134943d01988448b20b0ab9dc81da71808a212bcf06a39e85f134ca6b63aa0af`.
Disassembly is retained at `evidence/deep/coverage/capture-disassembly-0x12d3c.txt`
(141 lines), census at `evidence/deep/coverage/scout-t107-0x12d3c.json`.

<!-- procedure-contracts: 0x12d3c -->

## Contract

**Basis vectors.** Two sixteen-byte blocks are read from `[ebp+0xc]` and
`[ebp+0x10]` (`0xdf2d64`, `0xdf2d6a`); each is crossed with itself through
`shufps 0xc9` (a `y,z,x,w` rotation, the pattern of a cross product) at `0xdf2d6d` and
`0xdf2d74`, the two results are subtracted at `0xdf2d82` and the surviving vector is
rotated once more (`0xdf2d92`) into a local block. The body therefore derives a
third, perpendicular vector from the two it is given.

**Segment count.** `movss xmm0, [0x11fd610]` at `0xdf2d85` loads `57.29578`
(180/π), divided by the step argument at `[ebp+0x2c]` (`0xdf2d8d`), then multiplied
by `[ebp+0x20] − [ebp+0x1c]` (the angle span, `0xdf2d9b`–`0xdf2da5`) and truncated
with `cvttss2si` at `0xdf2dae`. A zero result is replaced by one (`cmove edi, eax`
at `0xdf2db9`), so the loop always runs at least once.

**Trigonometry.** `call 0x111727f` (`0xdf2dbc`, `0xdf2e71`) and `call 0x11172a0`
(`0xdf2dcc`, `0xdf2e82`) are called once per point on the same angle: the body
evaluates both an even and an odd trigonometric function of the step angle and
broadcasts each with `shufps 0x80` (`0xdf2df6`, `0xdf2dfd`).

**Point construction.** The two broadcasts are multiplied by the argument vectors,
added to `[ecx]` (a third block) and summed at `0xdf2e14`–`0xdf2e17`, producing the
sixteen-byte point at `[esp+0x30]`. The same three-operand sum is repeated per
segment at `0xdf2ed6`–`0xdf2edb`.

**Submission.** `call dword ptr [eax+8]` at `0xdf2e2f` (the start point) and
`0xdf2ee3` (each subsequent point), with `ecx = esi` and two pushed pointers. The
segment loop is `cmp eax, edi / jle 0xdf2e56` at `0xdf2eff`, and the closing point is
submitted at `0xdf2f1e` only when the byte argument at `[ebp+0x28]` is non-zero
(`cmp byte ptr [ebp+0x28], 0` at `0xdf2dd1` and `0xdf2f07`).

**Exit.** Cookie check through RVA `0x72e4c`, `ret 0x28`.

## What remains unknown

- What vtable slot `+8` does with each point is outside this body.
- The two trigonometric callees are identified by their calling pattern (one even,
  one odd function of the same angle, both broadcast per step) and by the
  `57.29578` radian/degree factor, not by name.
- Whether the derived perpendicular vector is a binormal, a surface normal or a
  second tangent is not decided by these bytes.
- Which of the ten arguments are radius, angle bounds and flags beyond the three
  established here (`[ebp+0x1c]`, `[ebp+0x20]`, `[ebp+0x2c]`, `[ebp+0x28]`) is not
  recoverable from this body alone.
