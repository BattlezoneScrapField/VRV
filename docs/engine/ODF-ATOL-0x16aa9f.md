# ODF long integer accessor: atol over the matched value

`FUN_00f4aa9f`, RVA `0x16aa9f`, VA `0xf4aa9f`: 55 bytes, 27 instructions, all 55 bytes decoded. ECX supplies `this` where the body reads it.

Binary: `public-2.0.185-live.exe`, capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`. Body SHA-256 `bb9e2871b4e7671cb114c8085469267a256e819e0400ee5193a6bef0e6a6e023`.

This page is one of the twelve ODF parameter-database accessors documented as T-128. Every member starts with the same two-key lookup through `FUN_00f4979a` (`0x16979a`, documented in [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) and [FUN3D-PARAMETERDB.md](FUN3D-PARAMETERDB.md)): on a hit the body parses or resolves the stored text and returns al=1, on a miss it stores the caller's default in the out slot and returns al=0. The accessor-shape precedent is [AUDIO-SETTINGS-0xef650.md](AUDIO-SETTINGS-0xef650.md).

Evidence: [retained disassembly](../../../../_BZ_REA/evidence/deep/coverage/capture-disassembly-0x16aa9f.txt), [census and callers](../../../../_BZ_REA/evidence/deep/coverage/scout-t128-0x16aa9f.json), [format strings, flag tables, IAT names and float constants](../../../../_BZ_REA/evidence/deep/coverage/t128-import-strings.txt).

<!-- procedure-contracts: 0x16aa9f -->

## Observed contract

The `atol` import at `0x1133710` fixes this body as the long-integer member of the family: a hit converts the matched text into `*out`; a miss stores the caller's default from `[ebp+0x10]`.

This page's verified surface is the long integer parse through atol behaviour measured over the full body: the decoded instructions, the recorded call edges, the data references listed below and the retained census. Anything not visible in those artefacts is an unknown, not an assumption.

Outbound direct calls (1 sites):

| site | target | inventory name |
|---|---|---|
| `0x16aaa5` | `0x16979a` | `FUN_00f4979a` |

Inbound call sites: 23.

| calling row | inventory name |
|---|---|
| `0x1099f` | `FUN_00df096a` |
| `0xcd838` | `FUN_00ead7f4` |
| `0xefb6d` | `FUN_00ecf650` |
| `0xefb86` | `FUN_00ecf650` |
| `0xefc06` | `FUN_00ecf650` |
| `0x12a369` | `FUN_00f0a1d9` |
| `0x14b61d` | `FUN_00f2b588` |
| `0x166e8e` | `FUN_00f46c49` |
| `0x175d5b` | `FUN_00f55d15` |
| `0x1761b8` | `FUN_00f56174` |

…13 more inbound call sites are recorded in the census.

## Call evidence

| measurement | value |
|---|---|
| decoded instructions | 27 of 55 bytes |
| direct call sites | 1 |
| indirect call sites (through IAT) | 1 |
| conditional branches | 3 |
| unconditional jumps | 0 |
| returns | 2 |
| inbound call sites | 23 |

Data references into `.rdata` and `.data`:

- `0xf4979a` (.text)
- `0xf4aac6` (.text)
- `0xf4aac1` (.text)
- `0x1133710` (.rdata)
- `0xf4aad2` (.text)

## Acceptance

The per-RVA result in [T-128 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t128.json) binds this page, the capture, the exact body and an independent instruction-level review. `python tools/check_t128.py` reproduces the byte, decode and call checks; a structural PASS is not a semantic acceptance. All twelve pages share one boundary gate run at the batch boundary.

## Limits and unknowns

The `atol` failure convention (0 on non-numeric text) is the CRT's, not this body's; no caller-side handling is visible in these bytes.

No page in this family counts a GPU candidate as accepted semantics; every claim above is static instruction-level evidence, and no runtime observation supports any statement here.
