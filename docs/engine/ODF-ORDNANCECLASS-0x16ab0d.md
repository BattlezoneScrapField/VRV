# ODF OrdnanceClass accessor: resolver, class-identity probes and a misconfiguration error report

`FUN_00f4ab0d`, RVA `0x16ab0d`, VA `0xf4ab0d`: 292 bytes, 102 instructions, all 292 bytes decoded. ECX supplies `this` where the body reads it.

Binary: `public-2.0.185-live.exe`, capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`. Body SHA-256 `0bae31280662d2d168df629e43a5dff65c7b759f841a955c5a363a424c8c6ff4`.

This page is one of the twelve ODF parameter-database accessors documented as T-128. Every member starts with the same two-key lookup through `FUN_00f4979a` (`0x16979a`, documented in [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) and [FUN3D-PARAMETERDB.md](FUN3D-PARAMETERDB.md)): on a hit the body parses or resolves the stored text and returns al=1, on a miss it stores the caller's default in the out slot and returns al=0. The accessor-shape precedent is [AUDIO-SETTINGS-0xef650.md](AUDIO-SETTINGS-0xef650.md).

Evidence: [retained disassembly](../../../../_BZ_REA/evidence/deep/coverage/capture-disassembly-0x16ab0d.txt), [census and callers](../../../../_BZ_REA/evidence/deep/coverage/scout-t128-0x16ab0d.json), [format strings, flag tables, IAT names and float constants](../../../../_BZ_REA/evidence/deep/coverage/t128-import-strings.txt).

<!-- procedure-contracts: 0x16ab0d -->

## Observed contract

The `ERROR: ODF %s, [%s]::%s is supposed to be an OrdnanceClass, but isn't. Please check ODFs` format at `0x11a2250`, the sibling hint ` .. looks like WeaponClass instead` (`0x11a20fc`), the class resolver `0xdfe5d7` and the same `__EH_prolog3_GS` frame fix this body as the OrdnanceClass twin of `0x16a4ca`: same shape, different class and error text.

This page's verified surface is the typed object resolve with class probes and an error report behaviour measured over the full body: the decoded instructions, the recorded call edges, the data references listed below and the retained census. Anything not visible in those artefacts is an unknown, not an assumption.

Outbound direct calls (10 sites):

| site | target | inventory name |
|---|---|---|
| `0x16ab14` | `0x73a29` | `__EH_prolog3_GS` |
| `0x16ab27` | `0x16979a` | `FUN_00f4979a` |
| `0x16ab46` | `0x1e5d7` | `FUN_00dfe5d7` |
| `0x16aba1` | `0x16a22a` | `FUN_00f4a22a` |
| `0x16abd1` | `0x217b9b` | `FUN_00ff7b9b` |
| `0x16abfd` | `0x217b9b` | `FUN_00ff7b9b` |
| `0x16ac07` | `0x120ed` | `FUN_00df20ed` |
| `0x16ac0f` | `0x120ed` | `FUN_00df20ed` |
| `0x16ac17` | `0x120ed` | `FUN_00df20ed` |
| `0x16ac2b` | `0x739d3` | `FUN_00e539d3` |

Inbound call sites: 9.

| calling row | inventory name |
|---|---|
| `0xcc493` | `FUN_00eac425` |
| `0x1f7fcd` | `FUN_00fd7c8f` |
| `0x2026e5` | `FUN_00fe2691` |
| `0x204dad` | `FUN_00fe4d32` |
| `0x23c3b2` | `FUN_0101c35b` |
| `0x23d6fe` | `FUN_0101d66f` |
| `0x243aa9` | `FUN_01023950` |
| `0x244bb1` | `FUN_01024b3e` |
| `0x24809d` | `FUN_01028049` |

## Call evidence

| measurement | value |
|---|---|
| decoded instructions | 102 of 292 bytes |
| direct call sites | 10 |
| indirect call sites (through IAT) | 0 |
| conditional branches | 7 |
| unconditional jumps | 2 |
| returns | 1 |
| inbound call sites | 9 |

Data references into `.rdata` and `.data`:

- `0x1122449` (.text)
- `0xe53a29` (.text)
- `0xf4979a` (.text)
- `0xf4ac20` (.text)
- `0xf4ac1c` (.text)
- `0xdfe5d7` (.text)
- `0xf4a22a` (.text)
- `0x11a2250` (.rdata)
- `0xff7b9b` (.text)
- `0xf4abeb` (.text)
- `0x11a20fc` (.rdata)
- `0xf4abfb` (.text)
- `0xf4ac04` (.text)
- `0x11a2218` (.rdata)
- `0xdf20ed` (.text)
- `0xf4ac2b` (.text)
- `0xf4ac29` (.text)
- `0xe539d3` (.text)

## Acceptance

The per-RVA result in [T-128 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t128.json) binds this page, the capture, the exact body and an independent instruction-level review. `python tools/check_t128.py` reproduces the byte, decode and call checks; a structural PASS is not a semantic acceptance. All twelve pages share one boundary gate run at the batch boundary.

## Limits and unknowns

The same virtual-name unknowns as `0x16a4ca` apply to the mirrored probes here. The resolver `0xdfe5d7`'s full contract is out of this batch. After a hit this body always returns al=1, even when the report fires.

No page in this family counts a GPU candidate as accepted semantics; every claim above is static instruction-level evidence, and no runtime observation supports any statement here.
