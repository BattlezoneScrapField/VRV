> Additive structural revision of a historically pinned page (unchanged). No behavioral claim is changed or added; only the exact body digest from the pinned capture is added.
> RVA: `0xe5cd4`
> Historical page: `AIOBJECT-HANDLE-SYNC-0xe5cd4.md`
> Historical page SHA-256: `a5916e8c28d837e566184196efa8e0b2258d104af3706a71520d5174b7e917fb`
> Revision ticket: T-610

# AIOBJECT handle sync at `0xe5cd4`

38 instructions in a 132-byte body (`FUN_00ec5cd4`, RVA `0xe5cd4`, VA `0x00ec5cd4`). Thiscall: `ecx` = `esi` (object). 7 inbound sites: `0xa943b`, `0xaad58`, `0xab029`, `0xac051`, `0xc9d91`, `0xdf6f1`, `0xdf7af`. 5 callee sites (4 unique): `0xaa5bc` (twice), `0xb37d`, `0xaa685`, `0xaa713`.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`.
Body SHA-256: `c222502f8bef18128480b2e690c4255865ca713d87066912c36947a26ad1d3ae`.
Retained disassembly `evidence/deep/coverage/capture-disassembly-0xe5cd4.txt` (38 lines); census `evidence/deep/coverage/scout-T-113-0xe5cd4.json`.

<!-- procedure-contracts: 0xe5cd4 -->

## Contract

**Early clears when target handle missing.** Loads `[esi+0xb4]` (target) and `[esi+0x98]` (handle). If target is null: if handle non-null calls `0xaa5bc(handle, [esi+0x14])` and clears `[esi+0x98]`, returns. If target non-null but `[target+0x2e0]==0`, takes same null-target clear path.

**Stale handle release.** If handle non-null and `0xb37d([handle]) != [esi+0xb4]`: calls `0xaa5bc` to release and clears `[esi+0x98]`.

**Acquire handle.** If `[esi+0x98]` is now null: calls `0xaa685([esi+0xb4])` to acquire, stores in `[esi+0x98]`; if non-null calls `0xaa713(handle, [esi+0x14], esi)`.

## Acceptance

`python tools/research_batch.py --rva 0xe5cd4 --allow-described --full`: the start is an inventory procedure start, the slice re-hashes to the census `body_sha256`, it decodes to 38 instructions with 0 undecoded bytes. 7 inbound sites and 5 callee sites match census.

## What remains unknown

- Handle object layout (`[handle]` deref, `0xb37d` resolution) inferred from usage pattern.
- `0xaa5bc`/`0xaa685`/`0xaa713` are handle release/acquire/attach by call pattern; bodies not examined.
- Field `[esi+0xb4]` is target, `[esi+0x98]` is handle, `[esi+0x14]` is owner/context - naming inferred.
- No GPU candidate contributed to any claim here.
