> Additive structural revision of a historically pinned page (unchanged). No behavioral claim is changed or added; only the exact body digest from the pinned capture is added.
> RVA: `0x1a4f09`
> Historical page: `OBJPROC-GROUP-SLOT-REFRESH-0x1a4f09.md`
> Historical page SHA-256: `6a9ad8ed20ab871da5116ca616ad8044d259a0ce05600ee5ad3bb5c770665039`
> Revision ticket: T-610

# Group slot refresh callback at `0x1a4f09`

The smallest documented body of the batch (82 bytes, 27 instructions). It takes
one stack argument, filters on two object types, reads a four-byte value through
a virtual call and stores it into the slot array indexed by the current player.
Its `ret 4` fixes the calling convention: one callee-popped argument.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`.
Body SHA-256: `1017f60f8c197f8d846381f21fed36b92b89dabd64329528a2131a308324f43b`.
Disassembly is retained at
`evidence/deep/coverage/capture-disassembly-0x1a4f09.txt` (27 lines), census at
`evidence/deep/coverage/scout-t100-0x1a4f09.json`.

<!-- procedure-contracts: 0x1a4f09 -->

## Contract

#### RVA `0x1a4f09` (VA `0xf84f09`) — filter, read four bytes, store by player

**Argument and type gate.** `0xf84f18` loads the stack argument into `ecx`.
`[ecx+8]` is compared with `2` and `3`; any other value skips the body and
reaches the epilogue at `0xf84f4d`. The object pointer is therefore a descriptor
whose `+8` dword is a type discriminator.

**Virtual read.** For types `2` and `3`, `eax = [ecx]` (the vtable), the local
dword at `[ebp-8]` is zeroed, and `[eax+0x94]` is called with
`(&[ebp-8], 4, 0x1185e00)`. The result is a four-byte value in the local.

**Store.** The player index is `[0x123d730]`, and the value is written to
`[0x1289da0 + index*4]` (`0xf84f3e`–`0xf84f46`).

## What remains unknown

- The virtual slot `+0x94` and the literal `0x1185e00` are unnamed; whether the
  call reads an ID, a count or a pointer-sized value is not established.
- The types `2` and `3` are bare discriminators here; no class name is attached.
- The slot array at `0x1289da0` is written but not read in this body, so its
  consumers are outside the batch.
