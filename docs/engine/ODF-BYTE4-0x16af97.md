# ODF four-int accessor: repacks four parsed integers into a 32-bit word in measured lane order

`FUN_00f4af97`, RVA `0x16af97`, VA `0xf4af97`: 160 bytes, 65 instructions, all 160 bytes decoded. ECX supplies `this` where the body reads it.

Binary: `public-2.0.185-live.exe`, capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`. Body SHA-256 `80bee4bc32f2d876fc48f51c4f25f6d50da28107b1ccc4e33afa36c6c10d9d31`.

This page is one of the twelve ODF parameter-database accessors documented as T-128. Every member starts with the same two-key lookup through `FUN_00f4979a` (`0x16979a`, documented in [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) and [FUN3D-PARAMETERDB.md](FUN3D-PARAMETERDB.md)): on a hit the body parses or resolves the stored text and returns al=1, on a miss it stores the caller's default in the out slot and returns al=0. The accessor-shape precedent is [AUDIO-SETTINGS-0xef650.md](AUDIO-SETTINGS-0xef650.md).

Evidence: [retained disassembly](../../../../_BZ_REA/evidence/deep/coverage/capture-disassembly-0x16af97.txt), [census and callers](../../../../_BZ_REA/evidence/deep/coverage/scout-t128-0x16af97.json), [format strings, flag tables, IAT names and float constants](../../../../_BZ_REA/evidence/deep/coverage/t128-import-strings.txt).

<!-- procedure-contracts: 0x16af97 -->

## Observed contract

The `%d %d %d %d` format at `0x11a1eb8` and the `sscanf_s` argument order fix the mapping: textual components 1, 2, 3 and 4 land in result bits 16-23, 8-15, 0-7 and 24-31 respectively. The measured repack is `out = (b[-8]<<8 | b[-0xc])<<8 | b[-0x10]<<8 | b[-0x14]`.

This page's verified surface is the four-integer parse into a packed 32-bit word behaviour measured over the full body: the decoded instructions, the recorded call edges, the data references listed below and the retained census. Anything not visible in those artefacts is an unknown, not an assumption.

Outbound direct calls (3 sites):

| site | target | inventory name |
|---|---|---|
| `0x16afb0` | `0x16979a` | `FUN_00f4979a` |
| `0x16affb` | `0xd980` | `FUN_00ded980` |
| `0x16b030` | `0x72e4c` | `__security_check_cookie` |

Inbound call sites: 43.

| calling row | inventory name |
|---|---|
| `0x108d9` | `FUN_00df08a4` |
| `0xbb617` | `FUN_00e9b2ce` |
| `0xbb636` | `FUN_00e9b2ce` |
| `0xbb655` | `FUN_00e9b2ce` |
| `0xbb674` | `FUN_00e9b2ce` |
| `0xbf20b` | `FUN_00e9f0f7` |
| `0xbf22a` | `FUN_00e9f0f7` |
| `0xbf249` | `FUN_00e9f0f7` |
| `0x1046c9` | `FUN_00ee3ee7` |
| `0x1046e5` | `FUN_00ee3ee7` |

…33 more inbound call sites are recorded in the census.

## Call evidence

| measurement | value |
|---|---|
| decoded instructions | 65 of 160 bytes |
| direct call sites | 3 |
| indirect call sites (through IAT) | 0 |
| conditional branches | 3 |
| unconditional jumps | 1 |
| returns | 1 |
| inbound call sites | 43 |

Data references into `.rdata` and `.data`:

- `0x123c034` (.data)
- `0xf4979a` (.text)
- `0xf4b01e` (.text)
- `0xf4b01a` (.text)
- `0x11a1eb8` (.rdata)
- `0xded980` (.text)
- `0xf4b029` (.text)
- `0xf4b027` (.text)
- `0xe52e4c` (.text)

## Acceptance

The per-RVA result in [T-128 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t128.json) binds this page, the capture, the exact body and an independent instruction-level review. `python tools/check_t128.py` reproduces the byte, decode and call checks; a structural PASS is not a semantic acceptance. All twelve pages share one boundary gate run at the batch boundary.

## Limits and unknowns

The lane mapping is measured, not interpreted: textual components 1, 2, 3 and 4 occupy result bits 16-23, 8-15, 0-7 and 24-31 respectively. Parsed values are `or`-ed unmasked and unclamped: text outside 0..255 bleeds across lanes, and which ODF fields rely on that is not established here.

No page in this family counts a GPU candidate as accepted semantics; every claim above is static instruction-level evidence, and no runtime observation supports any statement here.
