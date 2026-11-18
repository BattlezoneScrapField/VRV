# ODF WeaponClass accessor: resolver, class-identity probes and a misconfiguration error report

`FUN_00f4a4ca`, RVA `0x16a4ca`, VA `0xf4a4ca`: 292 bytes, 102 instructions, all 292 bytes decoded. ECX supplies `this` where the body reads it.

Binary: `public-2.0.185-live.exe`, capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`. Body SHA-256 `d53d256a0b341d287a67da97bf474551910544574b5bdc2d9e3b9308ed93a88b`.

This page is one of the twelve ODF parameter-database accessors documented as T-128. Every member starts with the same two-key lookup through `FUN_00f4979a` (`0x16979a`, documented in [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) and [FUN3D-PARAMETERDB.md](FUN3D-PARAMETERDB.md)): on a hit the body parses or resolves the stored text and returns al=1, on a miss it stores the caller's default in the out slot and returns al=0. The accessor-shape precedent is [AUDIO-SETTINGS-0xef650.md](AUDIO-SETTINGS-0xef650.md).

Evidence: [retained disassembly](../../../../_BZ_REA/evidence/deep/coverage/capture-disassembly-0x16a4ca.txt), [census and callers](../../../../_BZ_REA/evidence/deep/coverage/scout-t128-0x16a4ca.json), [format strings, flag tables, IAT names and float constants](../../../../_BZ_REA/evidence/deep/coverage/t128-import-strings.txt).

<!-- procedure-contracts: 0x16a4ca -->

## Observed contract

The `ERROR: ODF %s, [%s]::%s is supposed to be an WeaponClass, but isn't. Please check ODFs` format at `0x11a21c0`, the sibling hints ` .. looks like OrdnanceClass instead` (`0x11a2120`) and ` .. looks like GameObejctClass instead` (`0x11a2218`), the class resolver `0xdfe55a` and the `__EH_prolog3_GS` frame fix this body as the typed WeaponClass reader that reports a misconfigured ODF instead of silently storing.

This page's verified surface is the typed object resolve with class probes and an error report behaviour measured over the full body: the decoded instructions, the recorded call edges, the data references listed below and the retained census. Anything not visible in those artefacts is an unknown, not an assumption.

Outbound direct calls (10 sites):

| site | target | inventory name |
|---|---|---|
| `0x16a4d1` | `0x73a29` | `__EH_prolog3_GS` |
| `0x16a4e4` | `0x16979a` | `FUN_00f4979a` |
| `0x16a503` | `0x1e55a` | `FUN_00dfe55a` |
| `0x16a55e` | `0x16a22a` | `FUN_00f4a22a` |
| `0x16a58e` | `0x217b9b` | `FUN_00ff7b9b` |
| `0x16a5ba` | `0x217b9b` | `FUN_00ff7b9b` |
| `0x16a5c4` | `0x120ed` | `FUN_00df20ed` |
| `0x16a5cc` | `0x120ed` | `FUN_00df20ed` |
| `0x16a5d4` | `0x120ed` | `FUN_00df20ed` |
| `0x16a5e8` | `0x739d3` | `FUN_00e539d3` |

Inbound call sites: 3.

| calling row | inventory name |
|---|---|
| `0x15a016` | `FUN_00f37a45` |
| `0x191ae4` | `FUN_00f71a92` |
| `0x2052ab` | `FUN_00fe5285` |

## Call evidence

| measurement | value |
|---|---|
| decoded instructions | 102 of 292 bytes |
| direct call sites | 10 |
| indirect call sites (through IAT) | 0 |
| conditional branches | 7 |
| unconditional jumps | 2 |
| returns | 1 |
| inbound call sites | 3 |

Data references into `.rdata` and `.data`:

- `0x11223c4` (.text)
- `0xe53a29` (.text)
- `0xf4979a` (.text)
- `0xf4a5dd` (.text)
- `0xf4a5d9` (.text)
- `0xdfe55a` (.text)
- `0xf4a22a` (.text)
- `0x11a21c0` (.rdata)
- `0xff7b9b` (.text)
- `0xf4a5a8` (.text)
- `0x11a2120` (.rdata)
- `0xf4a5b8` (.text)
- `0xf4a5c1` (.text)
- `0x11a2218` (.rdata)
- `0xdf20ed` (.text)
- `0xf4a5e8` (.text)
- `0xf4a5e6` (.text)
- `0xe539d3` (.text)

## Acceptance

The per-RVA result in [T-128 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t128.json) binds this page, the capture, the exact body and an independent instruction-level review. `python tools/check_t128.py` reproduces the byte, decode and call checks; a structural PASS is not a semantic acceptance. All twelve pages share one boundary gate run at the batch boundary.

## Limits and unknowns

The names of the probed virtuals (`[vtbl+0xc]` on the resolved object, `[vtbl+8]` and `[vtbl+0x10]` on the stored one) are not established: only their boolean return shapes are measured. The resolver `0xdfe55a`'s full contract is out of this batch. After a hit this body always returns al=1, even when the report fires.

No page in this family counts a GPU candidate as accepted semantics; every claim above is static instruction-level evidence, and no runtime observation supports any statement here.
