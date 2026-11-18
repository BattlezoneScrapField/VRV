# Allocation entry with new-handler retry at `0x72e5d`

`FUN_00e52e5d`, RVA `0x72e5d`, VA `0x00e52e5d`: the inventory row is 76 bytes and 30 instructions. The entry's reachable code is the first 48 bytes and 18 instructions, ending at the jump at `0x72e88`; the remaining row bytes hold adjacent code, listed below.

Binary: `public-2.0.185-live.exe`, capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`. Body SHA-256 `9c692c8a91f637c5df8a8af3ff0a69124aeb511c90e1f5e529b104f50265ac07`.

Evidence: [retained disassembly](../../../../_BZ_REA/evidence/deep/coverage/capture-disassembly-0x72e5d.txt), [census and callers](../../../../_BZ_REA/evidence/deep/coverage/scout-t123-0x72e5d.json), [shared support record](../../../../_BZ_REA/evidence/deep/coverage/support-t123.json).

<!-- procedure-contracts: 0x72e5d -->

## Observed contract

`0x72e60` jumps to the first allocation attempt. `0x72e6f..0x72e7a` pushes the single stack argument and calls the `malloc` thunk `0x745b7`; a non-null result returns immediately at `0x72e7c`. On null it falls to `0x72e62..0x72e6d`, which calls the `_callnewh` thunk `0x745db` with the same size; a non-zero handler result retries the allocation.

When the handler also fails, `0x72e7e..0x72e88` compares the size with `-1` and leaves through one of two jumps. The size-is-`-1` branch targets VA `0x00e54157` (RVA `0x74157`), which is not an inventory row. The non-`-1` branch targets VA `0x00e5413a` (RVA `0x7413a`), which IS row 3430 of `functions.tsv` (`FUN_00e5413a`, 28 bytes). The supported reading is the CRT-wide `std::operator new(size_t)` replacement: allocate, retry through the registered new-handler, and delegate terminal failure to the runtime's throw paths. The row's trailing bytes decode to the operator-delete wrapper at `0x72e8d` (14 bytes), a 4-byte `push ebp; mov ebp, esp; pop ebp` block at `0x72e9b`, and two 5-byte jumps at `0x72e9f` (to `0x72e5d`) and `0x72ea4` (to `0x73e87`); they are adjacent code, not part of this entry's reachable body.

## Call evidence

Three decoded call sites inside the 76-byte row: `0x72e65` to `0x745db` and `0x72e72` to `0x745b7` belong to this entry; `0x72e93` to `0x73e87` belongs to the adjacent wrapper. Six hundred twenty-two decoded inbound sites make this the most-referenced allocation entry in the census, including `FUN_00de8f70` and `FUN_00de9100`.

## Acceptance

The per-RVA result in [T-123 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t123.json) binds the pre-correction bytes of this page, the capture, the exact body and an independent instruction-level review; after this page was corrected, an independent re-review verified every decode-level claim against the live capture. `python tools/check_t123.py` reproduces the byte, decode, import and call checks; those structural checks alone do not prove semantics. All ten pages share one `research_batch.py --full` boundary gate.

## Limits and unknowns

Only the `0x74157` failure target lies outside every inventory row, so whether it raises `std::bad_alloc`, invokes the invalid-parameter handler or terminates is not established; the reaching of the inventoried `FUN_00e5413a` row is shown, but its body's semantic role is not decoded on this page. The handler's registration state, the allocator behind the `malloc` import slot and overcommit behaviour are runtime facts this capture cannot show. Row spans that include adjacent code must not be read as single functions. No runtime observation or GPU candidate supports these claims.
