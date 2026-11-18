# Wide file open: same flag decode over CreateFileW with a wcstombs_s fallback on error

`FUN_0110f078`, RVA `0x32f078`, VA `0x110f078`: 438 bytes, 120 instructions, all 438 bytes decoded. ECX supplies `this` where the body reads it.

Binary: `public-2.0.185-live.exe`, capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`. Body SHA-256 `8d0c7e6635b121b47741638a06d234643a370fcb0bf29dd093274b64bcd8b9e9`.

Evidence: [retained disassembly](../../../../_BZ_REA/evidence/deep/coverage/capture-disassembly-0x32f078.txt), [census and callers](../../../../_BZ_REA/evidence/deep/coverage/scout-t126-0x32f078.json), [T-126 support record](../../../../_BZ_REA/evidence/deep/coverage/t126-support-readings.json), [PE import and string readings](../../../../_BZ_REA/evidence/deep/coverage/t126-import-strings.txt).

<!-- procedure-contracts: 0x32f078 -->

## Observed contract

The `CreateFileW` and `wcstombs_s` imports alongside the same `file.cpp` and error literals as `0x32ee40` fix this body as the wide sibling of the ANSI open helper: the mode decode is the same arithmetic, the call and the error conversion are not.

This page's verified surface is the wide-character file open helper behaviour measured over the full body: the decoded instructions, the recorded call edges, the data references listed below and the retained census. Anything not visible in those artefacts is an unknown, not an assumption.

Outbound direct calls (4 sites):

| site | target | inventory name |
|---|---|---|
| `0x32f1b6` | `0x32d6a8` | `FUN_0110d6a8` |
| `0x32f1fe` | `0x32d6a8` | `FUN_0110d6a8` |
| `0x32f216` | `0x32eaf1` | `FUN_0110eaf1` |
| `0x32f225` | `0x72e4c` | `__security_check_cookie` |

Inbound call sites: 9.

| calling row | inventory name |
|---|---|
| `0x6a9b2` | `FUN_00e4a934` |
| `0x21b0d8` | `FUN_00ffb0aa` |
| `0x21c736` | `FUN_00ffc6de` |
| `0x21ceae` | `FUN_00ffcb93` |
| `0x21fce3` | `FUN_00fff8b0` |
| `0x22042c` | `FUN_010001b7` |
| `0x2c0195` | `unnamed row` |
| `0x32d0ab` | `FUN_0110cef0` |
| `0x32efbc` | `FUN_0110ef82` |

## Call evidence

| measurement | value |
|---|---|
| decoded instructions | 120 of 438 bytes |
| direct call sites | 4 |
| indirect call sites (through IAT) | 3 |
| conditional branches | 6 |
| unconditional jumps | 3 |
| returns | 1 |
| inbound call sites | 9 |

Data references into `.rdata` and `.data`:

- `0x123c034` (.data)
- `0x11330c0` (.rdata)
- `0x1133164` (.rdata)
- `0x11336f8` (.rdata)
- `0x11be4b4` (.rdata)
- `0x11fc010` (.rdata)
- `0x11fbfe4` (.rdata)
- `0x11fc074` (.rdata)

## Acceptance

The per-RVA result in [T-126 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t126.json) binds this page, the capture, the exact body and an independent instruction-level review. `python tools/check_t126.py` reproduces the byte, decode and call checks; a structural PASS is not a semantic acceptance. All twelve pages share one boundary gate run at the batch boundary.

## Limits and unknowns

The meaning of the post-open flag test at `+0xc` bit 2 and the `FUN_0110eaf1` call it guards are not established by these bytes.

No page in this family counts a GPU candidate as accepted semantics; every claim above is static instruction-level evidence, and no runtime observation supports any statement here.
