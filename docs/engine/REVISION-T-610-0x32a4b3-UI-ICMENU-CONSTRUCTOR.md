> Additive structural revision of a historically pinned page (unchanged). No behavioral claim is changed or added; only the exact body digest from the pinned capture is added.
> RVA: `0x32a4b3`
> Historical page: `UI-ICMENU-CONSTRUCTOR-0x32a4b3.md`
> Historical page SHA-256: `c6f4b4c733970647e2d3b4b9ed8ce459dbfef4d826ec2d09d753d7f9b2af1734`
> Revision ticket: T-610

# ICMenu constructor at `0x32a4b3`

18 instructions in a 55-byte body (`FUN_0110a4b3`, RVA `0x32a4b3`, VA `0x110a4b3`). 1 inbound site. 1 direct callee sites (1 unique): `0x31d9f8`.

Capture `public-2.0.185-live.exe`, SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`, image base `0xde0000`. Static captured bytes only; installed executable equivalence and runtime behavior are not claimed.
Body SHA-256: `d1e51cd120d2670d83d84bb7b03b56aa8c7b02c96ce60c716a8561699309245b`.
[Retained instructions](../../../../_BZ_REA/evidence/deep/coverage/capture-disassembly-0x32a4b3.txt); [own census](../../../../_BZ_REA/evidence/deep/coverage/scout-T-115-0x32a4b3.json); [helper/import/literal evidence](../../../../_BZ_REA/evidence/deep/coverage/t115-helper-context.json); [RTTI evidence](../../../../_BZ_REA/evidence/deep/coverage/t115-type-context.json); [caller bindings](../../../../_BZ_REA/evidence/deep/coverage/t115-callers.json); [complete owned caller bodies](../../../../_BZ_REA/evidence/deep/coverage/t115-caller-bodies.json).

<!-- procedure-contracts: 0x32a4b3 -->

## Contract

ECX supplies the writable object. Call IControl constructor `0x31d9f8` first, then write primary vtable `0x11fb83c`. Its captured CompleteObjectLocator `0x1210ca4` points to type descriptor `0x126073c` and name `.?AVICMenu@@`.

Clear four dwords `+0x2b8`, `+0x2bc`, `+0x2c0`, `+0x2c4`. Return the object in EAX (`ret 4`). The consumed caller dword is not read by this derived body. These are specific post-base stores, not a full-object clear; no local menu-item allocation, callback dispatch or rendering occurs.

## Caller and callee context

The sole incoming call at `0x326462` is outside retained inventory rows; its actual call target is bound, not its surrounding factory behavior.

## Acceptance

Independent check: `python tools/_t115_review.py --rva 0x32a4b3`. It re-decodes the capture, compares the retained body/census, binds caller sites, helper instructions, literal bytes, import declarations and RTTI, then checks this page's selected semantic anchors. Result is retained per RVA in the [batch acceptance record](../../../../_BZ_REA/evidence/deep/coverage/t115-acceptance.json). The separate review inspects original helper/caller bytes; mutation controls test the oracle. The shared regeneration, seven verifiers and full suite run once at the twelve-page boundary.

## What remains unknown

- The four fields' types and meanings, menu ownership and later navigation are unknown.
- Exact object extent, caller argument purpose and delegated base failure behavior remain unestablished.
- Direct-call discovery is a linear-sweep lower bound, not complete reachability. Import declarations do not establish loaded targets. No GPU candidate is accepted as semantics.
