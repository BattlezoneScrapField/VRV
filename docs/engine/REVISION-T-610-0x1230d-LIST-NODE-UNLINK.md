> Additive structural revision of a historically pinned page (unchanged). No behavioral claim is changed or added; only the exact body digest from the pinned capture is added.
> RVA: `0x1230d`
> Historical page: `LIST-NODE-UNLINK-0x1230d.md`
> Historical page SHA-256: `934be873807a2fa0ee181ff97c108e1192be55dd83f0443e27eb4151b16a43e7`
> Revision ticket: T-610

# Intrusive-list node unlink and destroy at `0x1230d`

34 instructions in an 81-byte body (`FUN_00df230d`, VA `0x00df230d`). Two
arguments: `[ebp+8]` is an out-pointer, `[ebp+0xc]` is the node to remove. The body
splices the node out of a doubly linked list, decrements the list's element counter,
frees the node with the size it was allocated at, and hands the caller the successor.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`.
Body SHA-256: `47cbb4448c4daaeb3279f6140baabe175ca3b056d1daa549c02a79e8e81698c0`.
Disassembly is retained at `evidence/deep/coverage/capture-disassembly-0x1230d.txt`
(34 lines), census at `evidence/deep/coverage/scout-t107-0x1230d.json`.

<!-- procedure-contracts: 0x1230d -->

## Contract

**List shape.** `[node]` is the next pointer and `[node+4]` the previous pointer.
`0xdf2323`–`0xdf233a` performs the two splice stores: `node->prev->next =
node->next` (`mov edx, [ecx+4]`, `mov eax, [ecx]`, `mov [edx], eax`) and
`node->next->prev = node->prev` (`mov esi, [ecx]`, `mov edx, [ecx+4]`,
`mov [esi+4], edx`).

**Counter.** `dec dword ptr [0x14b4450]` at `0xdf233a` removes one from the global
at RVA `0x6d4450`, which the body alone establishes as the list's live element count.

**Release.** `push 0xc` / `push ecx` / `call 0xdeb26e` (`0xdf232d`–`0xdf2340`) frees
the node through RVA `0xb26e` with the constant `0xc`: the node is twelve bytes, three
dwords, and the third dword is never read here.

**Result.** The saved `next` pointer (kept on the stack at `[ebp+0xc]`, `0xdf2325`)
is written through the out-pointer (`mov [edi], ecx`, `0xdf234c`) and returned in
`eax` (`mov eax, edi`, `0xdf234a`), so the caller can continue iterating after a
removal. `ret 8` and the cookie check at `0xe52e4c` close the body.

## What remains unknown

- The allocator behind RVA `0xb26e` is called with a size only; which heap it
  belongs to is not established by this body.
- The third dword of the node is not read or cleared here, so whether it holds an
  owning pointer that this removal leaks is not decided by these bytes.
- `0x14b4450` is measured only as "decremented on unlink"; whether any other body
  increments it is outside this batch.
- The list head is not passed to this body, so the head's identity is not
  recoverable from it.
