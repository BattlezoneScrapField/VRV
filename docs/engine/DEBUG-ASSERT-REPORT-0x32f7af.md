# Assert report veneer: formats file, line and value into three log lines and a modal box

`FUN_0110f7af`, RVA `0x32f7af`, VA `0x110f7af`: 265 bytes, 62 instructions, all 265 bytes decoded. ECX supplies `this` where the body reads it.

Binary: `public-2.0.185-live.exe`, capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`. Body SHA-256 `1e206c8ee3869fd88a0c368312345eec122cb23c4321c78858eb353d1a4efd3d`.

Evidence: [retained disassembly](../../../../_BZ_REA/evidence/deep/coverage/capture-disassembly-0x32f7af.txt), [census and callers](../../../../_BZ_REA/evidence/deep/coverage/scout-t126-0x32f7af.json), [T-126 support record](../../../../_BZ_REA/evidence/deep/coverage/t126-support-readings.json), [PE import and string readings](../../../../_BZ_REA/evidence/deep/coverage/t126-import-strings.txt).

<!-- procedure-contracts: 0x32f7af -->

## Observed contract

The `debug.cpp` literal, the `%s(%d)` format, the three consecutive report veneers at line ids `0x2cd`, `0x2ce` and `0x2cf` and the modal box through `0x110d435` fix this body as the diagnostic veneer used before the fatal sink, not as a fatal sink itself.

This page's verified surface is the assert/diagnostic report behaviour measured over the full body: the decoded instructions, the recorded call edges, the data references listed below and the retained census. Anything not visible in those artefacts is an unknown, not an assumption.

Outbound direct calls (6 sites):

| site | target | inventory name |
|---|---|---|
| `0x32f7cc` | `0xc819` | `FUN_00dec819` |
| `0x32f816` | `0x32d6a8` | `FUN_0110d6a8` |
| `0x32f84e` | `0x32d6a8` | `FUN_0110d6a8` |
| `0x32f884` | `0x32d6a8` | `FUN_0110d6a8` |
| `0x32f89a` | `0x32d435` | `FUN_0110d435` |
| `0x32f8ac` | `0x32d53a` | `FUN_0110d53a` |

Inbound call sites: 172.

| calling row | inventory name |
|---|---|
| `0x59406` | `FUN_00e393ba` |
| `0x5a2db` | `FUN_00e3a28f` |
| `0x6458e` | `FUN_00e44550` |
| `0x67d47` | `FUN_00e47cff` |
| `0x67d99` | `FUN_00e47d4d` |
| `0x67dea` | `FUN_00e47d9f` |
| `0x68f5c` | `FUN_00e48eeb` |
| `0x6904d` | `FUN_00e48fa7` |
| `0x691f3` | `FUN_00e4919d` |
| `0x6971a` | `unnamed row` |

…162 more inbound call sites are recorded in the census.

## Call evidence

| measurement | value |
|---|---|
| decoded instructions | 62 of 265 bytes |
| direct call sites | 6 |
| indirect call sites (through IAT) | 0 |
| conditional branches | 0 |
| unconditional jumps | 0 |
| returns | 1 |
| inbound call sites | 172 |

Data references into `.rdata` and `.data`:

- `0x11fc174` (.rdata)
- `0x11fc1a0` (.rdata)
- `0x1190d44` (.rdata)
- `0x1190f04` (.rdata)
- `0x11fc1a8` (.rdata)
- `0x11fc1bc` (.rdata)

## Acceptance

The per-RVA result in [T-126 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t126.json) binds this page, the capture, the exact body and an independent instruction-level review. `python tools/check_t126.py` reproduces the byte, decode and call checks; a structural PASS is not a semantic acceptance. All twelve pages share one boundary gate run at the batch boundary.

## Limits and unknowns

Which assert sites reach this veneer, the exact format triple it emits and the meaning of the two globals at `0x1494b70`/`0x1494b74` are not established here.

No page in this family counts a GPU candidate as accepted semantics; every claim above is static instruction-level evidence, and no runtime observation supports any statement here.
