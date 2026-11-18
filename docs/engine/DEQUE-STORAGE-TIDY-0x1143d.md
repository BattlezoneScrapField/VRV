# Deque-style block and map tidy at `0x1143d`

`FUN_00df143d`, RVA `0x1143d`, VA `0x00df143d`: 89 bytes, 38 instructions. `ECX` supplies the object; plain `ret` consumes no stack arguments.

Binary: `public-2.0.185-live.exe`, capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`. Body SHA-256 `cd695d0e10cfa5815f1a259d91038c3e0fde276e43b9594c31fccc902ab1f15e`.

Evidence: [disassembly](../../../../_BZ_REA/evidence/deep/coverage/capture-disassembly-0x1143d.txt), [census and callers](../../../../_BZ_REA/evidence/deep/coverage/scout-t120-0x1143d.json), [shared helpers](../../../../_BZ_REA/evidence/deep/coverage/support-t120.json).

<!-- procedure-contracts: 0x1143d -->

## Observed contract

At `0x11440..0x11453`, decrement `object+0x10` repeatedly until zero. The transition from one to zero clears `object+0xc`. If the count was zero on entry, that store is skipped: the offset is not unconditionally reset. No per-element destructor or callback runs in this decrement loop.

Treat `object+4` as a pointer map and `object+8` as its slot count. Iterate backwards over all slots; non-null pointers are passed to `0xb26e(block, 0xc)` at `0x1146a`. If the map itself is non-null, call `0xb26e(map, slot_count*4)` at `0x11485`. Finally clear both `object+8` and `object+4`, even when no storage existed. `object+0` is untouched.

The related [map-growth routine](DEQUE-MAP-GROW-0x11496.md), its circular-indexing callers and literal `deque<T> too long` support a deque-style map interpretation. A 12-byte release does not by itself prove the element type or elements per block.

## Call evidence

Six inbound sites: `0x113f4`, `0xa778b`, `0xaad30`, `0xc3cf5`, `0xc621c`, `0xe6b97`; their containing function names are retained in the census. Both outgoing direct sites (`0x1146a`, `0x11485`) target `0xb26e`. [The wrapper at `0x113f1`](DEQUE-METADATA-RELEASE-0x113f1.md) separately releases the first-field metadata block.

## Acceptance

[T-120 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t120.json) retains the independent per-RVA review, page hash and body identity. `python tools/check_t120.py` rechecks bytes, full decoding and call evidence. Structural checks and the one batch boundary gate are not substitutes for semantic review.

## Limits and unknowns

Count, offset and map invariants are caller preconditions; there is no corruption check. A nonzero count causes a linear decrement loop, not a single assignment. Exact source type, exception guarantees and runtime behavior remain unknown. No GPU candidate was accepted as semantics.
