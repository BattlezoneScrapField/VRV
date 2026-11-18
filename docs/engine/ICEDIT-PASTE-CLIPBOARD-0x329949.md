# IC-EDT control pastes clipboard text through USER32 and a report veneer

`FUN_01109949`, RVA `0x329949`, VA `0x1109949`: 171 bytes, 53 instructions, all 171 bytes decoded. ECX supplies `this` where the body reads it.

Binary: `public-2.0.185-live.exe`, capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`. Body SHA-256 `e21ac3a2d8cc02640d4c13e43822ee92c33f258b54b7cf8a4ce7cd132a97ac55`.

Evidence: [retained disassembly](../../../../_BZ_REA/evidence/deep/coverage/capture-disassembly-0x329949.txt), [census and callers](../../../../_BZ_REA/evidence/deep/coverage/scout-t126-0x329949.json), [T-126 support record](../../../../_BZ_REA/evidence/deep/coverage/t126-support-readings.json), [PE import and string readings](../../../../_BZ_REA/evidence/deep/coverage/t126-import-strings.txt).

<!-- procedure-contracts: 0x329949 -->

## Observed contract

User32 clipboard calls (`OpenClipboard`, `CloseClipboard`, `GlobalLock`) plus the shared report veneer `FUN_0110d6a8` and the source literal `icedit.cpp` fix this body as the clipboard-ingestion path of the interface editor, not a file or network reader.

This page's verified surface is the clipboard paste into an edit control behaviour measured over the full body: the decoded instructions, the recorded call edges, the data references listed below and the retained census. Anything not visible in those artefacts is an unknown, not an assumption.

Outbound direct calls (4 sites):

| site | target | inventory name |
|---|---|---|
| `0x329976` | `0x329ab1` | `FUN_01109ab1` |
| `0x329993` | `0x329bae` | `FUN_01109bae` |
| `0x3299a3` | `0x329c33` | `FUN_01109c33` |
| `0x3299e9` | `0x32d6a8` | `FUN_0110d6a8` |

Inbound call sites: 1.

| calling row | inventory name |
|---|---|
| `0x329366` | `FUN_01108f9e` |

## Call evidence

| measurement | value |
|---|---|
| decoded instructions | 53 of 171 bytes |
| direct call sites | 4 |
| indirect call sites (through IAT) | 4 |
| conditional branches | 4 |
| unconditional jumps | 1 |
| returns | 1 |
| inbound call sites | 1 |

Data references into `.rdata` and `.data`:

- `0x1133590` (.rdata)
- `0x11335a0` (.rdata)
- `0x11330e4` (.rdata)
- `0x113359c` (.rdata)
- `0x11fb70c` (.rdata)
- `0x1190d44` (.rdata)
- `0x11fb748` (.rdata)

## Acceptance

The per-RVA result in [T-126 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t126.json) binds this page, the capture, the exact body and an independent instruction-level review. `python tools/check_t126.py` reproduces the byte, decode and call checks; a structural PASS is not a semantic acceptance. All twelve pages share one boundary gate run at the batch boundary.

## Limits and unknowns

The clipboard format actually ingested (CF_TEXT or a private one), the meaning of the field at `+0x2c8` and the three callees' contracts are not established by these bytes.

No page in this family counts a GPU candidate as accepted semantics; every claim above is static instruction-level evidence, and no runtime observation supports any statement here.
