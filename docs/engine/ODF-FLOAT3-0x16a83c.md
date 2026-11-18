# ODF three-float accessor: defaults pre-stored, %f %f %f parse overwrites componentwise

`FUN_00f4a83c`, RVA `0x16a83c`, VA `0xf4a83c`: 119 bytes, 42 instructions, all 119 bytes decoded. ECX supplies `this` where the body reads it.

Binary: `public-2.0.185-live.exe`, capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`. Body SHA-256 `8d13c4b5516a0a1834db05f1650e21979be2ec42b8e380bd82ef292f75a62440`.

This page is one of the twelve ODF parameter-database accessors documented as T-128. Every member starts with the same two-key lookup through `FUN_00f4979a` (`0x16979a`, documented in [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) and [FUN3D-PARAMETERDB.md](FUN3D-PARAMETERDB.md)): on a hit the body parses or resolves the stored text and returns al=1, on a miss it stores the caller's default in the out slot and returns al=0. The accessor-shape precedent is [AUDIO-SETTINGS-0xef650.md](AUDIO-SETTINGS-0xef650.md).

Evidence: [retained disassembly](../../../../_BZ_REA/evidence/deep/coverage/capture-disassembly-0x16a83c.txt), [census and callers](../../../../_BZ_REA/evidence/deep/coverage/scout-t128-0x16a83c.json), [format strings, flag tables, IAT names and float constants](../../../../_BZ_REA/evidence/deep/coverage/t128-import-strings.txt).

<!-- procedure-contracts: 0x16a83c -->

## Observed contract

The `%f %f %f` format at `0x11a1ed0` and the pre-store of the caller's three default floats into the out slots before `sscanf_s` fix this body as a three-component float reader where a partial or failed parse keeps the matching default lane.

This page's verified surface is the three-float parse with defaults as fallback lanes behaviour measured over the full body: the decoded instructions, the recorded call edges, the data references listed below and the retained census. Anything not visible in those artefacts is an unknown, not an assumption.

Outbound direct calls (2 sites):

| site | target | inventory name |
|---|---|---|
| `0x16a847` | `0x16979a` | `FUN_00f4979a` |
| `0x16a881` | `0xd980` | `FUN_00ded980` |

Inbound call sites: 10.

| calling row | inventory name |
|---|---|
| `0xd3ffc` | `GetODFVector` |
| `0x22c04d` | `FUN_0100bfae` |
| `0x22d099` | `FUN_0100cfa4` |
| `0x22d0d3` | `FUN_0100cfa4` |
| `0x22d10d` | `FUN_0100cfa4` |
| `0x22d149` | `FUN_0100cfa4` |
| `0x2391ab` | `FUN_01018fbc` |
| `0x239205` | `FUN_01018fbc` |
| `0x239265` | `FUN_01018fbc` |
| `0x2392c5` | `FUN_01018fbc` |

## Call evidence

| measurement | value |
|---|---|
| decoded instructions | 42 of 119 bytes |
| direct call sites | 2 |
| indirect call sites (through IAT) | 0 |
| conditional branches | 3 |
| unconditional jumps | 1 |
| returns | 1 |
| inbound call sites | 10 |

Data references into `.rdata` and `.data`:

- `0xf4979a` (.text)
- `0xf4a88d` (.text)
- `0xf4a889` (.text)
- `0x11a1ed0` (.rdata)
- `0xded980` (.text)
- `0xf4a8b0` (.text)
- `0xf4a8ae` (.text)

## Acceptance

The per-RVA result in [T-128 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t128.json) binds this page, the capture, the exact body and an independent instruction-level review. `python tools/check_t128.py` reproduces the byte, decode and call checks; a structural PASS is not a semantic acceptance. All twelve pages share one boundary gate run at the batch boundary.

## Limits and unknowns

Which ODF fields carry a three-float value, and how the caller consumes the triple, are not established here. A partial parse keeps the pre-stored default lane.

No page in this family counts a GPU candidate as accepted semantics; every claim above is static instruction-level evidence, and no runtime observation supports any statement here.
