# ICListSlider constructor at `0x328894`

50 instructions in a 173-byte body (`FUN_01108894`, RVA `0x328894`, VA `0x1108894`). 1 inbound site. 8 direct callee sites (7 unique): `0x739f5`, `0x328420`, `0x31ddb0`, `0x3335c8`, `0x32c613`, `0x32749b`, `0x739be`.

Capture `public-2.0.185-live.exe`, SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`, image base `0xde0000`. Static captured bytes only; installed executable equivalence and runtime behavior are not claimed.
[Retained instructions](../../../../_BZ_REA/evidence/deep/coverage/capture-disassembly-0x328894.txt); [own census](../../../../_BZ_REA/evidence/deep/coverage/scout-T-115-0x328894.json); [helper/import/literal evidence](../../../../_BZ_REA/evidence/deep/coverage/t115-helper-context.json); [RTTI evidence](../../../../_BZ_REA/evidence/deep/coverage/t115-type-context.json); [caller bindings](../../../../_BZ_REA/evidence/deep/coverage/t115-callers.json); [complete owned caller bodies](../../../../_BZ_REA/evidence/deep/coverage/t115-caller-bodies.json).

<!-- procedure-contracts: 0x328894 -->

## Contract

ECX supplies the writable object; the body consumes one stack dword without reading it and returns the object in EAX (`ret 4`). Call `0x328420` first. Its retained body constructs the IControl base through `0x31d9f8` and initializes the slider fields before this derived body overwrites them.

Write primary vtable `0x11fb614` at object+0. Its captured CompleteObjectLocator `0x1210b14` refers to type descriptor `0x12606a4`, whose name is `.?AVICListSlider@@`. Write vtable `0x11fb60c` at object+`0x324`; its separate name is `.?AV?$List@UWatcher@ICListSlider@@@@`. Clear head `+0x328`, tail `+0x32c` and count `+0x330`. Both CompleteObjectLocator offsets are zero: the List is a complete inline member, not evidence of a secondary inherited base. Set `+0x2b8=1`, overriding the slider base's value 2.

Build `iface.dyndata.<8-uppercase-hex-object>.value` with `0x31ddb0`, using the captured `value` literal at `0x11862ec`. Pass that name, initial scalar 0, flags 0 and optional wrapper 0 to `0x3335c8`. Its retained instructions store scalar at registry-item+`0xc`, tag 2 at `+0x1c`, inherited flags OR caller flags at `+0x18`; this is scalar registry creation, not a configuration read.

Request 32 bytes from pool `0xb642008` through `0x32c613`. On a nonnull result, clear all eight dwords before `0x32749b(record, owner, generated_name)` constructs its variable-binding record. On a null result, skip construction and publish zero. Store the component result at `+0x2bc`. No complete-object zeroing occurs here.

## Caller and callee context

The sole incoming call at `0x326365` lies outside retained inventory rows; only its decoded target is established. The retained append body `0x328941` uses exactly this member's head/tail/count offsets and three variable-binding records.

## Acceptance

Independent check: `python tools/_t115_review.py --rva 0x328894`. It re-decodes the capture, compares the retained body/census, binds caller sites, helper instructions, literal bytes, import declarations and RTTI, then checks this page's selected semantic anchors. Result is retained per RVA in the [batch acceptance record](../../../../_BZ_REA/evidence/deep/coverage/t115-acceptance.json). The separate review inspects original helper/caller bytes; mutation controls test the oracle. The shared regeneration, seven verifiers and full suite run once at the twelve-page boundary.

## What remains unknown

- Object extent, UI field units, rendering behavior and later watcher destruction are not established.
- The shared name buffer has no local capacity check or lock. Registry creation and binding lifetimes remain delegated.
- The explicit pool-null branch does not establish allocator exception handling or correctness for malformed pool state.
- Direct-call discovery is a linear-sweep lower bound, not complete reachability. Import declarations do not establish loaded targets. No GPU candidate is accepted as semantics.
