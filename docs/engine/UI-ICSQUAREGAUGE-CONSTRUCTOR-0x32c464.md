# ICSquareGauge constructor at `0x32c464`

26 instructions in a 92-byte body (`FUN_0110c464`, RVA `0x32c464`, VA `0x110c464`). 1 inbound site. 5 direct callee sites (5 unique): `0x739f5`, `0x31d9f8`, `0x31ddb0`, `0x3335c8`, `0x739be`.

Capture `public-2.0.185-live.exe`, SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`, image base `0xde0000`. Static captured bytes only; installed executable equivalence and runtime behavior are not claimed.
[Retained instructions](../../../../_BZ_REA/evidence/deep/coverage/capture-disassembly-0x32c464.txt); [own census](../../../../_BZ_REA/evidence/deep/coverage/scout-T-115-0x32c464.json); [helper/import/literal evidence](../../../../_BZ_REA/evidence/deep/coverage/t115-helper-context.json); [RTTI evidence](../../../../_BZ_REA/evidence/deep/coverage/t115-type-context.json); [caller bindings](../../../../_BZ_REA/evidence/deep/coverage/t115-callers.json); [complete owned caller bodies](../../../../_BZ_REA/evidence/deep/coverage/t115-caller-bodies.json).

<!-- procedure-contracts: 0x32c464 -->

## Contract

ECX supplies the object. Call IControl constructor `0x31d9f8` first. Clear dwords `+0x2b8`, `+0x2bc`, `+0x2c0`, `+0x2c4`; write primary vtable `0x11fba94`. Its captured CompleteObjectLocator `0x1210e20` refers to type descriptor `0x12607d0`, name `.?AVICSquareGauge@@`.

Build `iface.dyndata.<8-uppercase-hex-object>.value` using `0x31ddb0` and captured literal `0x11862ec`. Call `0x3335c8(name, 0, 0, 0)` to create the type-tag-2 scalar item with initial zero, inherited flags and no optional wrapper. Return the object in EAX (`ret 4`). The consumed stack dword is not read. These specific stores and registry creation do not establish a square-drawing operation.

## Caller and callee context

Incoming call `0x326337` is unowned by retained inventory rows. The retained shared helpers bind generated-name construction and scalar registration independently of the class label.

## Acceptance

Independent check: `python tools/_t115_review.py --rva 0x32c464`. It re-decodes the capture, compares the retained body/census, binds caller sites, helper instructions, literal bytes, import declarations and RTTI, then checks this page's selected semantic anchors. Result is retained per RVA in the [batch acceptance record](../../../../_BZ_REA/evidence/deep/coverage/t115-acceptance.json). The separate review inspects original helper/caller bytes; mutation controls test the oracle. The shared regeneration, seven verifiers and full suite run once at the twelve-page boundary.

## What remains unknown

- Gauge field meaning, geometry, rendering, value updates, registry release and full object extent remain unknown.
- Shared name-buffer bounds and delegated base/registry allocation failures were not tested.
- Direct-call discovery is a linear-sweep lower bound, not complete reachability. Import declarations do not establish loaded targets. No GPU candidate is accepted as semantics.
