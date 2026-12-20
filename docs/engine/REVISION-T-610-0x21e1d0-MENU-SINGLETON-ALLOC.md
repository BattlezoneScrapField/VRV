> Additive structural revision of a historically pinned page (unchanged). No behavioral claim is changed or added; only the exact body digest from the pinned capture is added.
> RVA: `0x21e1d0`
> Historical page: `MENU-SINGLETON-ALLOC-0x21e1d0.md`
> Historical page SHA-256: `d988724039ae41e1dc5a3450e07f21dc53fc26e4fe85a955495dcb2e5285e855`
> Revision ticket: T-610

# MENU singleton allocator at `0x21e1d0`

18 instructions in a 60-byte body (`FUN_00ffe1d0`, RVA `0x21e1d0`, VA `0x00ffe1d0`). No parameters, no return value; the effect is the global pointer at `0x12a2ebc`. One inbound site: `0xfc64a` in `FUN_00edc636`. Four callee sites: the prologue `0xe539f5`, the allocator `0xe52e5d`, the object constructor `0x21df83`, and the epilogue `0xe539be`.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`.
Body SHA-256: `f6fd52479423a41ecdaa5d293cddfdbae6b48180a71b3c8bfde5ede32f008246`.
Retained disassembly `evidence/deep/coverage/capture-disassembly-0x21e1d0.txt` (18 lines); census `evidence/deep/coverage/scout-t111-0x21e1d0.json`.

<!-- procedure-contracts: 0x21e1d0 -->

## Contract

**Idempotence.** `0x21e1dc` compares the global pointer `0x12a2ebc` with zero and jumps to the epilogue at `0xffe206` when it is already set, so a second call allocates nothing.

**Allocate eight bytes.** `0x21e1e5` pushes `8` and calls `0xe52e5d`; the returned pointer is kept at `[ebp-0x10]` and the EH state slot `[ebp-4]` is cleared.

**Zero, then construct.** `0x21e1f2`–`0x21e1f7` stores zero at `[eax]` and `[eax+4]`, then `0x21e1fa`–`0x21e1fc` moves the block into `ecx` and calls `0x21df83`. That constructor zeroes both dwords again and calls an inner function that stores the result at `[esi]`; so the eight-byte object is `{value, 0}` and the inner zeroing at the call site is redundant with the constructor's.

**Publish.** `0x21e201` stores the constructor's return (`eax`, the same block) into `0x12a2ebc`. The pointer is published only after construction, so a partially built object is never visible.

**Return.** The epilogue at `0xffe206` runs with no value set; callers read `0x12a2ebc` themselves.

## Acceptance

`python tools/research_batch.py --rva 0x21e1d0 --allow-described --full`: the start is an inventory procedure start, the slice re-hashes to the census `body_sha256`, it decodes to 18 instructions with 0 undecoded bytes. The inbound site `0xfc64a` is the census `callers` list and the four callee sites are the census `calls` list.

## What remains unknown

- `0x21df83` is a constructor in shape (zero, call, return `this`); whether it is a class constructor or an init helper is not proved.
- The value stored in the first dword comes from the inner call inside `0x21df83`; its body is outside this batch, so what the singleton holds is not established.
- The caller `FUN_00edc636` also allocates a different singleton (the mission/AI state); the relationship between the two singletons is not established.
- No teardown for `0x12a2ebc` is visible in this body or its callers in this batch.
- No GPU candidate contributed to any claim here.