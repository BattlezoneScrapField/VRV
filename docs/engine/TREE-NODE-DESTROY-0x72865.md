# Tree node teardown at `0x72865`

`FUN_00e52865`, RVA `0x72865`, VA `0x00e52865`: 80 bytes, 34 instructions. The node arrives as a stack argument (`ret 4`); `ECX` supplies the container context and is preserved in `edi`.

Binary: `public-2.0.185-live.exe`, capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`. Body SHA-256 `6ae587abebc4d7c7400db130a0ece42120a78995bb0764c6836ed8e2e4ef3b79`.

Evidence: [retained disassembly](../../../../_BZ_REA/evidence/deep/coverage/capture-disassembly-0x72865.txt), [census and callers](../../../../_BZ_REA/evidence/deep/coverage/scout-t123-0x72865.json), [shared support record](../../../../_BZ_REA/evidence/deep/coverage/support-t123.json).

<!-- procedure-contracts: 0x72865 -->

## Observed contract

The body walks the node's two child fields. `0x7286f..0x72878` tests `node+8` and, when non-null, recurses with that child while `ECX` still holds the container. `0x7287d..0x72888` tests `node+0xc` and recurses, setting `ECX` to the container explicitly. Both recursion sites are post-order: the current node is released only after both subtrees return.

`0x7288d..0x7289e` loads the payload pointer `node+4` into `edi`. When non-null it calls `0x120ed` with `ECX` set to that payload, then frees the payload with size `0x2c`. `0x728a5..0x728a8` then frees the node itself with size `0x14` and returns. `node+0` is not read.

`0x120ed` is the small-string storage release and reset documented under T-120: it frees only when the capacity-like field at `+0x14` is at least `0x10`, then resets the size and capacity fields. The supported reading is a recursive binary-tree node teardown for a 0x14-byte node whose `+4` payload begins with a small-string object, with `0x2c` and `0x14` as deallocation sizes.

## Call evidence

Five direct call sites: two self-recursive (`0x72878`, `0x72888`), the payload reset `0x72896` to `0x120ed`, and two release calls `0x7289e` and `0x728a8` to `0x72e8d`. Three decoded inbound sites: `0x72857` in `FUN_00e5284d` and the two recursive sites.

## Acceptance

The per-RVA result in [T-123 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t123.json) binds this page, the capture, the exact body and an independent instruction-level review. `python tools/check_t123.py` reproduces the byte, decode, import and call checks; those structural checks alone do not prove semantics. All ten pages share one `research_batch.py --full` boundary gate.

## Limits and unknowns

No cycle, depth or sharing check exists: a cyclic or DAG-shaped structure would recurse without bound or free a shared payload twice. The payload is released unconditionally through `0x120ed`, which itself only frees above the small-string threshold; the rest of the 0x2c payload is not cleared. `node+0` and the concrete container type are not recovered. No runtime observation or GPU candidate supports these claims.
