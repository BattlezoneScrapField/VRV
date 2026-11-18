# Circular list teardown at `0xefa4`

`FUN_00deefa4`, RVA `0xefa4`, VA `0x00deefa4`: 58 bytes, 30 instructions. `ECX` supplies the object; plain `ret` consumes no stack arguments.

Binary: `public-2.0.185-live.exe`, capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`. Body SHA-256 `4f1cafef9cc60cb3bc9713cd97b0c7e3f96db86af041cade1e14eaf2ded70312`.

Evidence: [retained disassembly](../../../../_BZ_REA/evidence/deep/coverage/capture-disassembly-0xefa4.txt), [census and callers](../../../../_BZ_REA/evidence/deep/coverage/scout-t120-0xefa4.json), [shared helper evidence](../../../../_BZ_REA/evidence/deep/coverage/support-t120.json).

<!-- procedure-contracts: 0xefa4 -->

## Observed contract

The pointer at `object+0` names a sentinel; its first field supplies the initial node. At `0xefab..0xefb2`, the routine self-links both sentinel fields `+0` and `+4`, then clears the object field `+4` (inferred count). It retains the original first node for traversal.

Until the current node equals the sentinel, `0xefbd..0xefcf` saves `[node]` as the next pointer and calls the sized release helper `0xb26e(node, 0x18)`. At `0xefd2..0xefd5`, it also releases the sentinel with size `0x18`, including for an empty list. `object+0` is not cleared; it still holds the released sentinel address. The containing object is not directly released.

A circular list teardown is the supported interpretation. Two sentinel links suggest a doubly linked list, but this routine traverses only the forward link. `0x18` is a deallocation-size argument, not pointer-arithmetic stride evidence.

## Call evidence

One decoded inbound site: `0xed35` in `FUN_00deed26`. Two direct call sites, `0xefc2` and `0xefd5`, both target `0xb26e`. Counts describe the retained static census, not runtime reachability.

## Acceptance

The per-RVA result in [T-120 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t120.json) binds this page, the capture, the exact body and an independent instruction-level review. `python tools/check_t120.py` reproduces the byte/decode/call checks; these structural checks alone do not prove semantics. The twelve pages share one `research_batch.py --full` boundary gate, never twelve separate gates.

## Limits and unknowns

The concrete container class, payload fields and allocator implementation are not recovered. A valid non-null sentinel and a terminating forward chain are caller preconditions; neither is checked. No payload destructor is called in the loop. No runtime execution or GPU candidate supports these claims.
