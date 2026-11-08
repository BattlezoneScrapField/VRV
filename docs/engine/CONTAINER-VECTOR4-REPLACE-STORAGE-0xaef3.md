# Four-byte storage replacement at `0xaef3`

25 instructions in a 57-byte body (`FUN_00deaef3`, RVA `0xaef3`, VA `0xdeaef3`). `ecx` supplies the object; three stack arguments supply `new_base`, `size`, `capacity`; `ret 0xc` removes them. 11 inbound sites, including `0xaee7`, `0xaff8` and `0x1d046`; full site/owner census below. 1 callee site: `0xb26e`.

Capture `public-2.0.185-live.exe`, SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`, image base `0xde0000`. Body SHA-256 `01d414d34ec3b2e0ff9b69680bc2256955493e352121cdbebca6b735cab1315c`.
[Retained instructions](../../../../_BZ_REA/evidence/deep/coverage/capture-disassembly-0xaef3.txt); [own census](../../../../_BZ_REA/evidence/deep/coverage/scout-T-114-0xaef3.json); [shared helper context](../../../../_BZ_REA/evidence/deep/coverage/t114-helper-context.json).

<!-- procedure-contracts: 0xaef3 -->

## Contract

If the old `[ecx]` is nonzero, deallocate it through `0xb26e(old_base, ([ecx+8]-old_base) & 0xfffffffc)`. Whether or not old storage existed, set `[ecx]=new_base`, `[ecx+4]=new_base+4*size`, `[ecx+8]=new_base+4*capacity`. The two `lea` instructions establish four-byte count scaling. This routine adopts supplied storage; it does not allocate, copy or initialize elements.

The old-pointer null branch at VA `0xdeaefc` skips only deallocation, reaching the new-field assignments at VA `0xdeaf10`. Old logical size is unused. The new pointer and counts are not checked for null, ordering or arithmetic wrap.

## Acceptance

Independent page check: `python tools/_t114_review.py --rva 0xaef3`. It independently re-decodes the body, binds census identity and references, verifies eleven inbound sites and the direct deallocator, then checks the unconditional `new_base+4*size` and `new_base+4*capacity` stores. The full boundary gate is shared by the twelve-page batch.

## What remains unknown

- Container/element types and ownership-transfer conventions remain inferred.
- Supplying the same pointer as the old allocation would install a freed pointer. No alias guard, size/capacity validation or overflow check exists here; valid distinct storage is a caller obligation.
- Caller census covers direct calls only; indirect/tail references remain unmeasured.
- Static carrier-scoped evidence only. No runtime execution or GPU candidate is accepted as semantics.
