> Additive structural revision of a historically pinned page (unchanged). No behavioral claim is changed or added; only the exact body digest from the pinned capture is added.
> RVA: `0xb522`
> Historical page: `CONTAINER-VECTOR4-ASSIGN-FILL-0xb522.md`
> Historical page SHA-256: `e9c6cef961137e31e8af7ec722b10ccd603bdba50d244e82c5bbc24510549a2f`
> Revision ticket: T-610

# Four-byte vector-like fill assignment at `0xb522`

96 instructions in a 226-byte body (`FUN_00deb522`, RVA `0xb522`, VA `0xdeb522`). `ecx` supplies base/end/limit fields; two stack arguments are requested count and a pointer to the fill value; `ret 8` removes them. 5 inbound sites; representative `0xb4f5`, `0x1972d`, `0x1e8b6`, with full census below. 5 callee sites (4 unique): `0xb26e`, `0xb0d9`, `0xb784` x2, `0xae90`.

Capture `public-2.0.185-live.exe`, SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`, image base `0xde0000`.
Body SHA-256: `c5158de5be76cfef681212d9c4c24b260cfbde15fa4cc5963fe825893a17736f`.
[Retained instructions](../../../../_BZ_REA/evidence/deep/coverage/capture-disassembly-0xb522.txt); [own census](../../../../_BZ_REA/evidence/deep/coverage/scout-T-114-0xb522.json); [fill/allocation helper and caller context](../../../../_BZ_REA/evidence/deep/coverage/t114-helper-context.json).

<!-- procedure-contracts: 0xb522 -->

## Contract

Compute signed-shift counts `size=(end-base)>>2`, `capacity=(limit-base)>>2`. Subsequent requested-count comparisons are unsigned. This routine assigns a repeated dword; it does not preserve the old values like a grow-only resize.

**Beyond capacity.** If request exceeds capacity, reject request above `0x3fffffff` via `0xae90` (`vector<T> too long` through the captured length-error import). Let `half=capacity>>1`. If `capacity > 0x3fffffff-half`, choose the requested capacity; otherwise choose `max(request, capacity+half)`. Deallocate old nonnull storage through `0xb26e(base, 4*capacity)`, then clear base/end/limit before allocating `4*new_capacity` through `0xb0d9`. Fill `request` dwords by reading the same supplied value pointer on each scalar iteration, and set end to the resulting cursor. Old elements are not copied.

**Within capacity.** If request is greater than old size, `0xb784(base,end,value_pointer)` overwrites all old elements, then a scalar loop fills the added suffix. If request is at most old size, call `0xb784(base,base+4*request,value_pointer)` and shorten end accordingly. The helper context confirms `0xb784` is a repeated-dword fill, with scalar and `rep stosd` paths; it is not a range copy or element destructor.

Request zero inside valid storage leaves base/limit intact, performs a zero-length fill and sets end to base. There is no per-element cleanup or returned iterator contract.

## Acceptance

Independent page check: `python tools/_t114_review.py --rva 0xb522`. It independently binds all 96 instructions and census calls, checks the length guard, overflow-safe capacity choice, release-before-allocation order, both helper-fill call sites and the scalar repeated-value loops. The shared context binds `0xb784` and representative callers. The whole-corpus gate is paid once at the family boundary.

## What remains unknown

- Element/source-container types remain inferred from four-byte stride, field layout and the diagnostic string.
- A fill pointer aliasing old storage can become dangling on the reallocation path because old storage is freed before the repeated loads. Reviewed callers commonly copy values into stack temporaries; this body itself provides no alias defense.
- Valid ordered/aligned storage and readable value pointer are caller obligations. Allocation failure occurs after old storage is cleared; no strong exception guarantee is established.
- Static carrier-only semantics, direct-call lower-bound census; no GPU or live-runtime claim is accepted.
