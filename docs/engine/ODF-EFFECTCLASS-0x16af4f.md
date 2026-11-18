# ODF EffectClass accessor: resolver through the EffectClass block constructor FUN_00dfe743

`FUN_00f4af4f`, RVA `0x16af4f`, VA `0xf4af4f`: 72 bytes, 36 instructions, all 72 bytes decoded. ECX supplies `this` where the body reads it.

Binary: `public-2.0.185-live.exe`, capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`. Body SHA-256 `10d822fc9e1e4b9c3631d630c39f443f8e64cff337f51b4e2ee78a9dbb1ca2a6`.

This page is one of the twelve ODF parameter-database accessors documented as T-128. Every member starts with the same two-key lookup through `FUN_00f4979a` (`0x16979a`, documented in [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) and [FUN3D-PARAMETERDB.md](FUN3D-PARAMETERDB.md)): on a hit the body parses or resolves the stored text and returns al=1, on a miss it stores the caller's default in the out slot and returns al=0. The accessor-shape precedent is [AUDIO-SETTINGS-0xef650.md](AUDIO-SETTINGS-0xef650.md).

Evidence: [retained disassembly](../../../../_BZ_REA/evidence/deep/coverage/capture-disassembly-0x16af4f.txt), [census and callers](../../../../_BZ_REA/evidence/deep/coverage/scout-t128-0x16af4f.json), [format strings, flag tables, IAT names and float constants](../../../../_BZ_REA/evidence/deep/coverage/t128-import-strings.txt).

<!-- procedure-contracts: 0x16af4f -->

## Observed contract

The class resolver `0xdfe743` (identified as the EffectClass block constructor by the descriptions lineage in rva-0001.md) and the preserved `this`/`edx` context fix this body as the EffectClass member of the family.

This page's verified surface is the typed resolve through the EffectClass constructor behaviour measured over the full body: the decoded instructions, the recorded call edges, the data references listed below and the retained census. Anything not visible in those artefacts is an unknown, not an assumption.

Outbound direct calls (2 sites):

| site | target | inventory name |
|---|---|---|
| `0x16af5c` | `0x16979a` | `FUN_00f4979a` |
| `0x16af76` | `0x1e743` | `FUN_00dfe743` |

Inbound call sites: 16.

| calling row | inventory name |
|---|---|
| `0x1a76e` | `FUN_00dfa74d` |
| `0xbb5d8` | `FUN_00e9b2ce` |
| `0xbf1cc` | `FUN_00e9f0f7` |
| `0x13b6d3` | `FUN_00f1b360` |
| `0x143fd8` | `FUN_00f22e51` |
| `0x14952c` | `FUN_00f29457` |
| `0x14e36f` | `FUN_00f2dd64` |
| `0x172ea1` | `FUN_00f52c9b` |
| `0x179955` | `FUN_00f59687` |
| `0x17b975` | `FUN_00f5b6ac` |

…6 more inbound call sites are recorded in the census.

## Call evidence

| measurement | value |
|---|---|
| decoded instructions | 36 of 72 bytes |
| direct call sites | 2 |
| indirect call sites (through IAT) | 0 |
| conditional branches | 3 |
| unconditional jumps | 1 |
| returns | 1 |
| inbound call sites | 16 |

Data references into `.rdata` and `.data`:

- `0xf4979a` (.text)
- `0xf4af84` (.text)
- `0xf4af80` (.text)
- `0xdfe743` (.text)
- `0xf4af92` (.text)
- `0xf4af90` (.text)

## Acceptance

The per-RVA result in [T-128 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t128.json) binds this page, the capture, the exact body and an independent instruction-level review. `python tools/check_t128.py` reproduces the byte, decode and call checks; a structural PASS is not a semantic acceptance. All twelve pages share one boundary gate run at the batch boundary.

## Limits and unknowns

What the returned pointer represents in the engine's object model, and the full contract of the constructor `0xdfe743`, are not established by these bytes.

No page in this family counts a GPU candidate as accepted semantics; every claim above is static instruction-level evidence, and no runtime observation supports any statement here.
