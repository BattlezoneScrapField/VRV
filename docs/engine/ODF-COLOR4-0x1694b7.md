# ODF four-float color accessor: parse %f %f %f %f and rescale 0-255 text into 0-1 floats

`FUN_00f494b7`, RVA `0x1694b7`, VA `0xf494b7`: 213 bytes, 78 instructions, all 213 bytes decoded. ECX supplies `this` where the body reads it.

Binary: `public-2.0.185-live.exe`, capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`. Body SHA-256 `796214d6ffaeb59899467165a064a38bf1e6fd0d2ae674c7fc1036c17e834938`.

This page is one of the twelve ODF parameter-database accessors documented as T-128. Every member starts with the same two-key lookup through `FUN_00f4979a` (`0x16979a`, documented in [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) and [FUN3D-PARAMETERDB.md](FUN3D-PARAMETERDB.md)): on a hit the body parses or resolves the stored text and returns al=1, on a miss it stores the caller's default in the out slot and returns al=0. The accessor-shape precedent is [AUDIO-SETTINGS-0xef650.md](AUDIO-SETTINGS-0xef650.md).

Evidence: [retained disassembly](../../../../_BZ_REA/evidence/deep/coverage/capture-disassembly-0x1694b7.txt), [census and callers](../../../../_BZ_REA/evidence/deep/coverage/scout-t128-0x1694b7.json), [format strings, flag tables, IAT names and float constants](../../../../_BZ_REA/evidence/deep/coverage/t128-import-strings.txt).

<!-- procedure-contracts: 0x1694b7 -->

## Observed contract

The `%f %f %f %f` format at `0x11a1ec4`, the scalar 255.0 at `0x11fd688` applied to the defaults and the four-lane 1/255 vector at `0x11fddd0` applied to the parsed quad fix this body as an ODF color reader: the parameter text is 0-255 per component and the stored result is 0-1, while a miss stores the caller's 0-1 default untouched.

This page's verified surface is the four-component float color parse with a 255 rescale behaviour measured over the full body: the decoded instructions, the recorded call edges, the data references listed below and the retained census. Anything not visible in those artefacts is an unknown, not an assumption.

Outbound direct calls (3 sites):

| site | target | inventory name |
|---|---|---|
| `0x1694d1` | `0x16979a` | `FUN_00f4979a` |
| `0x169547` | `0xd980` | `FUN_00ded980` |
| `0x169585` | `0x72e4c` | `__security_check_cookie` |

Inbound call sites: 10.

| calling row | inventory name |
|---|---|
| `0x200f96` | `FUN_00fe0e30` |
| `0x200fc4` | `FUN_00fe0e30` |
| `0x200ff8` | `FUN_00fe0e30` |
| `0x22c73a` | `FUN_0100c67f` |
| `0x22c768` | `FUN_0100c67f` |
| `0x2378d5` | `FUN_010177fd` |
| `0x237900` | `FUN_010177fd` |
| `0x26c2b8` | `FUN_0104bf7a` |
| `0x26c2e4` | `FUN_0104bf7a` |
| `0x26c34a` | `FUN_0104bf7a` |

## Call evidence

| measurement | value |
|---|---|
| decoded instructions | 78 of 213 bytes |
| direct call sites | 3 |
| indirect call sites (through IAT) | 0 |
| conditional branches | 3 |
| unconditional jumps | 1 |
| returns | 1 |
| inbound call sites | 10 |

Data references into `.rdata` and `.data`:

- `0x123c034` (.data)
- `0xf4979a` (.text)
- `0xf4956e` (.text)
- `0xf4956a` (.text)
- `0x11fd688` (.rdata)
- `0x11a1ec4` (.rdata)
- `0xded980` (.text)
- `0x11fddd0` (.rdata)
- `0xf4957d` (.text)
- `0xf4957b` (.text)
- `0xe52e4c` (.text)

## Acceptance

The per-RVA result in [T-128 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t128.json) binds this page, the capture, the exact body and an independent instruction-level review. `python tools/check_t128.py` reproduces the byte, decode and call checks; a structural PASS is not a semantic acceptance. All twelve pages share one boundary gate run at the batch boundary.

## Limits and unknowns

The ODF keys that reach this accessor, and how callers consume the 0-1 quad, are not established by these bytes. The `sscanf_s` return value is ignored: a partial parse keeps the scaled default in the unparsed lanes, and out-of-range text is clamped by nothing except the 1/255 multiplication.

No page in this family counts a GPU candidate as accepted semantics; every claim above is static instruction-level evidence, and no runtime observation supports any statement here.
