# DLMALLOC chunk walker: bin unlink, size-class split and heap growth through VirtualQuery

`FUN_01111181`, RVA `0x331181`, VA `0x1111181`: 845 bytes, 299 instructions, all 845 bytes decoded. ECX supplies `this` where the body reads it.

Binary: `public-2.0.185-live.exe`, capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`. Body SHA-256 `833f0f1952b166cf74a42d823f8d48f97fc86c1601d2a4bf8c327089c4168894`.

Evidence: [retained disassembly](../../../../_BZ_REA/evidence/deep/coverage/capture-disassembly-0x331181.txt), [census and callers](../../../../_BZ_REA/evidence/deep/coverage/scout-t126-0x331181.json), [T-126 support record](../../../../_BZ_REA/evidence/deep/coverage/t126-support-readings.json), [PE import and string readings](../../../../_BZ_REA/evidence/deep/coverage/t126-import-strings.txt).

<!-- procedure-contracts: 0x331181 -->

## Observed contract

The `dlmalloc.cpp` literal only, the five `0x110d53a` reports at tags `0x10b0`/`0x10ba` and the `VirtualQuery`/`VirtualFree` walk identify this body as the allocator's chunk walking and heap-growth routine, which the aggregate `CORE-DLMALLOC.md` document describes as `continue_into_0x331411`.

This page's verified surface is the bin unlink, size-class split and heap growth behaviour measured over the full body: the decoded instructions, the recorded call edges, the data references listed below and the retained census. Anything not visible in those artefacts is an unknown, not an assumption.

Outbound direct calls (6 sites):

| site | target | inventory name |
|---|---|---|
| `0x331289` | `0x32d53a` | `FUN_0110d53a` |
| `0x3312dc` | `0x32d53a` | `FUN_0110d53a` |
| `0x33130e` | `0x32d53a` | `FUN_0110d53a` |
| `0x331331` | `0x32d53a` | `FUN_0110d53a` |
| `0x33143b` | `0x72e4c` | `__security_check_cookie` |
| `0x3314bc` | `0x32d53a` | `FUN_0110d53a` |

Inbound call sites: 2.

| calling row | inventory name |
|---|---|
| `0x331153` | `FUN_0111104d` |
| `0x332c3d` | `FUN_0111250b` |

## Call evidence

| measurement | value |
|---|---|
| decoded instructions | 299 of 845 bytes |
| direct call sites | 6 |
| indirect call sites (through IAT) | 2 |
| conditional branches | 42 |
| unconditional jumps | 17 |
| returns | 1 |
| inbound call sites | 2 |

Data references into `.rdata` and `.data`:

- `0x123c034` (.data)
- `0x11fc334` (.rdata)
- `0x11331c0` (.rdata)
- `0x113308c` (.rdata)

## Acceptance

The per-RVA result in [T-126 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t126.json) binds this page, the capture, the exact body and an independent instruction-level review. `python tools/check_t126.py` reproduces the byte, decode and call checks; a structural PASS is not a semantic acceptance. All twelve pages share one boundary gate run at the batch boundary.

## Limits and unknowns

The exact bin indices, the meaning of the tag constants `0x10b0`/`0x10ba` and the interaction with the other nine `dlmalloc.cpp` bodies are out of scope for this page; `CORE-DLMALLOC.md` holds the module's aggregate contract.

No page in this family counts a GPU candidate as accepted semantics; every claim above is static instruction-level evidence, and no runtime observation supports any statement here.
