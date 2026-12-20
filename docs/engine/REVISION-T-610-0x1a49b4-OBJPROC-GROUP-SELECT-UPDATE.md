> Additive structural revision of a historically pinned page (unchanged). No behavioral claim is changed or added; only the exact body digest from the pinned capture is added.
> RVA: `0x1a49b4`
> Historical page: `OBJPROC-GROUP-SELECT-UPDATE-0x1a49b4.md`
> Historical page SHA-256: `4b00184881722cfb1caee04870a3d2113476dc64b0aa97b846361adeda59f51a`
> Revision ticket: T-610

# Group selection update at `0x1a49b4`

A 561-byte UI update body (138 instructions, eleven conditional jumps) called
from `0xf7bd7e`. It resolves the selected group object, either updates the
shared record at `0x1607da0` or asks the object to fill it, and then walks every
other group to publish the current selection index.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`.
Body SHA-256: `1d9d1affb52e2374f2b78eb8aa92f12a0aeafbaa586d0e69690bb73316385d1b`.
Disassembly is retained at
`evidence/deep/coverage/capture-disassembly-0x1a49b4.txt` (138 lines), census at
`evidence/deep/coverage/scout-t100-0x1a49b4.json`.

<!-- procedure-contracts: 0x1a49b4 -->

## Contract

#### RVA `0x1a49b4` (VA `0xf849b4`) — update the selected group and its peers

**Empty state.** When `[0x128773c]` is zero, the body initialises the record at
`0x1607da0` through `0xf8ac05` and clears `0x126ed70`, then returns
(`0xf849c4`–`0xf849e1`).

**Selected object.** Otherwise `[0x1285860]` is resolved through `f36c88`. A
null result skips to the peer sweep. For a non-null object:

- When byte `[object+0x2e8] & 0x80` is set, the body writes the record itself.
  `0x1607da0 = 0x1b`, `+4 = 0x21`, `+8 = 9`, `+0x30 = 2`, `+0x10 = 0x24`,
  `+0x3c/0x40/0x44/0x48 = 0x29..0x2c`, and the fields at `+0x2c`, `+0x34`,
  `+0x38` receive a flag plus one. The flag at `+0xc` is `0x23` when
  `0xdeca48(peer, object)` is true and `0x22` otherwise (`0xf84a2f`–`0xf84a41`).
  Mode bytes `0x129aa2a` and `0x129aa1f` choose `0x25/0x26` or `0x27/0x28`;
  when neither is set those two fields are zero.
- Otherwise the object's virtual slot `[vtable+0x1bc]` is called with
  `&0x1607da0`, so the object fills the same record (`0xf84b63`–`0xf84b6c`).

Either path stores `[object+0x528]` into `0x126ed70`.

**Peer sweep.** For `index = 1..[0x128773c]-1`, `[0x1285860+index*4]` is
resolved the same way; each non-null object gets a local descriptor from
`0xf8ac05`, its own `[vtable+0x1bc]` call, and a `0xf8ac1c` release. Its
`[+0x528]` value is kept in `0x126ed70` only while it equals the selected
object's value, otherwise the global is zeroed (`0xf84bbf`–`0xf84bc8`).

## What remains unknown

- The record layout at `0x1607da0` is a sequence of small enum-like values; the
  UI meaning of each slot is not named here.
- `0xdeca48`, `0xf8ac05` and `0xf8ac1c` are outside the batch.
- The bit `0x80` at `[object+0x2e8]` and the meaning of `[object+0x528]` are not
  established.
- The caller `0xf7bd7e` does not name the panel.
