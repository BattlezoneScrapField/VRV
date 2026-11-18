# Red memory pool allocate: inline free-list reuse, size check and guarded realloc

`FUN_0110c613`, RVA `0x32c613`, VA `0x110c613`: 283 bytes, 98 instructions, all 283 bytes decoded. ECX supplies `this` where the body reads it.

Binary: `public-2.0.185-live.exe`, capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`. Body SHA-256 `2dbf129950ad600a0ee0b09dd420cd97873519dba6facc97c50485bed8b2153a`.

Evidence: [retained disassembly](../../../../_BZ_REA/evidence/deep/coverage/capture-disassembly-0x32c613.txt), [census and callers](../../../../_BZ_REA/evidence/deep/coverage/scout-t126-0x32c613.json), [T-126 support record](../../../../_BZ_REA/evidence/deep/coverage/t126-support-readings.json), [PE import and string readings](../../../../_BZ_REA/evidence/deep/coverage/t126-import-strings.txt).

<!-- procedure-contracts: 0x32c613 -->

## Observed contract

The `redmemoryfl/redmemorypool.cpp` literal, the message `Memory pool "%s" allocation size (%d) exceeds item size (%d)` and 533 recorded inbound call sites (a direct-call lower bound) fix this body as a hot sub-allocator that reuses free blocks before calling the page-granular allocator at `0x32e3ea`.

This page's verified surface is the pool allocation with a size guard behaviour measured over the full body: the decoded instructions, the recorded call edges, the data references listed below and the retained census. Anything not visible in those artefacts is an unknown, not an assumption.

Outbound direct calls (4 sites):

| site | target | inventory name |
|---|---|---|
| `0x32c635` | `0x32c509` | `FUN_0110c509` |
| `0x32c68b` | `0x32d6a8` | `FUN_0110d6a8` |
| `0x32c69f` | `0x32e3ea` | `FUN_0110e3ea` |
| `0x32c70e` | `0x5a6cd` | `FUN_00e3a6cd` |

Inbound call sites: 533.

| calling row | inventory name |
|---|---|
| `0x215f3` | `FUN_00e015cd` |
| `0x37ad5` | `FUN_00e17a9e` |
| `0x68d4f` | `FUN_00e48ce0` |
| `0x690b5` | `FUN_00e490a1` |
| `0x695ec` | `FUN_00e495dd` |
| `0x696b4` | `unnamed row` |
| `0x69735` | `unnamed row` |
| `0x69785` | `unnamed row` |
| `0x697dd` | `unnamed row` |
| `0x6982d` | `unnamed row` |

…523 more inbound call sites are recorded in the census.

## Call evidence

| measurement | value |
|---|---|
| decoded instructions | 98 of 283 bytes |
| direct call sites | 4 |
| indirect call sites (through IAT) | 0 |
| conditional branches | 12 |
| unconditional jumps | 2 |
| returns | 1 |
| inbound call sites | 533 |

Data references into `.rdata` and `.data`:

- `0x1190d44` (.rdata)
- `0x11fbadc` (.rdata)
- `0x11fbb18` (.rdata)

## Acceptance

The per-RVA result in [T-126 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t126.json) binds this page, the capture, the exact body and an independent instruction-level review. `python tools/check_t126.py` reproduces the byte, decode and call checks; a structural PASS is not a semantic acceptance. All twelve pages share one boundary gate run at the batch boundary.

## Limits and unknowns

The exact ownership/lifetime policy of the free list, the semantics of the flag at `+0x34` and the backing allocator `FUN_0110e3ea`'s contract are not established here.

No page in this family counts a GPU candidate as accepted semantics; every claim above is static instruction-level evidence, and no runtime observation supports any statement here.
