# ODF integer accessor: atoi over the matched value

`FUN_00f4aad6`, RVA `0x16aad6`, VA `0xf4aad6`: 55 bytes, 27 instructions, all 55 bytes decoded. ECX supplies `this` where the body reads it.

Binary: `public-2.0.185-live.exe`, capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`. Body SHA-256 `d220e66bb26ff23ea9de7693e969b1c80e2ef5d2fc538d68309a37187737d232`.

This page is one of the twelve ODF parameter-database accessors documented as T-128. Every member starts with the same two-key lookup through `FUN_00f4979a` (`0x16979a`, documented in [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) and [FUN3D-PARAMETERDB.md](FUN3D-PARAMETERDB.md)): on a hit the body parses or resolves the stored text and returns al=1, on a miss it stores the caller's default in the out slot and returns al=0. The accessor-shape precedent is [AUDIO-SETTINGS-0xef650.md](AUDIO-SETTINGS-0xef650.md).

Evidence: [retained disassembly](../../../../_BZ_REA/evidence/deep/coverage/capture-disassembly-0x16aad6.txt), [census and callers](../../../../_BZ_REA/evidence/deep/coverage/scout-t128-0x16aad6.json), [format strings, flag tables, IAT names and float constants](../../../../_BZ_REA/evidence/deep/coverage/t128-import-strings.txt).

<!-- procedure-contracts: 0x16aad6 -->

## Observed contract

The `atoi` import at `0x1133700` fixes this body as the plain-integer member of the family: a hit converts the matched text into `*out`; a miss stores the caller's default from `[ebp+0x10]`.

This page's verified surface is the integer parse through atoi behaviour measured over the full body: the decoded instructions, the recorded call edges, the data references listed below and the retained census. Anything not visible in those artefacts is an unknown, not an assumption.

Outbound direct calls (1 sites):

| site | target | inventory name |
|---|---|---|
| `0x16aadc` | `0x16979a` | `FUN_00f4979a` |

Inbound call sites: 198.

| calling row | inventory name |
|---|---|
| `0x109e0` | `FUN_00df09ab` |
| `0x17071` | `FUN_00df7051` |
| `0x45263` | `FUN_00e251f6` |
| `0x452a0` | `FUN_00e251f6` |
| `0x453c3` | `FUN_00e251f6` |
| `0xcc474` | `FUN_00eac425` |
| `0xef67f` | `FUN_00ecf650` |
| `0xef6b9` | `FUN_00ecf650` |
| `0xefc6f` | `FUN_00ecf650` |
| `0xfcac9` | `unnamed row` |

…188 more inbound call sites are recorded in the census.

## Call evidence

| measurement | value |
|---|---|
| decoded instructions | 27 of 55 bytes |
| direct call sites | 1 |
| indirect call sites (through IAT) | 1 |
| conditional branches | 3 |
| unconditional jumps | 0 |
| returns | 2 |
| inbound call sites | 198 |

Data references into `.rdata` and `.data`:

- `0xf4979a` (.text)
- `0xf4aafd` (.text)
- `0xf4aaf8` (.text)
- `0x1133700` (.rdata)
- `0xf4ab09` (.text)

## Acceptance

The per-RVA result in [T-128 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t128.json) binds this page, the capture, the exact body and an independent instruction-level review. `python tools/check_t128.py` reproduces the byte, decode and call checks; a structural PASS is not a semantic acceptance. All twelve pages share one boundary gate run at the batch boundary.

## Limits and unknowns

The `atoi` failure convention (0 on non-numeric text) is the CRT's, not this body's; no caller-side handling is visible in these bytes.

No page in this family counts a GPU candidate as accepted semantics; every claim above is static instruction-level evidence, and no runtime observation supports any statement here.
