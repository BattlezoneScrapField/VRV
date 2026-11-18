# Square-gauge resync at `0x32baf8`

`FUN_0110baf8`, RVA `0x32baf8`, VA `0x0110baf8`: 119 bytes, 38 instructions. ECX supplies an object, one stack argument, `ret 4`.

Binary: `public-2.0.185-live.exe`, capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`. Body SHA-256 `5b3dd02a9bd6dbbd995ba51a593859752115f2a4fe925278c6995b8913790a85`.

Evidence: [retained disassembly](../../../../_BZ_REA/evidence/deep/coverage/capture-disassembly-0x32baf8.txt), [census and callers](../../../../_BZ_REA/evidence/deep/coverage/scout-t124-0x32baf8.json), [shared support record](../../../../_BZ_REA/evidence/deep/coverage/support-t124.json).

<!-- procedure-contracts: 0x32baf8 -->

## Observed contract

The source literal `e:\bigboat\bz2\source\core\interface\icsquaregauge.cpp` is on the failure path, so this body is a second `icsquaregauge` method. `0x110baff..0x110bb08` forwards the stack argument to the validator `0x10fe68e`; a zero `al` short-circuits to the `xor al,al` / `ret 4` tail. Otherwise `[esi+0x2b8]` is pushed together with `0` into `0x10fe7c8` with `ecx=esi`, and the sub-object's field `[eax+0xc]` must be `2` or `3` at `0x110bb1f..0x110bb29`, else the report pair fires with line id `0x1b3`.

On a valid tag, `0x110bb2b..0x110bb34` calls `0x110ba6d` (139 bytes) and `0x110c410` (44 bytes) with `ecx=esi` and returns `1`. The two calls are frame updates in the same module; this body carries no field arithmetic of its own.

The supported reading is "validate the sub-object, then hand the refresh to two layout methods".

## Call evidence

Seven direct call sites: `0x10fe68e`, `0x10fe7c8`, `0x110ba6d`, `0x110c410`, the report pair `0x32f78a`/`0x32f7af`, and `0xe394d9`. Three conditional branches, one terminal `ret 4`. No decoded inbound site.

## Acceptance

The per-RVA result in [T-124 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t124.json) binds this page, the capture, the exact body and an independent instruction-level review. `python tools/check_t124.py` reproduces the byte, decode and call checks; those structural checks alone do not prove semantics. All twelve pages share one `research_batch.py --full` boundary gate.

## Limits and unknowns

The validator and the two refresh callees' contracts are inferred; field meanings at `+0x2b8` are not established. No runtime observation or GPU candidate supports these claims.
