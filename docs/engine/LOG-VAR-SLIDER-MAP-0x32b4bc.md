# Log-gauge direction update at `0x32b4bc`

`FUN_0110b4bc`, RVA `0x32b4bc`, VA `0x0110b4bc`: 94 bytes, 28 instructions. ECX supplies an object, one stack argument, `ret 4`.

Binary: `public-2.0.185-live.exe`, capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`. Body SHA-256 `a13dcfa3184fd543226ae019d3d4bc8ff49ee5183de2118d9bdac4e171bb0314`.

Evidence: [retained disassembly](../../../../_BZ_REA/evidence/deep/coverage/capture-disassembly-0x32b4bc.txt), [census and callers](../../../../_BZ_REA/evidence/deep/coverage/scout-t124-0x32b4bc.json), [shared support record](../../../../_BZ_REA/evidence/deep/coverage/support-t124.json).

<!-- procedure-contracts: 0x32b4bc -->

## Observed contract

The failure path pushes the source literal `e:\bigboat\bz2\source\core\interface\icgauge.cpp` at `0x11fb9d8`, so this body is a method of the `icgauge` translation unit. `0x110b4bf..0x110b4c7` saves ECX into `esi`, pushes `0`, pushes the stack argument and calls `0x110dd81`; the result is checked at `0x110b4ce..0x110b4d3` against the two constants `0x2942b3cd` and `0xc8f18f06` exactly as `cmp/je/cmp/jne`. Equal to `0x2942b3cd` stores `1` at `[esi+0x2bc]`, equal to `0xc8f18f06` clears it with `and [esi+0x2bc],0`; both paths converge at `0x110b4ef` and return through `ret 4`. Any other returned value falls to `0x110b4f4`, which pushes `7`, the build timestamp `0x1190d44`, the line id `0x152`, the `icgauge.cpp` literal `0x11fb9d8` and the string `0x11fb5a0`, and calls the report pair `0x32f78a`/`0x32f7af`.

The supported reading is "update a stored direction flag from a token returned by a helper, refusing any unrecognised token". Whether the two constants are literal enum values or hashed tokens is not resolved from this body.

## Call evidence

Three direct call sites: `0x110b4c7` to `0x110dd81`, and the report pair `0x110b505`/`0x110b515`. One conditional branch at `0x110b4d3`, one at `0x110b4da`. One decoded inbound site (`FUN_0110b52b` at `0x32b56c`), and this body belongs to a two-argument `__thiscall`-shaped convention: ECX first.

## Acceptance

The per-RVA result in [T-124 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t124.json) binds this page, the capture, the exact body and an independent instruction-level review. `python tools/check_t124.py` reproduces the byte, decode and call checks; those structural checks alone do not prove semantics. All twelve pages share one `research_batch.py --full` boundary gate.

## Limits and unknowns

The semantics of the two accepted return constants, of the field written at `+0x2bc`, and of the helper `0x110dd81` (an exact 59-byte inventory row, `FUN_0110dd81`) are all inferred from instruction shape only. No runtime observation or GPU candidate supports these claims.
