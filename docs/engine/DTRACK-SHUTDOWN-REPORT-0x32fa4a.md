# DTrack shutdown report: walks the registered list, counts live ids and dumps the state

`FUN_0110fa4a`, RVA `0x32fa4a`, VA `0x110fa4a`: 290 bytes, 92 instructions, all 290 bytes decoded. ECX supplies `this` where the body reads it.

Binary: `public-2.0.185-live.exe`, capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`. Body SHA-256 `e7fa23c214a89eb784fbb0c16ee04cabcb2c647470673b70a3e3b30013ef1087`.

Evidence: [retained disassembly](../../../../_BZ_REA/evidence/deep/coverage/capture-disassembly-0x32fa4a.txt), [census and callers](../../../../_BZ_REA/evidence/deep/coverage/scout-t126-0x32fa4a.json), [T-126 support record](../../../../_BZ_REA/evidence/deep/coverage/t126-support-readings.json), [PE import and string readings](../../../../_BZ_REA/evidence/deep/coverage/t126-import-strings.txt).

<!-- procedure-contracts: 0x32fa4a -->

## Observed contract

The `dtrack.cpp` literal, the `DTrack '%s' still had %d/%d registered items at shutdown` and `DTrack %s c%d/%d b%d max%d i%d mem%d` formats and the single recorded caller fix this body as the tracker's shutdown report.

This page's verified surface is the tracker shutdown report behaviour measured over the full body: the decoded instructions, the recorded call edges, the data references listed below and the retained census. Anything not visible in those artefacts is an unknown, not an assumption.

Outbound direct calls (2 sites):

| site | target | inventory name |
|---|---|---|
| `0x32faee` | `0x32d6a8` | `FUN_0110d6a8` |
| `0x32fb5f` | `0x32d6a8` | `FUN_0110d6a8` |

Inbound call sites: 1.

| calling row | inventory name |
|---|---|
| `0x32f973` | `FUN_0110f94e` |

## Call evidence

| measurement | value |
|---|---|
| decoded instructions | 92 of 290 bytes |
| direct call sites | 2 |
| indirect call sites (through IAT) | 0 |
| conditional branches | 9 |
| unconditional jumps | 4 |
| returns | 1 |
| inbound call sites | 1 |

Data references into `.rdata` and `.data`:

- `0x1191c2c` (.rdata)
- `0x11fc1f4` (.rdata)
- `0x11fc2b0` (.rdata)
- `0x11fc224` (.rdata)

## Acceptance

The per-RVA result in [T-126 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t126.json) binds this page, the capture, the exact body and an independent instruction-level review. `python tools/check_t126.py` reproduces the byte, decode and call checks; a structural PASS is not a semantic acceptance. All twelve pages share one boundary gate run at the batch boundary.

## Limits and unknowns

The list layout at `+0x54`/`+0x44`, the meaning of the byte at `+0x50` and the accounting fields are not established by these bytes.

No page in this family counts a GPU candidate as accepted semantics; every claim above is static instruction-level evidence, and no runtime observation supports any statement here.
