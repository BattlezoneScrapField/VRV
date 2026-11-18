# DTrack id allocate: wraps the allocator and reports wrap-around exhaustion

`FUN_0110fb6c`, RVA `0x32fb6c`, VA `0x110fb6c`: 133 bytes, 40 instructions, all 133 bytes decoded. ECX supplies `this` where the body reads it.

Binary: `public-2.0.185-live.exe`, capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`. Body SHA-256 `d8889029c58991a5f04dd514e229a62a2f1e62902fb75cabbbd49510c12f70e3`.

Evidence: [retained disassembly](../../../../_BZ_REA/evidence/deep/coverage/capture-disassembly-0x32fb6c.txt), [census and callers](../../../../_BZ_REA/evidence/deep/coverage/scout-t126-0x32fb6c.json), [T-126 support record](../../../../_BZ_REA/evidence/deep/coverage/t126-support-readings.json), [PE import and string readings](../../../../_BZ_REA/evidence/deep/coverage/t126-import-strings.txt).

<!-- procedure-contracts: 0x32fb6c -->

## Observed contract

The `dtrack.cpp` literal, the wrap report `Id allocator for tracker '%s' has wrapped!` and the call into `FUN_0110fbf1` fix this body as the id-allocation entry of the same tracker.

This page's verified surface is the tracker id allocation behaviour measured over the full body: the decoded instructions, the recorded call edges, the data references listed below and the retained census. Anything not visible in those artefacts is an unknown, not an assumption.

Outbound direct calls (2 sites):

| site | target | inventory name |
|---|---|---|
| `0x32fb73` | `0x32fbf1` | `FUN_0110fbf1` |
| `0x32fbd2` | `0x32d6a8` | `FUN_0110d6a8` |

Inbound call sites: 2.

| calling row | inventory name |
|---|---|
| `0x32f945` | `FUN_0110f93c` |
| `0x33839f` | `FUN_01118393` |

## Call evidence

| measurement | value |
|---|---|
| decoded instructions | 40 of 133 bytes |
| direct call sites | 2 |
| indirect call sites (through IAT) | 0 |
| conditional branches | 3 |
| unconditional jumps | 0 |
| returns | 1 |
| inbound call sites | 2 |

Data references into `.rdata` and `.data`:

- `0x11fc284` (.rdata)
- `0x1191c2c` (.rdata)
- `0x11fc1f4` (.rdata)

## Acceptance

The per-RVA result in [T-126 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t126.json) binds this page, the capture, the exact body and an independent instruction-level review. `python tools/check_t126.py` reproduces the byte, decode and call checks; a structural PASS is not a semantic acceptance. All twelve pages share one boundary gate run at the batch boundary.

## Limits and unknowns

The allocator `FUN_0110fbf1`'s wrap rule and the id space size are not established by these bytes.

No page in this family counts a GPU candidate as accepted semantics; every claim above is static instruction-level evidence, and no runtime observation supports any statement here.
