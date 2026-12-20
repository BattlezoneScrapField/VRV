> Additive structural revision of a historically pinned page (unchanged). No behavioral claim is changed or added; only the exact body digest from the pinned capture is added.
> RVA: `0x1a574d`
> Historical page: `OBJPROC-ODF-PARAM-READ-0x1a574d.md`
> Historical page SHA-256: `9a26ac3b760431d517888715dc501114a07c99870e79de3e4131eb8706a79f6f`
> Revision ticket: T-610

# ODF parameter list read at `0x1a574d`

A 211-byte body (71 instructions, four direct and four indirect calls) called
from `0xeba176`. It type-gates a descriptor, asks its virtual interface for a
count, then reads that many fixed-size string-plus-id pairs into a local buffer
and publishes one final four-byte value into `0x1287798`.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`.
Body SHA-256: `75f7557520c2e65de831dde231f0a452ece01511a586595a54235b80fac5f130`.
Disassembly is retained at
`evidence/deep/coverage/capture-disassembly-0x1a574d.txt` (71 lines), census at
`evidence/deep/coverage/scout-t100-0x1a574d.json`.

<!-- procedure-contracts: 0x1a574d -->

## Contract

#### RVA `0x1a574d` (VA `0xf8574d`) — gate, count, read pairs, publish id

**Type gate.** `ECX` is a descriptor with `+8` as type and `+4` as a size-like
dword. Types `2` and `3` pass directly; type `1` passes only when
`[descriptor+4] >= 0x4a0`. Everything else returns at `0xf85811`
(`0xf85765`–`0xf85782`). Passing the gate first calls `0xf858cb`.

**Count.** Virtual slot `[vtable+0x94]` is called with
`(&count, 4, 0x1185e00)` (`0xf8579d`). A count of zero or less skips the loop.

**Pair loop.** For each index the body zeroes a `0x204`-byte stack buffer,
calls `[vtable+0x80](buf, 0x200, 0x1185e00)` for the string, reads a four-byte
id through `[vtable+0x90](&id, 4, 0x1185e00)`, and passes both to
`0xf858ef(buf, id, 0.0)` (`0xf857aa`–`0xf857fd`).

**Publish.** After the loop, `[vtable+0x90](&0x1287798, 4, 0x1185e00)` stores
one final four-byte value (`0xf857ff`–`0xf8580b`).

## What remains unknown

- The vtable slots `+0x80`, `+0x90` and `+0x94` are unnamed; their argument
  shapes are used, not proven.
- The literal `0x1185e00` is passed as a format/type tag to all three calls.
- `0xf858cb` and `0xf858ef` are outside the batch, so the pair's later use is
  not established.
- The descriptor type values `1`, `2`, `3` and the `0x4a0` threshold carry no
  name here.
