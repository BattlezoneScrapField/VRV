# BZ2 fatal report: veneer write, once-guarded abort logging, dialog and TerminateProcess

`FUN_0110d53a`, RVA `0x32d53a`, VA `0x110d53a`: 329 bytes, 82 instructions, all 329 bytes decoded. ECX supplies `this` where the body reads it.

Binary: `public-2.0.185-live.exe`, capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`. Body SHA-256 `e8dd6cc630f9994ce5bf4b30f2903fc500f4d0b79f4f7a1ea99ccd71cc6d7663`.

Evidence: [retained disassembly](../../../../_BZ_REA/evidence/deep/coverage/capture-disassembly-0x32d53a.txt), [census and callers](../../../../_BZ_REA/evidence/deep/coverage/scout-t126-0x32d53a.json), [T-126 support record](../../../../_BZ_REA/evidence/deep/coverage/t126-support-readings.json), [PE import and string readings](../../../../_BZ_REA/evidence/deep/coverage/t126-import-strings.txt).

<!-- procedure-contracts: 0x32d53a -->

## Observed contract

The `abort() requested from '%s':%d` and `End of line...` veneers, the one-shot byte at `0xb6d906c`, the `BZ2 Error` dialog and the `TerminateProcess`/`GetCurrentProcess` pairing fix this body as the campaign's fatal report sink; it does not itself decide which call sites are reachable.

This page's verified surface is the fatal error report and abort sink behaviour measured over the full body: the decoded instructions, the recorded call edges, the data references listed below and the retained census. Anything not visible in those artefacts is an unknown, not an assumption.

Outbound direct calls (11 sites):

| site | target | inventory name |
|---|---|---|
| `0x32d541` | `0x73a29` | `__EH_prolog3_GS` |
| `0x32d557` | `0x32d518` | `FUN_0110d518` |
| `0x32d598` | `0x32d6a8` | `FUN_0110d6a8` |
| `0x32d5b8` | `0x3320f2` | `FUN_011120f2` |
| `0x32d5cb` | `0x1562a` | `FUN_00df562a` |
| `0x32d5e5` | `0x29183c` | `FUN_0107183c` |
| `0x32d61f` | `0x32d6a8` | `FUN_0110d6a8` |
| `0x32d646` | `0x2d6a20` | `FUN_010b6a20` |
| `0x32d65f` | `0x32d435` | `FUN_0110d435` |
| `0x32d678` | `0x29180c` | `FUN_0107180c` |
| `0x32d67d` | `0x739d3` | `FUN_00e539d3` |

Inbound call sites: 359.

| calling row | inventory name |
|---|---|
| `0x1b133` | `FUN_00dfb088` |
| `0x1b207` | `FUN_00dfb088` |
| `0x1b26b` | `FUN_00dfb088` |
| `0x1b346` | `FUN_00dfb088` |
| `0x1b425` | `FUN_00dfb088` |
| `0x1b49f` | `FUN_00dfb088` |
| `0x1b5b9` | `FUN_00dfb088` |
| `0x1b614` | `FUN_00dfb088` |
| `0x1b6be` | `FUN_00dfb088` |
| `0x1b726` | `FUN_00dfb088` |

…349 more inbound call sites are recorded in the census.

## Call evidence

| measurement | value |
|---|---|
| decoded instructions | 82 of 329 bytes |
| direct call sites | 11 |
| indirect call sites (through IAT) | 5 |
| conditional branches | 5 |
| unconditional jumps | 0 |
| returns | 1 |
| inbound call sites | 359 |

Data references into `.rdata` and `.data`:

- `0x11fbd1c` (.rdata)
- `0x11be4b4` (.rdata)
- `0x11fbba4` (.rdata)
- `0x11331c4` (.rdata)
- `0x11fbd3c` (.rdata)
- `0x11334c0` (.rdata)
- `0x113318c` (.rdata)
- `0x11fbc98` (.rdata)
- `0x11fbca8` (.rdata)
- `0x113316c` (.rdata)
- `0x11331dc` (.rdata)

## Acceptance

The per-RVA result in [T-126 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t126.json) binds this page, the capture, the exact body and an independent instruction-level review. `python tools/check_t126.py` reproduces the byte, decode and call checks; a structural PASS is not a semantic acceptance. All twelve pages share one boundary gate run at the batch boundary.

## Limits and unknowns

Which call sites decide to abort, the meaning of the globals at `0x12a8e1c` and `0x13dc264`, and the exact `MessageBoxW` flag decode are not established here.

No page in this family counts a GPU candidate as accepted semantics; every claim above is static instruction-level evidence, and no runtime observation supports any statement here.
