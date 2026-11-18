# CPU identity query: one-shot HARDWARE\...CentralProcessor\0 read into process globals

`FUN_0110e217`, RVA `0x32e217`, VA `0x110e217`: 367 bytes, 92 instructions, all 367 bytes decoded. ECX supplies `this` where the body reads it.

Binary: `public-2.0.185-live.exe`, capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`. Body SHA-256 `11b4f67c77fc19fd910e3c6666ec1c3ccc1c9bb3828ab8b724927c1457424ace`.

Evidence: [retained disassembly](../../../../_BZ_REA/evidence/deep/coverage/capture-disassembly-0x32e217.txt), [census and callers](../../../../_BZ_REA/evidence/deep/coverage/scout-t126-0x32e217.json), [T-126 support record](../../../../_BZ_REA/evidence/deep/coverage/t126-support-readings.json), [PE import and string readings](../../../../_BZ_REA/evidence/deep/coverage/t126-import-strings.txt).

<!-- procedure-contracts: 0x32e217 -->

## Observed contract

The `hardware.cpp` literal, the `HARDWARE\DESCRIPTION\System\CentralProcessor\0` key, `ProcessorNameString`, `Identifier` and `~MHz` values, and the one-shot byte at `0xb6d31a2` fix this body as the CPU-identity reader that fills the process-wide buffers at `0x1246548` (`~MHz`) and `0x1246648` (identifier text).

This page's verified surface is the CPU string and speed detection behaviour measured over the full body: the decoded instructions, the recorded call edges, the data references listed below and the retained census. Anything not visible in those artefacts is an unknown, not an assumption.

Outbound direct calls (2 sites):

| site | target | inventory name |
|---|---|---|
| `0x32e297` | `0x32d6a8` | `FUN_0110d6a8` |
| `0x32e37f` | `0x72e4c` | `__security_check_cookie` |

Inbound call sites: 4.

| calling row | inventory name |
|---|---|
| `0xf94c7` | `FUN_00ed93d2` |
| `0xf94e3` | `FUN_00ed93d2` |
| `0x32e392` | `FUN_0110e391` |
| `0x32e39f` | `FUN_0110e39e` |

## Call evidence

| measurement | value |
|---|---|
| decoded instructions | 92 of 367 bytes |
| direct call sites | 2 |
| indirect call sites (through IAT) | 7 |
| conditional branches | 4 |
| unconditional jumps | 1 |
| returns | 1 |
| inbound call sites | 4 |

Data references into `.rdata` and `.data`:

- `0x123c034` (.data)
- `0x11fbdb0` (.rdata)
- `0x113301c` (.rdata)
- `0x11fbd58` (.rdata)
- `0x11be4b4` (.rdata)
- `0x11fbde0` (.rdata)
- `0x1133010` (.rdata)
- `0x11fbd9c` (.rdata)
- `0x1246648` (.data)
- `0x1133958` (.rdata)
- `0x11fbe4c` (.rdata)
- `0x1246548` (.data)
- `0x11fbe58` (.rdata)
- `0x1133014` (.rdata)

## Acceptance

The per-RVA result in [T-126 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t126.json) binds this page, the capture, the exact body and an independent instruction-level review. `python tools/check_t126.py` reproduces the byte, decode and call checks; a structural PASS is not a semantic acceptance. All twelve pages share one boundary gate run at the batch boundary.

## Limits and unknowns

The speed read at `+0x34` (shr 0x10) is `~MHz`, a register-local computation, not a data-load. Its interpretation is not established.

No page in this family counts a GPU candidate as accepted semantics; every claim above is static instruction-level evidence, and no runtime observation supports any statement here.
