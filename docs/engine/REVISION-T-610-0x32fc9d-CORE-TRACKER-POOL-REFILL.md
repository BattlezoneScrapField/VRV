> Additive structural revision of a historically pinned page (unchanged). No behavioral claim is changed or added; only the exact body digest from the pinned capture is added.
> RVA: `0x32fc9d`
> Historical page: `CORE-TRACKER-POOL-REFILL-0x32fc9d.md`
> Historical page SHA-256: `0fce135b2fbe2a4eb176c16c01c4d0b6deecb4d5c0bd80c833bfaa63f8b96a47`
> Revision ticket: T-610

# Tracker-layout block allocation and free-slot refill at `0x32fc9d`

59 instructions in a 153-byte body (`FUN_0110fc9d`, RVA `0x32fc9d`, VA `0x110fc9d`). 2 inbound sites. 5 direct callee sites (5 unique): `0x739f5`, `0x72e5d`, `0x72e9b`, `0x32fd36`, `0x739be`.

Capture `public-2.0.185-live.exe`, SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`, image base `0xde0000`. Static captured bytes only; installed executable equivalence and runtime behavior are not claimed.
Body SHA-256: `8ccff05347c0a7ff4b90769024ea00d540c1991396366e22ca4e65af85d3b154`.
[Retained instructions](../../../../_BZ_REA/evidence/deep/coverage/capture-disassembly-0x32fc9d.txt); [own census](../../../../_BZ_REA/evidence/deep/coverage/scout-T-115-0x32fc9d.json); [helper/import/literal evidence](../../../../_BZ_REA/evidence/deep/coverage/t115-helper-context.json); [RTTI evidence](../../../../_BZ_REA/evidence/deep/coverage/t115-type-context.json); [caller bindings](../../../../_BZ_REA/evidence/deep/coverage/t115-callers.json); [complete owned caller bodies](../../../../_BZ_REA/evidence/deep/coverage/t115-caller-bodies.json).

<!-- procedure-contracts: 0x32fc9d -->

## Contract

ECX supplies an owner with slots-per-block `+0x44`, free-vector capacity `+0x48`, head `+0x54`, tail `+0x58`, block count `+0x5c`, intrusive-link offset `+0x60`, free-vector pointer `+0x64` and free count `+0x68`. There are no caller stack arguments and no established semantic return value (plain `ret`). The body itself stores no vtable and does not prove an exact class symbol.

Allocate a 16-byte block through `0x72e5d`. Before linking, clear block+0/+4/+8. Allocate a dword array of `4*slots_per_block` through `0x72e9b`, substituting `0xffffffff` for unsigned multiplication overflow (`mul`, `seto`, `neg`, `or`). Store the array pointer at block+`0xc`. Compute link=block+owner.link_offset and link+0=block. Empty head sets owner head=link; otherwise old_tail+8=link and link+4=old_tail. Increment block count and publish tail=link.

Iterate all unsigned slots-per-block entries. Clear every dword array slot before attempting to append its address to the owner's free vector through `0x32fd36`. That retained 44-byte helper appends only when count<capacity, increments count and returns AL=(post-attempt count==capacity); it contains no allocation or fallback. Once AL is nonzero, stop appending but continue clearing all remaining slots. With an already-full valid vector the first attempt appends nothing and returns AL=1. A malformed count>capacity returns AL=0 without append. Neither allocation has a local null branch.

## Caller and callee context

Two owned callers are fully retained. `FUN_0110f997` at `0x32f997` sets link offset `+0x60=0`, head/tail/count zero, allocates the free-vector array at `+0x64`, clears free count `+0x68`, then calls here at `0x32fa19`. `FUN_0110fbf1` at `0x32fbf1` calls here at `0x32fc1f` when its computed available-slot count is below 32, otherwise scans existing zero slots. It later decrements free count and returns a stored slot pointer. These caller bytes corroborate the free-slot role, not a complete tracker implementation.

## Acceptance

Independent check: `python tools/_t115_review.py --rva 0x32fc9d`. It re-decodes the capture, compares the retained body/census, binds caller sites, helper instructions, literal bytes, import declarations and RTTI, then checks this page's selected semantic anchors. Result is retained per RVA in the [batch acceptance record](../../../../_BZ_REA/evidence/deep/coverage/t115-acceptance.json). The separate review inspects original helper/caller bytes; mutation controls test the oracle. The shared regeneration, seven verifiers and full suite run once at the twelve-page boundary.

## What remains unknown

- Link offset must describe valid writable storage; only the retained constructor's zero offset is supported as initialization context. No local validation protects arbitrary offsets.
- Block/vector allocation failure, slot release, ID association, thread safety and full class identity remain unknown.
- Counts/products/pointers can wrap; multiplication overflow substitution does not prove safe allocation. The later caller's nonempty-vector invariant is not established for malformed owners.
- Direct-call discovery is a linear-sweep lower bound, not complete reachability. Import declarations do not establish loaded targets. No GPU candidate is accepted as semantics.
