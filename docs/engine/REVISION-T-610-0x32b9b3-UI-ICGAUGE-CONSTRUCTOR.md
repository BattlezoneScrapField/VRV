> Additive structural revision of a historically pinned page (unchanged). No behavioral claim is changed or added; only the exact body digest from the pinned capture is added.
> RVA: `0x32b9b3`
> Historical page: `UI-ICGAUGE-CONSTRUCTOR-0x32b9b3.md`
> Historical page SHA-256: `46c3987e45cb2f7e2b17c56a928daa6c76155e00de642b40eee35b15ad627694`
> Revision ticket: T-610

# ICGauge constructor at `0x32b9b3`

33 instructions in a 147-byte body (`FUN_0110b9b3`, RVA `0x32b9b3`, VA `0x110b9b3`). 1 inbound site. 5 direct callee sites (5 unique): `0x739f5`, `0x31d9f8`, `0x31ddb0`, `0x3335c8`, `0x739be`.

Capture `public-2.0.185-live.exe`, SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`, image base `0xde0000`. Static captured bytes only; installed executable equivalence and runtime behavior are not claimed.
Body SHA-256: `a6a484cc4dddb6abb0075976f11789eba9ebcbc9cdd23fd779e090fda34c76d6`.
[Retained instructions](../../../../_BZ_REA/evidence/deep/coverage/capture-disassembly-0x32b9b3.txt); [own census](../../../../_BZ_REA/evidence/deep/coverage/scout-T-115-0x32b9b3.json); [helper/import/literal evidence](../../../../_BZ_REA/evidence/deep/coverage/t115-helper-context.json); [RTTI evidence](../../../../_BZ_REA/evidence/deep/coverage/t115-type-context.json); [caller bindings](../../../../_BZ_REA/evidence/deep/coverage/t115-callers.json); [complete owned caller bodies](../../../../_BZ_REA/evidence/deep/coverage/t115-caller-bodies.json).

<!-- procedure-contracts: 0x32b9b3 -->

## Contract

ECX supplies the object; one consumed stack dword is not read (`ret 4`). Call IControl constructor `0x31d9f8` first. OR flag dword `+0x11c` with `0x10`; write primary vtable `0x11fba10`. Its captured CompleteObjectLocator `0x1210dd4` refers to type descriptor `0x12607b8`, name `.?AVICGauge@@`.

Set `+0x2bc=1`. Clear `+0x2b8`, `+0x2c0`, `+0x2c4`, `+0x2c8`, `+0x2d4`, `+0x2d8`, `+0x2dc`. Write raw dword `0x3f800000` at `+0x2cc` and `+0x2d0`; that is IEEE-754 single-precision 1.0 if these fields are interpreted as floats, not proof of their drawing role.

Build `iface.dyndata.<8-uppercase-hex-object>.value` with `0x31ddb0` and literal `0x11862ec`; call `0x3335c8(name, 0, 0, 0)`. The retained helper creates a type-tag-2 scalar item with scalar zero, inherited flags OR zero and no optional wrapper binding. Return the object in EAX. No renderer invocation is visible.

## Caller and callee context

Incoming call `0x32611d` is outside retained inventory rows. The retained path and registry helpers establish value registration, not configuration lookup or rendering.

## Acceptance

Independent check: `python tools/_t115_review.py --rva 0x32b9b3`. It re-decodes the capture, compares the retained body/census, binds caller sites, helper instructions, literal bytes, import declarations and RTTI, then checks this page's selected semantic anchors. Result is retained per RVA in the [batch acceptance record](../../../../_BZ_REA/evidence/deep/coverage/t115-acceptance.json). The separate review inspects original helper/caller bytes; mutation controls test the oracle. The shared regeneration, seven verifiers and full suite run once at the twelve-page boundary.

## What remains unknown

- Field names, scale/range interpretation, flag meaning, rendering, object size and later registry lifetime remain unknown.
- Shared-buffer bounds/reentrancy and delegated allocation/registry failure behavior remain unestablished.
- Direct-call discovery is a linear-sweep lower bound, not complete reachability. Import declarations do not establish loaded targets. No GPU candidate is accepted as semantics.
