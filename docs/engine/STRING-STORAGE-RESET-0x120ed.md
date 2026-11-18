# Small-string storage release and reset at `0x120ed`

`FUN_00df20ed`, RVA `0x120ed`, VA `0x00df20ed`: 38 bytes, 16 instructions. `ECX` supplies the object; plain `ret` consumes no stack arguments.

Binary: `public-2.0.185-live.exe`, capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`. Body SHA-256 `4382cb0c5b37851856ceed6e5be3e0f93236bf7362bfc91eb8c5e702bf029b04`.

Evidence: [disassembly](../../../../_BZ_REA/evidence/deep/coverage/capture-disassembly-0x120ed.txt), [complete caller census](../../../../_BZ_REA/evidence/deep/coverage/scout-t120-0x120ed.json), [shared helpers](../../../../_BZ_REA/evidence/deep/coverage/support-t120.json).

<!-- procedure-contracts: 0x120ed -->

## Observed contract

Read the capacity-like field at `object+0x14`. If its unsigned value is at least `0x10`, call `0xb26e([object], capacity+1)` at `0x120fc`. Below that threshold, no storage release occurs.

Both branches then set `object+0x10` to zero, `object+0x14` to `0xf`, and the single byte at `object+0` to zero (`0x12103..0x1210e`). No other bytes are cleared. In particular this is not a full pointer-sized zero store or a secure erase of the previous contents.

The threshold, length/capacity fields, terminator and [related reallocation routine](STRING-REALLOCATE-COPY-0x1215b.md) support a small-string-optimization interpretation: up to 15 bytes use inline storage; larger capacity uses the first field as a heap pointer. This helper resets storage to an empty inline representation without releasing the containing object.

## Call evidence

495 incoming direct sites are retained, including `0x11e06` in `FUN_00df1dfb` and `0x11f97` in `FUN_00df1f78`; the linked census lists all sites, including those without a containing inventory name. There is one outgoing direct site, `0x120fc` to `0xb26e`. High fan-in does not prove complete runtime coverage.

## Acceptance

The per-RVA record in [T-120 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t120.json) binds this page, body and independent review. `python tools/check_t120.py` reproduces the structural checks. The common full boundary gate runs once for twelve procedures.

## Limits and unknowns

The exact C++ source type and any enclosing record fields are not recovered. The capacity field controls heap ownership without a separate pointer check; `capacity+1` uses 32-bit arithmetic. The allocator implementation and runtime behavior are outside this analysis. No GPU candidate contributes accepted semantics.
