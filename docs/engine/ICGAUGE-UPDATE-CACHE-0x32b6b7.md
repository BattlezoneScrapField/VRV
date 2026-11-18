# ICGauge update-cache at `0x32b6b7`

`FUN_0110b6b7`, RVA `0x32b6b7`, VA `0x0110b6b7`: 160 bytes, 46 instructions. ECX supplies an object, one stack argument, `ret 4`.

Binary: `public-2.0.185-live.exe`, capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`. Body SHA-256 `64713208c806e2beb0c8260f78b3e5acf087038e1cf565ae3048a1b281849fe4`.

Evidence: [retained disassembly](../../../../_BZ_REA/evidence/deep/coverage/capture-disassembly-0x32b6b7.txt), [census and callers](../../../../_BZ_REA/evidence/deep/coverage/scout-t124-0x32b6b7.json), [shared support record](../../../../_BZ_REA/evidence/deep/coverage/support-t124.json).

<!-- procedure-contracts: 0x32b6b7 -->

## Observed contract

The source literal `e:\bigboat\bz2\source\core\interface\icgauge.cpp` identifies this body as a method of the `icgauge` translation unit. The stack argument is forwarded to the validator `0x10fe68e` at `0x110b6c0`; on a zero `al` the routine jumps straight to the `xor al,al` / `ret 4` tail at `0x110b725`.

On a non-zero `al`, `0x110b6c9..0x110b6d3` loads `[esi+0x2b8]`, pushes `0` and that pointer as the second argument to `0x10fe7c8` with `ecx=esi`. `0x110b6d8..0x110b6e8` reads `[eax+0xc]` and requires it to be `2` or `3`; any other value falls to the report path `0x110b72c` (`push 7` then the line id `0xb6`). `0x110b6ea..0x110b70f` selects one of two field pairs depending on `[esi+0x2bc]`: when it equals 1 the differences `[esi+0xd8]-[esi+0xd0]` / `[esi+0xdc]-[esi+0xd4]` are used, otherwise the same pairs in `.dc/.d4` order; the first difference is stored at `[esi+0x2e4]` and the second is recomputed after the call of `0x110b62c` and `0x110b95f`, and the routine returns `1`.

The supported reading is "recompute a cached gauge field from a validated sub-object, choosing between two coordinate conventions when a mode flag is set". The `.d0/.d8` versus `.d4/.dc` pair meanings are not established.

## Call evidence

Seven direct call sites: `0x10fe68e`, `0x10fe7c8`, `0x110b62c`, `0x110b95f`, the report pair `0x32f78a`/`0x32f7af` and `0xe394d9` (an exact 15-byte inventory row, `FUN_00e394d9`). Four conditional branches, one terminal `ret 4`. No decoded inbound site.

## Acceptance

The per-RVA result in [T-124 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t124.json) binds this page, the capture, the exact body and an independent instruction-level review. `python tools/check_t124.py` reproduces the byte, decode and call checks; those structural checks alone do not prove semantics. All twelve pages share one `research_batch.py --full` boundary gate.

## Limits and unknowns

Field meanings at `+0x2b8`, `+0x2bc`, `+0xd0`, `+0xd8`, `+0x2e4` and the helper `0x10fe68e`/`0x10fe7c8` contract are inferred, not established. No runtime observation or GPU candidate supports these claims.
