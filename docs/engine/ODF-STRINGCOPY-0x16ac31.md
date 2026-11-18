# ODF string accessor: strncpy_s copy with an in-place %n-to-%d sanitization

`FUN_00f4ac31`, RVA `0x16ac31`, VA `0xf4ac31`: 184 bytes, 80 instructions, all 184 bytes decoded. ECX supplies `this` where the body reads it.

Binary: `public-2.0.185-live.exe`, capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`. Body SHA-256 `1e6461096b3af9c933b19c29ccee4c769742296b1d1a2f93d73e3ac2d0195ec4`.

This page is one of the twelve ODF parameter-database accessors documented as T-128. Every member starts with the same two-key lookup through `FUN_00f4979a` (`0x16979a`, documented in [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) and [FUN3D-PARAMETERDB.md](FUN3D-PARAMETERDB.md)): on a hit the body parses or resolves the stored text and returns al=1, on a miss it stores the caller's default in the out slot and returns al=0. The accessor-shape precedent is [AUDIO-SETTINGS-0xef650.md](AUDIO-SETTINGS-0xef650.md).

Evidence: [retained disassembly](../../../../_BZ_REA/evidence/deep/coverage/capture-disassembly-0x16ac31.txt), [census and callers](../../../../_BZ_REA/evidence/deep/coverage/scout-t128-0x16ac31.json), [format strings, flag tables, IAT names and float constants](../../../../_BZ_REA/evidence/deep/coverage/t128-import-strings.txt).

<!-- procedure-contracts: 0x16ac31 -->

## Observed contract

The `strncpy_s` import at `0x1133958`, the byte loop that rewrites every `%n` pair (0x25 0x6e) to `%d` (0x64) in the destination, and the caller's fallback string argument fix this body as the string member of the family: the returned buffer never contains a literal `%n`, whichever path filled it.

This page's verified surface is the bounded string copy with %n sanitization behaviour measured over the full body: the decoded instructions, the recorded call edges, the data references listed below and the retained census. Anything not visible in those artefacts is an unknown, not an assumption.

Outbound direct calls (1 sites):

| site | target | inventory name |
|---|---|---|
| `0x16ac39` | `0x16979a` | `FUN_00f4979a` |

Inbound call sites: 292.

| calling row | inventory name |
|---|---|
| `0x1091d` | `FUN_00df08e5` |
| `0x18cdb` | `FUN_00df8cb8` |
| `0x449b7` | `unnamed row` |
| `0x452cf` | `FUN_00e251f6` |
| `0x45c91` | `FUN_00e25c64` |
| `0xbb3e5` | `FUN_00e9b2ce` |
| `0xbb514` | `FUN_00e9b2ce` |
| `0xbb547` | `FUN_00e9b2ce` |
| `0x11e584` | `unnamed row` |
| `0x11e5cd` | `unnamed row` |

…282 more inbound call sites are recorded in the census.

## Call evidence

| measurement | value |
|---|---|
| decoded instructions | 80 of 184 bytes |
| direct call sites | 1 |
| indirect call sites (through IAT) | 2 |
| conditional branches | 16 |
| unconditional jumps | 2 |
| returns | 1 |
| inbound call sites | 292 |

Data references into `.rdata` and `.data`:

- `0xf4979a` (.text)
- `0xf4ac91` (.text)
- `0xf4ac8d` (.text)
- `0x1133958` (.rdata)
- `0xf4ac68` (.text)
- `0xf4ac88` (.text)
- `0xf4ac77` (.text)
- `0xf4ace5` (.text)
- `0xf4ace3` (.text)
- `0xf4acb5` (.text)
- `0xf4acb8` (.text)
- `0xf4acbd` (.text)
- `0xf4acde` (.text)
- `0xf4accd` (.text)

## Acceptance

The per-RVA result in [T-128 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t128.json) binds this page, the capture, the exact body and an independent instruction-level review. `python tools/check_t128.py` reproduces the byte, decode and call checks; a structural PASS is not a semantic acceptance. All twelve pages share one boundary gate run at the batch boundary.

## Limits and unknowns

Whether a literal `%n` in an ODF string is legitimate content the engine wants preserved is not established; the rewrite is measured, the intent is inferred. The scan starts at index 1 of the copy, so a `%n` spanning nothing else is fully covered by the measured loop bounds.

No page in this family counts a GPU candidate as accepted semantics; every claim above is static instruction-level evidence, and no runtime observation supports any statement here.
