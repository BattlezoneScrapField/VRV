> Additive structural revision of a historically pinned page (unchanged). No behavioral claim is changed or added; only the exact body digest from the pinned capture is added.
> RVA: `0x173c7`
> Historical page: `HASH-BUCKET-REMOVE-0x173c7.md`
> Historical page SHA-256: `e57614d0e42cbe637a6a44b60b12826097b5c2468b450e3109dd4b87bee2fc27`
> Revision ticket: T-610

# Hash-bucket removal and node release at `0x173c7`

62 instructions in a 153-byte body (`FUN_00df73c7`, VA `0x00df73c7`). `ecx` is the
table, `[ebp+8]` an out-pointer, `[ebp+0xc]` the node. The body hashes four bytes of
the node, masks the hash with the table's own mask, unlinks the node from one of two
bucket links, decrements the table's element count, frees the node and returns its
successor.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`.
Body SHA-256: `08959652173fda340d6f839375e5397747f504fd99699def80ac0250c888e9ff`.
Disassembly is retained at `evidence/deep/coverage/capture-disassembly-0x173c7.txt`
(62 lines), census at `evidence/deep/coverage/scout-t107-0x173c7.json`.

<!-- procedure-contracts: 0x173c7 -->

## Contract

**Hash.** `push 4`, `lea eax, [edi + 8]`, `push eax`, `push 0x811c9dc5`,
`call 0xdeb9f9` at `0xdf73e4`–`0xdf73ef`: four bytes at `node+8` are hashed from the
`0x811c9dc5` seed, the basis of the FNV-1a hash. `and edx, dword ptr [ebx+0x18]` at
`0xdf73f9` reduces the hash with the table's mask, and the bucket entry is eight
bytes: `[ecx + edx*8]` and `[ecx + edx*8 + 4]`.

**Two link shapes.** `cmp [ecx + edx*8 + 4], edi` / `jne` at `0xdf73ff` and
`cmp [ecx + edx*8], edi` / `jne` at `0xdf7405` distinguish a node that is the
bucket's second link from one that is its first. In each case the surviving link is
replaced: by `[ebx+4]` (`0xdf740a`–`0xdf7416`, a table-level sentinel) or by the
node's own `[edi+4]` (`0xdf741c`). A node that matches neither is not unlinked from
the bucket index at all (`0xdf7421`–`0xdf7428` handles the head case separately).

**Intrusive list unlink.** `0xdf742e`–`0xdf743d` splices the node out of the
doubly linked list: `node->prev->next = node->next` and
`node->next->prev = node->prev`, using `[edi]` as next and `[edi+4]` as previous.

**Count and release.** `dec dword ptr [ebx+8]` at `0xdf7440` decrements the table's
element count, then `push 0xc` / `push edi` / `call 0xdeb26e` (`0xdf7433`–`0xdf7443`)
frees a twelve-byte node.

**Result.** The saved next pointer is written through the out-pointer
(`mov [eax], esi`, `0xdf7451`) and `ret 8` returns. Cookie check through
`0xe52e4c`.

## What remains unknown

- The hash callee at RVA `0xb9f9` is identified by its seed and byte count, not by
  name; whether it is exactly FNV-1a or a truncated variant is not decided here.
- The table header layout is measured only at `+0x4` (a sentinel), `+0x8` (count),
  `+0xc` (bucket array) and `+0x18` (mask); the remaining fields are not read.
- `[ebx+0x18]` is used as a mask, so the bucket count is established as a power of
  two only if that field is; this body does not check it.
- Whether the third dword of the node is an owning pointer is not decided here: the
  release path passes only the size.
