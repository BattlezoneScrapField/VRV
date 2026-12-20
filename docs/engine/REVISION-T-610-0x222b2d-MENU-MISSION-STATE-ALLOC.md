> Additive structural revision of a historically pinned page (unchanged). No behavioral claim is changed or added; only the exact body digest from the pinned capture is added.
> RVA: `0x222b2d`
> Historical page: `MENU-MISSION-STATE-ALLOC-0x222b2d.md`
> Historical page SHA-256: `3ae37c998d4a30453d6f0ead981bdf39c43d2a077e8eeff6c3e5071a387b5133`
> Revision ticket: T-610

# MENU mission/AI state allocator at `0x222b2d`

13 instructions in a 48-byte body (`FUN_01002b2d`, RVA `0x222b2d`, VA `0x01002b2d`). No parameters; the effect is the global pointer at `0x12a8e18`. One inbound site: `0xfc640` in `FUN_00edc636`. Four callee sites: the prologue `0xe539f5`, the allocator `0xe52e5d` (size `0xd8`), the constructor `0x1002563`, and the epilogue `0xe539be`.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`.
Body SHA-256: `6043e7f77b7abd19b8e9e51d22ea5a40c4883bf803ccabcca1ce33db0f83ffe3`.
Retained disassembly `evidence/deep/coverage/capture-disassembly-0x222b2d.txt` (13 lines); census `evidence/deep/coverage/scout-t111-0x222b2d.json`.

<!-- procedure-contracts: 0x222b2d -->

## Contract

**Allocate 0xd8 bytes.** `0x222b34` pushes `0xd8` and calls `0xe52e5d`; the returned pointer is stored at `[ebp-0x10]` and the EH state slot `[ebp-4]` is cleared.

**Construct and publish.** `0x222b47` moves the block into `ecx` and calls `0x1002563`. The constructor runs with the fresh memory; its return in `eax` (the same block) is then stored at `0x222b52` into the global `0x12a8e18`.

**Return.** The epilogue runs and the body ends at `0x222b5c` with a plain `ret`; no value is returned, callers read `0x12a8e18` themselves.

## Acceptance

`python tools/research_batch.py --rva 0x222b2d --allow-described --full`: the start is an inventory procedure start, the slice re-hashes to the census `body_sha256`, it decodes to 13 instructions with 0 undecoded bytes. The inbound site `0xfc640` is the census `callers` list and the four callee sites are the census `calls` list.

## What remains unknown

- `0x1002563` is not an inventory procedure start; "constructor" is inferred from the argument and the store of its return into the global, not from its own body.
- The global `0x12a8e18` is the mission/AI state pointer; T-110 documented it as the clock base and frames-per-tick source. Whether the two singletons are related is not established by this batch.
- No teardown for `0x12a8e18` is visible in this body or its callers in this batch.
- No GPU candidate contributed to any claim here.