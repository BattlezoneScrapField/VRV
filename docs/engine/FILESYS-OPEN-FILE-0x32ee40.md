# ANSI file open: maps desired access and share mode into CreateFileA flags

`FUN_0110ee40`, RVA `0x32ee40`, VA `0x110ee40`: 322 bytes, 95 instructions, all 322 bytes decoded. ECX supplies `this` where the body reads it.

Binary: `public-2.0.185-live.exe`, capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`. Body SHA-256 `989ab5c5bae9084931bb759cb3b7bef29849f3b928350a5403c5c59d03a6aa00`.

Evidence: [retained disassembly](../../../../_BZ_REA/evidence/deep/coverage/capture-disassembly-0x32ee40.txt), [census and callers](../../../../_BZ_REA/evidence/deep/coverage/scout-t126-0x32ee40.json), [T-126 support record](../../../../_BZ_REA/evidence/deep/coverage/t126-support-readings.json), [PE import and string readings](../../../../_BZ_REA/evidence/deep/coverage/t126-import-strings.txt).

<!-- procedure-contracts: 0x32ee40 -->

## Observed contract

The `file.cpp` literal, the `CreateFileA` and `GetLastError` imports and the `Error occured opening '%s'. GetLastError: %d (0x%08X)` message fix this body as the ANSI open helper whose flags are decoded from one mode argument.

This page's verified surface is the file open helper behaviour measured over the full body: the decoded instructions, the recorded call edges, the data references listed below and the retained census. Anything not visible in those artefacts is an unknown, not an assumption.

Outbound direct calls (2 sites):

| site | target | inventory name |
|---|---|---|
| `0x32ef29` | `0x32d6a8` | `FUN_0110d6a8` |
| `0x32ef6d` | `0x32d6a8` | `FUN_0110d6a8` |

Inbound call sites: 10.

| calling row | inventory name |
|---|---|
| `0x9c75a` | `FUN_00e7c5e1` |
| `0x9e501` | `unnamed row` |
| `0x9e649` | `unnamed row` |
| `0x265af8` | `FUN_01045a70` |
| `0x26eb82` | `FUN_0104ea48` |
| `0x26ebf9` | `FUN_0104ea48` |
| `0x26ec81` | `FUN_0104ea48` |
| `0x26ed3c` | `FUN_0104ea48` |
| `0x278532` | `FUN_010584aa` |
| `0x32ec31` | `FUN_0110ec05` |

## Call evidence

| measurement | value |
|---|---|
| decoded instructions | 95 of 322 bytes |
| direct call sites | 2 |
| indirect call sites (through IAT) | 2 |
| conditional branches | 5 |
| unconditional jumps | 3 |
| returns | 1 |
| inbound call sites | 10 |

Data references into `.rdata` and `.data`:

- `0x1133204` (.rdata)
- `0x1133164` (.rdata)
- `0x11fc010` (.rdata)
- `0x11be4b4` (.rdata)
- `0x11fbfe4` (.rdata)
- `0x11fc074` (.rdata)

## Acceptance

The per-RVA result in [T-126 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t126.json) binds this page, the capture, the exact body and an independent instruction-level review. `python tools/check_t126.py` reproduces the byte, decode and call checks; a structural PASS is not a semantic acceptance. All twelve pages share one boundary gate run at the batch boundary.

## Limits and unknowns

The meaning of the decoded access/disposition codes and the caller's expectations on the returned handle are not established here.

No page in this family counts a GPU candidate as accepted semantics; every claim above is static instruction-level evidence, and no runtime observation supports any statement here.
