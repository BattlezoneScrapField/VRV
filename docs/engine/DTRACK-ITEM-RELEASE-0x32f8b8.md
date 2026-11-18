# Tracker item release at `0x32f8b8`

`FUN_0110f8b8`, RVA `0x32f8b8`, VA `0x0110f8b8`: 131 bytes, 44 instructions. ECX supplies the receiver (the object that owns the counter at `+0x6c`); one stack argument supplies a small descriptor whose `+0` is an identity and whose `+4` is a link pointer; `ret 4`.

Binary: `public-2.0.185-live.exe`, capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`. Body SHA-256 `ab810dfcbe8d3c2f193e349eda837be4b298e60c0241410916fd4483710ae5fe`.

Evidence: [retained disassembly](../../../../_BZ_REA/evidence/deep/coverage/capture-disassembly-0x32f8b8.txt), [census and callers](../../../../_BZ_REA/evidence/deep/coverage/scout-t124-0x32f8b8.json), [shared support record](../../../../_BZ_REA/evidence/deep/coverage/support-t124.json).

<!-- procedure-contracts: 0x32f8b8 -->

## Observed contract

The file literal `e:\bigboat\bz2\source\core\system\dtrack.cpp` at `0x11fc1f4` marks this body as a tracker member. `0x110f8c2..0x110f8c7` loads the link pointer at `[esi+4]`; when it is null the routine reports the line id `0x163` (format `Invalid destruction : Item is NOT setup! (Tracker %s)`) with the receiver `edi` as the string argument. When the link is set, `0x110f8c9..0x110f8cd` compares the link's own first dword with the descriptor's `+0`; a mismatch takes `0x110f910`, reporting line id `0x169` (`Invalid destruction : Different Id (Tracker %s, %d, %d)`) with the descriptor's id, the link's id and the receiver.

On agreement, `0x110f8cf..0x110f8e3` zeroes the link's first dword, calls `0x110fd36` (44-byte helper) with `ecx=receiver` and the link as its argument, then zeroes the descriptor's `+0` and `+4` and decrements `[edi+0x6c]` before `ret 4`.

The supported reading is a checked release: a never-linked item is refused, an item whose link carries a different identity is refused, and only a matching pair is unlinked with the receiver's item count at `+0x6c` dropped.

## Call evidence

Five direct call sites: `0x110fd36` at `0x110f8d7`, plus the report pair `0x32f78a`/`0x32f7af` at `0x110f8fd`/`0x110f90b` and `0x110f921`/`0x110f936`. Two conditional branches (`0x110f8c5`, `0x110f8cd`), one terminal `ret 4`. Five decoded inbound sites.

## Acceptance

The per-RVA result in [T-124 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t124.json) binds this page, the capture, the exact body and an independent instruction-level review. `python tools/check_t124.py` reproduces the byte, decode and call checks; those structural checks alone do not prove semantics. All twelve pages share one `research_batch.py --full` boundary gate.

## Limits and unknowns

What the compared dword identifies (vtable pointer, type id or owner key), the layout around the receiver's `+0x6c`, and the unlinking side effects in `0x110fd36` are inferred. No runtime observation or GPU candidate supports these claims.
