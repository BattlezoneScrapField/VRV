# ODF bracket-argument accessor: passes the matched value to FUN_010a2310 with a '[' argument

`FUN_00f4af0e`, RVA `0x16af0e`, VA `0xf4af0e`: 65 bytes, 32 instructions, all 65 bytes decoded. ECX supplies `this` where the body reads it.

Binary: `public-2.0.185-live.exe`, capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`. Body SHA-256 `8b600f72e0bdd149850047f1450580767053d28bec97fe43bdce352e7386c564`.

This page is one of the twelve ODF parameter-database accessors documented as T-128. Every member starts with the same two-key lookup through `FUN_00f4979a` (`0x16979a`, documented in [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) and [FUN3D-PARAMETERDB.md](FUN3D-PARAMETERDB.md)): on a hit the body parses or resolves the stored text and returns al=1, on a miss it stores the caller's default in the out slot and returns al=0. The accessor-shape precedent is [AUDIO-SETTINGS-0xef650.md](AUDIO-SETTINGS-0xef650.md).

Evidence: [retained disassembly](../../../../_BZ_REA/evidence/deep/coverage/capture-disassembly-0x16af0e.txt), [census and callers](../../../../_BZ_REA/evidence/deep/coverage/scout-t128-0x16af0e.json), [format strings, flag tables, IAT names and float constants](../../../../_BZ_REA/evidence/deep/coverage/t128-import-strings.txt).

<!-- procedure-contracts: 0x16af0e -->

## Observed contract

The single call `FUN_010a2310(0, 0, value, 0x5b, -1, 0)` over the matched text fixes this body as the member that delegates the matched value to `FUN_010a2310` with the `[` character (`0x5b`) passed as one stack argument, and stores the returned dword in the out slot.

This page's verified surface is the matched-text delegation with a bracket argument behaviour measured over the full body: the decoded instructions, the recorded call edges, the data references listed below and the retained census. Anything not visible in those artefacts is an unknown, not an assumption.

Outbound direct calls (2 sites):

| site | target | inventory name |
|---|---|---|
| `0x16af15` | `0x16979a` | `FUN_00f4979a` |
| `0x16af30` | `0x2c2310` | `FUN_010a2310` |

Inbound call sites: 10.

| calling row | inventory name |
|---|---|
| `0xbb5b6` | `FUN_00e9b2ce` |
| `0xbf1aa` | `FUN_00e9f0f7` |
| `0x13b6b1` | `FUN_00f1b360` |
| `0x14950a` | `FUN_00f29457` |
| `0x14e34d` | `FUN_00f2dd64` |
| `0x179933` | `FUN_00f59687` |
| `0x17b953` | `FUN_00f5b6ac` |
| `0x182e55` | `FUN_00f62e0f` |
| `0x20101d` | `FUN_00fe0e30` |
| `0x22c6ee` | `FUN_0100c67f` |

## Call evidence

| measurement | value |
|---|---|
| decoded instructions | 32 of 65 bytes |
| direct call sites | 2 |
| indirect call sites (through IAT) | 0 |
| conditional branches | 3 |
| unconditional jumps | 1 |
| returns | 1 |
| inbound call sites | 10 |

Data references into `.rdata` and `.data`:

- `0xf4979a` (.text)
- `0xf4af3e` (.text)
- `0xf4af3a` (.text)
- `0x10a2310` (.text)
- `0xf4af4c` (.text)
- `0xf4af4a` (.text)

## Acceptance

The per-RVA result in [T-128 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t128.json) binds this page, the capture, the exact body and an independent instruction-level review. `python tools/check_t128.py` reproduces the byte, decode and call checks; a structural PASS is not a semantic acceptance. All twelve pages share one boundary gate run at the batch boundary.

## Limits and unknowns

`FUN_010a2310` lies outside this batch and is not documented; only its call shape here is measured. That the `[` argument marks a list syntax is a reading of the constant, not an established contract.

No page in this family counts a GPU candidate as accepted semantics; every claim above is static instruction-level evidence, and no runtime observation supports any statement here.
