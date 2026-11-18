# Drive-type classifier: builds a root path from a drive letter and maps GetDriveTypeA

`FUN_0110e7d7`, RVA `0x32e7d7`, VA `0x110e7d7`: 186 bytes, 60 instructions, all 186 bytes decoded. ECX supplies `this` where the body reads it.

Binary: `public-2.0.185-live.exe`, capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`. Body SHA-256 `79a03538a26b0c688566b6768da32569f9155c68f604aa7eaa0f1e40ef852a9c`.

Evidence: [retained disassembly](../../../../_BZ_REA/evidence/deep/coverage/capture-disassembly-0x32e7d7.txt), [census and callers](../../../../_BZ_REA/evidence/deep/coverage/scout-t126-0x32e7d7.json), [T-126 support record](../../../../_BZ_REA/evidence/deep/coverage/t126-support-readings.json), [PE import and string readings](../../../../_BZ_REA/evidence/deep/coverage/t126-import-strings.txt).

<!-- procedure-contracts: 0x32e7d7 -->

## Observed contract

The `file.cpp` literal, the root string built from `[ebp+8] + 0x40` followed by `:\` (`5c3a`), the `GetDriveTypeA` import and the `GetDriveType returned unknown value %d` report fix this body as a small drive-type wrapper.

This page's verified surface is the drive-type classification behaviour measured over the full body: the decoded instructions, the recorded call edges, the data references listed below and the retained census. Anything not visible in those artefacts is an unknown, not an assumption.

Outbound direct calls (2 sites):

| site | target | inventory name |
|---|---|---|
| `0x32e861` | `0x32d6a8` | `FUN_0110d6a8` |
| `0x32e870` | `0x72e4c` | `__security_check_cookie` |

Inbound call sites: 1.

| calling row | inventory name |
|---|---|
| `0x728d3` | `FUN_00e528b5` |

## Call evidence

| measurement | value |
|---|---|
| decoded instructions | 60 of 186 bytes |
| direct call sites | 2 |
| indirect call sites (through IAT) | 1 |
| conditional branches | 7 |
| unconditional jumps | 6 |
| returns | 1 |
| inbound call sites | 1 |

Data references into `.rdata` and `.data`:

- `0x123c034` (.data)
- `0x113323c` (.rdata)
- `0x11fc13c` (.rdata)
- `0x11be4b4` (.rdata)
- `0x11fbfe4` (.rdata)

## Acceptance

The per-RVA result in [T-126 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t126.json) binds this page, the capture, the exact body and an independent instruction-level review. `python tools/check_t126.py` reproduces the byte, decode and call checks; a structural PASS is not a semantic acceptance. All twelve pages share one boundary gate run at the batch boundary.

## Limits and unknowns

The purpose of the returned 1..6 codes, and which caller consumes them, are not established by these bytes.

No page in this family counts a GPU candidate as accepted semantics; every claim above is static instruction-level evidence, and no runtime observation supports any statement here.
