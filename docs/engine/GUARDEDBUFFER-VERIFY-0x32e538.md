# Guarded buffer verify: three eight-byte guard bands checked against ANSI literals

`FUN_0110e538`, RVA `0x32e538`, VA `0x110e538`: 655 bytes, 180 instructions, all 655 bytes decoded. ECX supplies `this` where the body reads it.

Binary: `public-2.0.185-live.exe`, capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`. Body SHA-256 `fe627d44f3f96d7c65fd6d7b516eda1677f71a1cd1756588fcdac620d18f6257`.

Evidence: [retained disassembly](../../../../_BZ_REA/evidence/deep/coverage/capture-disassembly-0x32e538.txt), [census and callers](../../../../_BZ_REA/evidence/deep/coverage/scout-t126-0x32e538.json), [T-126 support record](../../../../_BZ_REA/evidence/deep/coverage/t126-support-readings.json), [PE import and string readings](../../../../_BZ_REA/evidence/deep/coverage/t126-import-strings.txt).

<!-- procedure-contracts: 0x32e538 -->

## Observed contract

The `guardedbuffer.cpp` literal, the three distinct messages `Guard bytes A/B/C trashed` and the three repeated `cmp` blocks at offsets `0`, `8` and `0x10` of the same base fix this body as a guard-band checker that reports through `0x32d6a8` and then forwards to the fatal sink `0x32d53a`.

This page's verified surface is the guard-band verification for a guarded buffer behaviour measured over the full body: the decoded instructions, the recorded call edges, the data references listed below and the retained census. Anything not visible in those artefacts is an unknown, not an assumption.

Outbound direct calls (6 sites):

| site | target | inventory name |
|---|---|---|
| `0x32e60a` | `0x32d6a8` | `FUN_0110d6a8` |
| `0x32e618` | `0x32d53a` | `FUN_0110d53a` |
| `0x32e6d8` | `0x32d6a8` | `FUN_0110d6a8` |
| `0x32e6e6` | `0x32d53a` | `FUN_0110d53a` |
| `0x32e7ab` | `0x32d6a8` | `FUN_0110d6a8` |
| `0x32e7b9` | `0x32d53a` | `FUN_0110d53a` |

Inbound call sites: 44.

| calling row | inventory name |
|---|---|
| `0x11b62c` | `FUN_00efb57d` |
| `0x11b903` | `FUN_00efb57d` |
| `0x11bc86` | `FUN_00efb57d` |
| `0x180cba` | `FUN_00f60c60` |
| `0x180fd0` | `FUN_00f60c60` |
| `0x19613f` | `FUN_00f760d0` |
| `0x1963fa` | `FUN_00f763b7` |
| `0x199755` | `FUN_00f79729` |
| `0x199765` | `FUN_00f79729` |
| `0x199d75` | `FUN_00f79d44` |

…34 more inbound call sites are recorded in the census.

## Call evidence

| measurement | value |
|---|---|
| decoded instructions | 180 of 655 bytes |
| direct call sites | 6 |
| indirect call sites (through IAT) | 3 |
| conditional branches | 4 |
| unconditional jumps | 0 |
| returns | 1 |
| inbound call sites | 44 |

Data references into `.rdata` and `.data`:

- `0x1133614` (.rdata)
- `0x1258f64` (.data)
- `0x1258f6b` (.data)
- `0x1258f6a` (.data)
- `0x1258f69` (.data)
- `0x1258f68` (.data)
- `0x1258f67` (.data)
- `0x1258f66` (.data)
- `0x1258f65` (.data)
- `0x1191c2c` (.rdata)
- `0x11fbe60` (.rdata)
- `0x11fbf08` (.rdata)
- `0x11fbf78` (.rdata)
- `0x11fbe98` (.rdata)

## Acceptance

The per-RVA result in [T-126 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t126.json) binds this page, the capture, the exact body and an independent instruction-level review. `python tools/check_t126.py` reproduces the byte, decode and call checks; a structural PASS is not a semantic acceptance. All twelve pages share one boundary gate run at the batch boundary.

## Limits and unknowns

The ownership and layout of the guarded object (its `+0x10` offset is used as a deinterleaving stride), and who frees it, are not established here.

No page in this family counts a GPU candidate as accepted semantics; every claim above is static instruction-level evidence, and no runtime observation supports any statement here.
