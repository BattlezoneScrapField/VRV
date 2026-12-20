> Additive structural revision of a historically pinned page (unchanged). No behavioral claim is changed or added; only the exact body digest from the pinned capture is added.
> RVA: `0x329ff4`
> Historical page: `UI-ICTIMER-CONSTRUCTOR-0x329ff4.md`
> Historical page SHA-256: `c8b878d8fcb117cbc44900a1aacd2724bd66abfd5dc7d3b4b4aee643cbf4f36b`
> Revision ticket: T-610

# ICTimer constructor at `0x329ff4`

17 instructions in a 51-byte body (`FUN_01109ff4`, RVA `0x329ff4`, VA `0x1109ff4`). 1 inbound site. 1 direct callee sites (1 unique): `0x31d9f8`.

Capture `public-2.0.185-live.exe`, SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`, image base `0xde0000`. Static captured bytes only; installed executable equivalence and runtime behavior are not claimed.
Body SHA-256: `dfe6f5a2d401bcc5cb98687a316dde1a03142672cedc5b17a0ca1daa5be3015f`.
[Retained instructions](../../../../_BZ_REA/evidence/deep/coverage/capture-disassembly-0x329ff4.txt); [own census](../../../../_BZ_REA/evidence/deep/coverage/scout-T-115-0x329ff4.json); [helper/import/literal evidence](../../../../_BZ_REA/evidence/deep/coverage/t115-helper-context.json); [RTTI evidence](../../../../_BZ_REA/evidence/deep/coverage/t115-type-context.json); [caller bindings](../../../../_BZ_REA/evidence/deep/coverage/t115-callers.json); [complete owned caller bodies](../../../../_BZ_REA/evidence/deep/coverage/t115-caller-bodies.json).

<!-- procedure-contracts: 0x329ff4 -->

## Contract

ECX supplies the writable object. Call IControl base constructor `0x31d9f8` first, passing one internal stack dword; the base consumes it without reading it in its retained body. Then write primary vtable `0x11fb7dc`. The captured CompleteObjectLocator `0x1210c48` refers to type descriptor `0x1260724` and name `.?AVICTimer@@`.

Set both dwords `+0x2ac` and `+0x2b0` to 1000 (`0x3e8`); clear byte `+0x2b8`. The base earlier zeroed the two dwords, so the derived stores deliberately replace those defaults. Return the object in EAX with a plain `ret`; this body consumes no caller stack arguments. It does not install a local exception frame or clear the whole object.

## Caller and callee context

The incoming call at `0x3261f1` is unowned by retained inventory rows. Its instruction targets this entry; caller allocation size and call-site object construction are not retained.

## Acceptance

Independent check: `python tools/_t115_review.py --rva 0x329ff4`. It re-decodes the capture, compares the retained body/census, binds caller sites, helper instructions, literal bytes, import declarations and RTTI, then checks this page's selected semantic anchors. Result is retained per RVA in the [batch acceptance record](../../../../_BZ_REA/evidence/deep/coverage/t115-acceptance.json). The separate review inspects original helper/caller bytes; mutation controls test the oracle. The shared regeneration, seven verifiers and full suite run once at the twelve-page boundary.

## What remains unknown

- Units and meaning of the two 1000 defaults and cleared byte are not recovered. The class name alone does not prove milliseconds or scheduling behavior.
- Base initialization invokes default-resource, tracker and string helpers; their transitive runtime behavior is not established.
- Object size and later timer updates/destruction remain unknown.
- Direct-call discovery is a linear-sweep lower bound, not complete reachability. Import declarations do not establish loaded targets. No GPU candidate is accepted as semantics.
