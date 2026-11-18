# Circular list clear with retained sentinel at `0xefde`

`FUN_00deefde`, RVA `0xefde`, VA `0x00deefde`: 44 bytes, 23 instructions. `ECX` supplies the object; plain `ret` consumes no stack arguments.

Binary: `public-2.0.185-live.exe`, capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`. Body SHA-256 `9ac10900b55a88eeacb04746b3ef9636ed19ff47a58a25db2fbb888ba62d389e`.

Evidence: [retained disassembly](../../../../_BZ_REA/evidence/deep/coverage/capture-disassembly-0xefde.txt), [census and callers](../../../../_BZ_REA/evidence/deep/coverage/scout-t120-0xefde.json), [shared helper evidence](../../../../_BZ_REA/evidence/deep/coverage/support-t120.json).

<!-- procedure-contracts: 0xefde -->

## Observed contract

The routine saves the first node from the sentinel at `[object]`. At `0xefe5..0xefec`, it self-links sentinel fields `+0` and `+4`, then clears `object+4` (inferred count). It follows each saved `[node]` pointer until reaching the sentinel, calling `0xb26e(node, 0xc)` at `0xeffa` for every non-sentinel node.

The sentinel is neither released nor nulled. `object+0` remains unchanged, and an empty list makes no release call. There is no final store after the loop. This differs from [the 24-byte-node teardown](LIST-CLEAR-0xefa4.md), which releases its sentinel too. [The wrapper at `0xf052`](LIST-DESCRIPTOR-RELEASE-0xf052.md) performs the separate 12-byte sentinel release.

A circular list clear is the supported interpretation. The two self-links suggest a doubly linked sentinel; payload and backward node links are not read. `0xc` is a deallocation-size argument, not an observed traversal stride.

## Call evidence

Four decoded inbound sites: `0xf055` (`FUN_00def052`), `0xbff3b` (`FUN_00e9feff`), `0x118cb8` (`FUN_00ef8a0c`) and `0x24b05d` (`FUN_0102b010`). One direct call site: `0xeffa` to `0xb26e`.

## Acceptance

The per-RVA result in [T-120 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t120.json) binds this page, capture/body hashes and independent instruction-level review. `python tools/check_t120.py` reproduces structural checks; semantic review is separate. The one shared twelve-procedure boundary gate is retained separately from this semantic record.

## Limits and unknowns

The concrete class, payload fields and allocator implementation remain unknown. The routine assumes a valid sentinel and terminating chain, with no null/corruption checks. No payload destructor is called. Static incoming-call counts exclude unresolved indirect dispatch. No runtime or GPU semantic evidence is claimed.
