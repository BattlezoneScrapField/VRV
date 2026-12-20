> Additive structural revision of a historically pinned page (unchanged). No behavioral claim is changed or added; only the exact body digest from the pinned capture is added.
> RVA: `0x1194d`
> Historical page: `STREAM-VERSION-GATED-FIELDS-0x1194d.md`
> Historical page SHA-256: `00fc4c7b02f2e9446bd703cd3ef346ced9527ef3cee13d857c2136c10ecc041a`
> Revision ticket: T-610

# Version-gated field I/O for a three-int record at `0x1194d`

67 instructions in a 208-byte body (`FUN_00df194d`, VA `0x00df194d`). The body is
one `__thiscall` method (`ecx` = the record) whose single argument is a stream
object, and it reads three fields of the record through that stream's vtable. Its
own decision is a version gate at `0xdf197e`: the stream's second dword is
compared with `0x489`, and the two integer fields are read two different ways
depending on which side of that boundary the stream sits on.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`.
Body SHA-256: `5b8a0b8626520fa1d7b7d464cce759677838db9e5fc15c24c51fcff618e3e78c`.
Disassembly is retained at `evidence/deep/coverage/capture-disassembly-0x1194d.txt`
(67 lines), census at `evidence/deep/coverage/scout-t107-0x1194d.json`.

<!-- procedure-contracts: 0x1194d -->

## Contract

**Stream and descriptor.** `esi` is the argument (`[ebp+8]`), `[esi]` is its vtable
and `[esi+4]` the version word. `ebx` holds the immediate `0x1185e00` throughout
(`0xdf1962`), a four-dword `.rdata` descriptor at RVA `0x3a5e00`
(`00000000 011ffbe8 00deb3d5 00e80f12`) that every field call is tagged with.

**First field (`this+0x158`, one element).** `0xdf196d`–`0xdf1978` performs
`vtable[0xa4](stream, &record->field_158, 1, 0x1185e00)` — element count `1` is
pushed directly, so the field is a single 4-byte element, not an array.

**Version gate.** `cmp dword ptr [esi+4], 0x489` at `0xdf197e`; the jump at
`0xdf198c` sends streams at or above `0x489` to `0xdf19e3`.

**Modern path (`version >= 0x489`).** `vtable[0x90](stream, &record->field_15c, 4,
0x1185e00)` then the same call for `this+0x160` (`0xdf19e3`–`0xdf19fe`): the byte
count `4` is the pushed argument, so each field is read at its own width.

**Legacy path (`version < 0x489`).** Two stack temporaries are read through
`vtable[0x88(stream, &temp, 4, 0x1185e00)]`; neither is used directly. Each is
multiplied by the float at `[0x12a8e18]+0xc8` (`0xdf19a9`–`0xdf19d7`) and
truncated by `cvttss2si`, and the integer results are stored to `this+0x15c` and
`this+0x160`. The same two fields are therefore floats in old streams and ints in
new ones, with one scale factor (offset `0xc8` of the object at `0x12a8e18`)
between the two representations.

**Tail.** `call 0xec72a7` at `0xdf1a07` receives the stream object (`push esi`,
`ecx = this`); the body then returns the cookie (`0xe52e4c`) and `ret 4`.

## What remains unknown

- What `0xec72a7` (RVA `0xe72a7`) does is outside this body; it is called by
  address with the stream and the record only.
- Which slot the descriptor `0x1185e00` selects inside the stream remains
  unestablished: the body proves the descriptor is passed to every field call, not
  what the callee does with it.
- The record's field names are not recoverable here; `+0x15c` and `+0x160` are
  read and written by this body alone, so only their width and representation are
  measured.
- The object at `0x12a8e18` and the meaning of its `+0xc8` scale are not
  established beyond the multiply at `0xdf19b6` and `0xdf19d2`.
