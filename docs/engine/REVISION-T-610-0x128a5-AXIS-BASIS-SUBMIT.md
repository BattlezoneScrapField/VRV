> Additive structural revision of a historically pinned page (unchanged). No behavioral claim is changed or added; only the exact body digest from the pinned capture is added.
> RVA: `0x128a5`
> Historical page: `AXIS-BASIS-SUBMIT-0x128a5.md`
> Historical page SHA-256: `436b1a0a9672af105f3f91096fcda3809b3f3c59bf802512468a3cfb48f084c3`
> Revision ticket: T-610

# Axis-basis submission at `0x128a5`

31 instructions in a 108-byte body (`FUN_00df28a5`, VA `0x00df28a5`). The body
builds a twelve-float block on the stack — three unit axes plus the caller's
sixteen-byte block — and passes it, with a float argument and a caller pointer, to
one vtable slot. It reads no global, writes no global and contains no branch.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`.
Body SHA-256: `eead2af8c6b61affc2a07f1be09dd447bbf655ec5bd493dfedbb8b292657714c`.
Disassembly is retained at `evidence/deep/coverage/capture-disassembly-0x128a5.txt`
(31 lines), census at `evidence/deep/coverage/scout-t107-0x128a5.json`.

<!-- procedure-contracts: 0x128a5 -->

## Contract

**The three constants.** `movaps` loads at `0xdf28b9`, `0xdf28ca` and `0xdf28d6`
from RVA `0x41dad0`, `0x41db10` and `0x41dbb0`; their bytes are
`0000803f 00000000 …`, `00000000 0000803f …` and `00000000 00000000 0000803f …` —
that is `(1,0,0,0)`, `(0,1,0,0)` and `(0,0,1,0)`. The block is therefore the
identity basis, not caller data.

**The caller's block.** `movups xmm0, xmmword ptr [eax]` at `0xdf28e7` copies
sixteen bytes from the pointer in `[ebp+8]`, and `movaps [esp+0x38], xmm0` stores
it after the three axes (`0xdf28ed`), so the callee receives a `4×4` layout whose
first three rows are the unit axes and whose fourth is the caller's block.

**The call.** `call dword ptr [eax+0x10]` at `0xdf28fd`, with `ecx` (the receiver),
a pointer to the twelve-float block, the float from `[ebp+0xc]` (`0xdf28f2`) and
the pointer from `[ebp+0x10]` (`0xdf28de`). The receiver's vtable is read through
`[ecx]` at `0xdf28ea`, so the slot is resolved per call and never cached.

**Exit.** Cookie check through RVA `0x72e4c` (`0xdf2906`), `ret 0xc`. No stack
object survives the body.

## What remains unknown

- What vtable slot `+0x10` does with the basis and the float is outside this
  body; the body proves the argument shape and the identity axes, no more.
- The identity basis is passed literally, so this body neither derives nor
  preserves an orientation: whether a caller-supplied orientation exists at all is
  not shown here.
- The float at `[ebp+0xc]` and the pointer at `[ebp+0x10]` are forwarded without
  being examined.
- The sixteen-byte block at `[ebp+8]` is copied but never interpreted, so its
  four fields are not named by these bytes.
