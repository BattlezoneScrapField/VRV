# ODF blend-pair accessor: two blend-mode names into a packed two-nibble word

`FUN_00f4958c`, RVA `0x16958c`, VA `0xf4958c`: 262 bytes, 85 instructions, all 262 bytes decoded. ECX supplies `this` where the body reads it.

Binary: `public-2.0.185-live.exe`, capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`. Body SHA-256 `b7fdf07e7867f9fb72ea2bcf4e0e17e5dbad8a6ca726c1963a56f9aee5253efa`.

This page is one of the twelve ODF parameter-database accessors documented as T-128. Every member starts with the same two-key lookup through `FUN_00f4979a` (`0x16979a`, documented in [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) and [FUN3D-PARAMETERDB.md](FUN3D-PARAMETERDB.md)): on a hit the body parses or resolves the stored text and returns al=1, on a miss it stores the caller's default in the out slot and returns al=0. The accessor-shape precedent is [AUDIO-SETTINGS-0xef650.md](AUDIO-SETTINGS-0xef650.md).

Evidence: [retained disassembly](../../../../_BZ_REA/evidence/deep/coverage/capture-disassembly-0x16958c.txt), [census and callers](../../../../_BZ_REA/evidence/deep/coverage/scout-t128-0x16958c.json), [format strings, flag tables, IAT names and float constants](../../../../_BZ_REA/evidence/deep/coverage/t128-import-strings.txt).

<!-- procedure-contracts: 0x16958c -->

## Observed contract

The `%s %s %s` format at `0x1192c1c`, the two 11-entry name/value tables at `0x11a2340` and `0x11a22e0` and the `_strnicmp` import at `0x1133904` fix this body as a blend-mode pair reader: table names (`zero`, `one`, `srccolor`, `invsrccolor`, `srcalpha`, `invsrcalpha`, `dstcolor`, `invdstcolor`, `dstalpha`, `invdstalpha`, `srcalphasat`) carry values enum<<16 in the first table and enum<<20 in the second, and the result packs both into one word.

This page's verified surface is the two-name blend-mode parse into a packed pair behaviour measured over the full body: the decoded instructions, the recorded call edges, the data references listed below and the retained census. Anything not visible in those artefacts is an unknown, not an assumption.

Outbound direct calls (3 sites):

| site | target | inventory name |
|---|---|---|
| `0x1695a7` | `0x16979a` | `FUN_00f4979a` |
| `0x1695dd` | `0xd980` | `FUN_00ded980` |
| `0x16968b` | `0x72e4c` | `__security_check_cookie` |

Inbound call sites: 2.

| calling row | inventory name |
|---|---|
| `0x182e74` | `FUN_00f62e0f` |
| `0x22c710` | `FUN_0100c67f` |

## Call evidence

| measurement | value |
|---|---|
| decoded instructions | 85 of 262 bytes |
| direct call sites | 3 |
| indirect call sites (through IAT) | 2 |
| conditional branches | 7 |
| unconditional jumps | 3 |
| returns | 1 |
| inbound call sites | 2 |

Data references into `.rdata` and `.data`:

- `0x123c034` (.data)
- `0xf4979a` (.text)
- `0xf4967a` (.text)
- `0xf49676` (.text)
- `0x1192c1c` (.rdata)
- `0xded980` (.text)
- `0x11a2340` (.rdata)
- `0x1133904` (.rdata)
- `0xf4962d` (.text)
- `0xf495ff` (.text)
- `0xf4963a` (.text)
- `0x11a2344` (.rdata)
- `0xf00000` (.text)
- `0x11a22e0` (.rdata)
- `0xf49665` (.text)
- `0xf49640` (.text)
- `0xf4966c` (.text)
- `0x11a22e4` (.rdata)
- `0xf49685` (.text)
- `0xf49683` (.text)
- `0xe52e4c` (.text)

## Acceptance

The per-RVA result in [T-128 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t128.json) binds this page, the capture, the exact body and an independent instruction-level review. `python tools/check_t128.py` reproduces the byte, decode and call checks; a structural PASS is not a semantic acceptance. All twelve pages share one boundary gate run at the batch boundary.

## Limits and unknowns

The third `%s` token is parsed into a stack buffer and never read; what the ODF text in that position carries is not established here. The name table ordering matches the D3D blend-mode enum, but a mapping to any render-state API is not established by these bytes.

No page in this family counts a GPU candidate as accepted semantics; every claim above is static instruction-level evidence, and no runtime observation supports any statement here.
