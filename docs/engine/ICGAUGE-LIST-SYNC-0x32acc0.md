# Log-family list refresh at `0x32acc0`

`FUN_0110acc0`, RVA `0x32acc0`, VA `0x0110acc0`: 479 bytes, 132 instructions. ECX supplies an object; no `[ebp+8]` is read; terminal `ret` without stack cleanup, so the convention is `this`-only.

Binary: `public-2.0.185-live.exe`, capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`. Body SHA-256 `6378752233f99f936eabfe2d798270e53fc6051e960dccad8447cdc264ad12f0`.

Evidence: [retained disassembly](../../../../_BZ_REA/evidence/deep/coverage/capture-disassembly-0x32acc0.txt), [census and callers](../../../../_BZ_REA/evidence/deep/coverage/scout-t124-0x32acc0.json), [shared support record](../../../../_BZ_REA/evidence/deep/coverage/support-t124.json).

<!-- procedure-contracts: 0x32acc0 -->

## Observed contract

`0x110acc0` pushes `4` and the functionlet address `0x112e0c7` (a `.text` code address passed to `__EH_prolog3` in `eax`) and calls `0xe539f5`, then keeps the object in `edi` and frees a previous node: when `[edi+0x2d4]` is non-null, `0x110acda..0x110acec` calls `free` (`0xe52ea4`) with the node's first dword, then `FUN_00e52e8d` with size `0xc`, and stores `0` at `[edi+0x2d4]`.

The middle part installs or advances a list head stored at `[edi+0x2cc]`/`[edi+0x2d0]`, reading a payload pointer from `[eax]` and selecting a path at `0x110ad2d` that allocates `0xc` bytes with `operator new` (`0xe52e5d`) and constructs the node through `0xe3a551`. The new node's class tag at `[eax+8]` is dispatched: `0` takes `0x110ae16`, `1` takes `0x110ae01`, `2` takes `0x110adc7` and `3` takes `0x110ad7f`; the other three cases call the three-argument shape of `0x10f9dfa` (each site pushes `0`, `[eax+4]` and `[eax]`, matching the callee's `ret 0xc`) and compute `[edi+0x2d8]`/`[edi+0x2dc]`/`[edi+0x2e0]` from `[edi+0xd0]`, `[edi+0xd8]`, `[edi+0xd4]`, `[edi+0xdc]` divided with the `cdq/neg/sar 1` pattern (rounding halving). The loop advances the head at `0x110ae5a` and leaves the count `[edi+0x2d0]` incremented. Any tag that is not `0..3` falls to `0x110ae73`, which pushes `7` at `0x110ae73`, the build timestamp `0x1190d44` at `0x110ae75`, the line id `0x176` at `0x110ae7a` and the source literal `0x11fb958` (`e:\bigboat\bz2\source\core\interface\icticker.cpp`) at `0x110ae7f` before calling the `0x32f78a`/`0x32f7af` report pair at `0x110ae84`/`0x110ae9a`; no `log.cpp` string appears in this body.

The supported reading is "refresh a logarithmic list of samples, dispatching per sample tag and keeping min/max or sum-style aggregates at `+0x2d8`". The constant `0x112e0c7` and the rounding semantics are inferred.

## Call evidence

Thirteen direct call sites: `0xe539f5`, `0xe52ea4` (`free`), `0xe52e8d`, `0xe52e5d` (`operator new`), `0xe3a551`, three sites to `0x10f9dfa`, two sites to `0xe0319b`, the SEH tail `0xe539be`, and the report pair. Eleven conditional branches, one terminal `ret`. Two decoded inbound sites: `FUN_0110afec` at `0x32b1f4` and `FUN_0110b2fb` at `0x32b325`, per the census.

## Acceptance

The per-RVA result in [T-124 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t124.json) binds this page, the capture, the exact body and an independent instruction-level review. `python tools/check_t124.py` reproduces the byte, decode and call checks; those structural checks alone do not prove semantics. All twelve pages share one `research_batch.py --full` boundary gate.

## Limits and unknowns

The meaning of the immediate at `0x112e0c7` (a `.text` code address handed to `__EH_prolog3` in `eax`, whose own functionlet body is outside this one), the `4` pushed first, the exact list shape (singly linked with a tail? two-headed?) and the meaning of the aggregates are not established from this body. `0xe539f5`/`0xe539be` are the frame helpers; only their call shape is observed. No runtime observation or GPU candidate supports these claims.
