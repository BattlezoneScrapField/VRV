> Additive structural revision of a historically pinned page (unchanged). No behavioral claim is changed or added; only the exact body digest from the pinned capture is added.
> RVA: `0x1276c`
> Historical page: `BOX-PAIR-SUBMIT-0x1276c.md`
> Historical page SHA-256: `a4bb3bfc56e67f994f75cb15d98283d57c35f16902ed7ddbdb0e30cb277fdc82`
> Revision ticket: T-610

# Paired vector submission with clamped angles at `0x1276c`

80 instructions in a 313-byte body (`FUN_00df276c`, VA `0x00df276c`). The body turns
one argument record into two calls of the same vtable slot, and the second call
differs from the first only in the sign of the vector it passes: the pair is the
value and its absolute value. Every float it passes is either loaded from the
argument or one of five inline constants, so the whole contract is arithmetic on
the caller's data.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`.
Body SHA-256: `0991dad2bbabc561ff3dde5457f7385192e7c7e88a6a25bbcbe1880447646365`.
Disassembly is retained at `evidence/deep/coverage/capture-disassembly-0x1276c.txt`
(80 lines), census at `evidence/deep/coverage/scout-t107-0x1276c.json`.

<!-- procedure-contracts: 0x1276c -->

## Contract

**Inputs.** `ecx` is the receiver and its vtable is `[edi]`; `[ebp+8]` is a float
argument; `[ebp+0xc]` is a record, and `[ebp+0x10]` a second pointer passed straight
through. The record is read at `+0x0`, `+0x4`, `+0x10`, `+0x14`, `+0x20`, `+0x24`
and as a 16-byte `movups` from `+0x30` (`0xdf2788`): seven scalars and one
four-float block.

**Constants.** Five immediates are stored before each call: `0x41f00000` (30.0),
and `0xbfc90fdb` / `0x3fc90fdb` (−π/2 and +π/2) twice each (`0xdf27b0`,
`0xdf27ec`–`0xdf2804`). They are the parameter block's flattening angles and
extent, not values derived from the record.

**First call.** `call dword ptr [eax+0x3c]` at `0xdf2829`, with `ecx = edi` and
three pushed pointers: the block built from the record's scalars, a stack
destination, and the block built from the `+0x30` four-float copy.

**Second call.** The 16-byte block is transformed before reuse: `xorps` with the
constant at `0x11ff180` (`00000080` four times — a sign-bit mask) followed by
`andps` with `0x11fdc60` (`ffffffff` three times, then `00000000` — a magnitude
mask) at `0xdf282c`–`0xdf283f`. The pair of operations clears the sign of the four
floats, and the result is passed to the same slot `+0x3c` with the same scalar
block and the same two pointers (`0xdf288f`).

**Exit.** `ret 0xc`, cookie check through RVA `0x72e4c`. No global is written and
the body allocates nothing.

## What remains unknown

- What slot `+0x3c` of the receiver's vtable does — emit geometry, queue a
  draw, or submit a bound — is outside this body; only the argument shape is
  measured.
- The meaning of the seven record scalars is not recoverable: the body copies them
  into a stack block without interpreting any of them.
- Whether the 30.0 and ±π/2 constants are a clamp, a default extent or a texture
  coordinate range is not decided by these bytes; they are passed, never compared.
- The third pointer (`[ebp+0x10]`) is forwarded unchanged, so this body proves
  nothing about the object behind it.
