# Deque-style pointer-map growth at `0x11496`

`FUN_00df1496`, RVA `0x11496`, VA `0x00df1496`: 294 bytes, 115 instructions. `ECX` supplies the object. Normal return is `ret 4`; the one stack argument is not read.

Binary: `public-2.0.185-live.exe`, capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`. Body SHA-256 `1b86b35d245f0007817aa350123b2a7fa46044c76a2420222419fa32ff33c664`.

Evidence: [disassembly](../../../../_BZ_REA/evidence/deep/coverage/capture-disassembly-0x11496.txt), [census](../../../../_BZ_REA/evidence/deep/coverage/scout-t120-0x11496.json), [captured imports, caller windows and error helper](../../../../_BZ_REA/evidence/deep/coverage/support-t120.json).

<!-- procedure-contracts: 0x11496 -->

## Observed contract

Let `M = [object+8]` (old map slots), `H = [object+0xc]` (offset) and `old = [object+4]`. Start candidate `N` at `M` when nonzero, otherwise one. At `0x114ac..0x114ce`, double until `N-M >= 1` and `N >= 8`. Before doubling, the unsigned comparison `(0x15555555-N) < N` at `0x114c4` branches to `0x115b7`; that block calls `0x115dc`, which pushes `deque<T> too long` into captured `std::_Xlength_error`.

Allocate `4*N` bytes through `0xb0d9` at `0x114e8`; the size calculation selects `0xffffffff` if `N > 0x3fffffff`. Let `D = N-M`. The four indirect copy sites resolve to captured `memmove`, and the direct zero fills resolve to `memset`.

For the valid-map invariant `0 <= H <= M`, the exact slot movement is:

- Always copy `old[H:M]` into `new[H:M]` at `0x11506`.
- If `H <= D`, copy `old[0:H]` into `new[M:M+H]`; zero `new[M+H:N]` and `new[0:H]` (`0x11529`, `0x11540`, `0x1154c`).
- If `H > D`, copy `old[0:D]` into `new[M:N]`, then `old[D:H]` into `new[0:H-D]`; zero `new[H-D:H]` (`0x1155d`, `0x11578`, `0x11588`).

If the old map is non-null, release it with `0xb26e(old, M*4)` at `0x115a3`. Store the new map in `object+4` and add `D` to `object+8`. The offset, live count at `object+0x10`, pointed-to blocks and metadata at `object+0` are not changed by direct stores here. This grows and rearranges the pointer map, not the payload blocks.

## Call evidence

Inbound sites `0x1132e` (`FUN_00df1319`) and `0x11397` (`FUN_00df1381`) pass the old slot count, then use masks of `map_size-1` for circular indexing. The callee nevertheless ignores that stack value. Six direct call sites target four procedures: `0xb0d9`, `memset` at `0x7458d` (three sites), `0xb26e`, and `0x115dc` (called at `0x115b7`). Four indirect sites use the `memmove` import slot at VA `0x011335fc`.

## Acceptance

[T-120 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t120.json) binds the exact body, page and independent branch-by-branch review. `python tools/check_t120.py` reproduces structural checks. The twelve procedures share one full boundary gate; decode completeness alone is not semantic acceptance.

## Limits and unknowns

Deque interpretation is supported by the literal and callers, not recovered C++ source. The concrete template type and map invariants outside those callers are unknown. Invalid counts/offsets are not validated; the arithmetic is 32-bit. The allocator and exception runtime are not reconstructed or executed. No GPU candidate supplies a semantic claim.
