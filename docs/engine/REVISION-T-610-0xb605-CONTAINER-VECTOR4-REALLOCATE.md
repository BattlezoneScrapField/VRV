> Additive structural revision of a historically pinned page (unchanged). No behavioral claim is changed or added; only the exact body digest from the pinned capture is added.
> RVA: `0xb605`
> Historical page: `CONTAINER-VECTOR4-REALLOCATE-0xb605.md`
> Historical page SHA-256: `661fc3ec1653ac313989aefd8ed830c65472352e6d264b5a4ebb82575288659b`
> Revision ticket: T-610

# Four-byte vector-like capacity reallocation at `0xb605`

66 instructions in a 153-byte body (`FUN_00deb605`, RVA `0xb605`, VA `0xdeb605`). `ecx` supplies base/end/limit; one stack argument is requested capacity; `ret 4` removes it. 1 inbound site: `0xb4e3`. 2 callee sites (2 unique): `0xb0d9`, `0xb26e`.

Capture `public-2.0.185-live.exe`, SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`, image base `0xde0000`.
Body SHA-256: `1e95ed770678f1d874170dc902260132108ad05c772b2f77b5507fd9a2ac9c9b`.
[Retained instructions](../../../../_BZ_REA/evidence/deep/coverage/capture-disassembly-0xb605.txt); [own census](../../../../_BZ_REA/evidence/deep/coverage/scout-T-114-0xb605.json); [allocator and sole caller context](../../../../_BZ_REA/evidence/deep/coverage/t114-helper-context.json).

<!-- procedure-contracts: 0xb605 -->

## Contract

Save old logical size as `(end-base)>>2`. Compute wrapped `capacity_bytes=request<<2`. For unsigned request above `0x3fffffff`, pass `0xffffffff` to `0xb0d9`; otherwise pass `capacity_bytes`. This is a saturating allocation argument, not a direct length-error call in this body.

Allocate before touching old storage. Copy old dwords forward into the new buffer: iteration count is unsigned `(end-base+3)>>2`, forced to zero when `base>end`. For valid four-byte-aligned storage this equals old size; the unusual rounded count is retained rather than normalized away. If old base is nonnull, release it through `0xb26e(base, (limit-base) & 0xfffffffc)` after copying.

Publish `base=new_buffer`, `end=new_buffer+4*saved_old_size`, `limit=new_buffer+capacity_bytes`. No requested-capacity-versus-old-size guard exists locally, and this procedure always reallocates rather than returning early when capacity is already sufficient. The sole retained caller at `0xb4e3` reaches it only after checking requested capacity exceeds current capacity and is at most `0x3fffffff`.

## Acceptance

Independent page check: `python tools/_t114_review.py --rva 0xb605`. It re-hashes and re-decodes all 66 instructions, verifies the two targets and sole direct call site, then checks saturation, copy count, copy-before-release ordering and the three publication stores. The caller's guard is bound separately to retained capture bytes. Full validation is shared by the family.

## What remains unknown

- Source element/container types and allocation-error behavior remain inferred or unknown.
- A direct caller bypassing the observed guard can request less space than old size, causing an undersized destination. Invalid ordering/alignment is not repaired by the rounded-count branch.
- Request zero with old elements and a null allocator result are not protected locally. The out-of-range argument path still retains wrapped byte count for the final limit calculation if allocation returns.
- Static capture only; no installed-runtime equivalence, full indirect reachability or GPU semantic acceptance.
