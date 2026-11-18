# ODF hex-or-decimal integer accessor: 0x-prefixed values through sscanf, else atoi

`FUN_00f4a77f`, RVA `0x16a77f`, VA `0xf4a77f`: 86 bytes, 38 instructions, all 86 bytes decoded. ECX supplies `this` where the body reads it.

Binary: `public-2.0.185-live.exe`, capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`. Body SHA-256 `e7a65cbbb804d7655122fcc925404e47e8a2c982ef2c12ebea6c014ffd0bd7f5`.

This page is one of the twelve ODF parameter-database accessors documented as T-128. Every member starts with the same two-key lookup through `FUN_00f4979a` (`0x16979a`, documented in [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) and [FUN3D-PARAMETERDB.md](FUN3D-PARAMETERDB.md)): on a hit the body parses or resolves the stored text and returns al=1, on a miss it stores the caller's default in the out slot and returns al=0. The accessor-shape precedent is [AUDIO-SETTINGS-0xef650.md](AUDIO-SETTINGS-0xef650.md).

Evidence: [retained disassembly](../../../../_BZ_REA/evidence/deep/coverage/capture-disassembly-0x16a77f.txt), [census and callers](../../../../_BZ_REA/evidence/deep/coverage/scout-t128-0x16a77f.json), [format strings, flag tables, IAT names and float constants](../../../../_BZ_REA/evidence/deep/coverage/t128-import-strings.txt).

<!-- procedure-contracts: 0x16a77f -->

## Observed contract

The `0x` prefix test on the matched value (`cmp byte ptr [eax] 0x30` then `0x78`), the `%x` format at `0x11a251c` and the `atoi` import at `0x1133700` fix this body as an integer accessor that accepts both textual hex and decimal.

This page's verified surface is the hex-or-decimal integer parse behaviour measured over the full body: the decoded instructions, the recorded call edges, the data references listed below and the retained census. Anything not visible in those artefacts is an unknown, not an assumption.

Outbound direct calls (2 sites):

| site | target | inventory name |
|---|---|---|
| `0x16a785` | `0x16979a` | `FUN_00f4979a` |
| `0x16a7ac` | `0xd980` | `FUN_00ded980` |

Inbound call sites: 2.

| calling row | inventory name |
|---|---|
| `0xd41b4` | `GetODFHexInt` |
| `0x10443e` | `FUN_00ee3ee7` |

## Call evidence

| measurement | value |
|---|---|
| decoded instructions | 38 of 86 bytes |
| direct call sites | 2 |
| indirect call sites (through IAT) | 1 |
| conditional branches | 5 |
| unconditional jumps | 1 |
| returns | 2 |
| inbound call sites | 2 |

Data references into `.rdata` and `.data`:

- `0xf4979a` (.text)
- `0xf4a7c5` (.text)
- `0xf4a7c0` (.text)
- `0xf4a7b6` (.text)
- `0x11a251c` (.rdata)
- `0xded980` (.text)
- `0x1133700` (.rdata)
- `0xf4a7d1` (.text)

## Acceptance

The per-RVA result in [T-128 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t128.json) binds this page, the capture, the exact body and an independent instruction-level review. `python tools/check_t128.py` reproduces the byte, decode and call checks; a structural PASS is not a semantic acceptance. All twelve pages share one boundary gate run at the batch boundary.

## Limits and unknowns

On the hex path the `sscanf_s` return is ignored: a failed parse leaves the out slot untouched. Whether any caller relies on that is not established by these bytes.

No page in this family counts a GPU candidate as accepted semantics; every claim above is static instruction-level evidence, and no runtime observation supports any statement here.
