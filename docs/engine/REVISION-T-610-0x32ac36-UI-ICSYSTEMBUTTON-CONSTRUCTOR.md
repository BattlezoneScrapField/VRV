> Additive structural revision of a historically pinned page (unchanged). No behavioral claim is changed or added; only the exact body digest from the pinned capture is added.
> RVA: `0x32ac36`
> Historical page: `UI-ICSYSTEMBUTTON-CONSTRUCTOR-0x32ac36.md`
> Historical page SHA-256: `610e3a5025b0e9aa5f4ab045fbcaecb38855c468bbd9ee82d04e1dccf808a812`
> Revision ticket: T-610

# ICSystemButton constructor at `0x32ac36`

42 instructions in a 138-byte body (`FUN_0110ac36`, RVA `0x32ac36`, VA `0x110ac36`). 1 inbound site. 4 direct callee sites (4 unique): `0x739f5`, `0x323406`, `0x31d867`, `0x739be`.

Capture `public-2.0.185-live.exe`, SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`, image base `0xde0000`. Static captured bytes only; installed executable equivalence and runtime behavior are not claimed.
Body SHA-256: `53d77c7b032f96b8cbba5bf6273419f4859ef4d7c54f3bf41a4c04e49341b8ca`.
[Retained instructions](../../../../_BZ_REA/evidence/deep/coverage/capture-disassembly-0x32ac36.txt); [own census](../../../../_BZ_REA/evidence/deep/coverage/scout-T-115-0x32ac36.json); [helper/import/literal evidence](../../../../_BZ_REA/evidence/deep/coverage/t115-helper-context.json); [RTTI evidence](../../../../_BZ_REA/evidence/deep/coverage/t115-type-context.json); [caller bindings](../../../../_BZ_REA/evidence/deep/coverage/t115-callers.json); [complete owned caller bodies](../../../../_BZ_REA/evidence/deep/coverage/t115-caller-bodies.json).

<!-- procedure-contracts: 0x32ac36 -->

## Contract

ECX supplies the object. The first caller stack dword is a selector; a second is consumed but not read (`ret 8`). Call ICButton-layout constructor `0x323406`, which first calls IControl constructor `0x31d9f8`. Store selector at `+0x2d8`, primary vtable `0x11fb8e8` at +0 and zero byte `+0x28c`, overriding the button base's one.

The primary vtable's captured CompleteObjectLocator `0x1210cf4` points to type descriptor `0x1260754` with name `.?AVICSystemButton@@`. Selector routing is exact: 0 selects `Window::Close` at `0x11fb828`; 1 or 3 selects `Slider::Decrement` at `0x11fb8a4`; 2 or 4 selects `Slider::Increment` at `0x11fb8b8`; 5 selects `Window::Minimize` at `0x11fb87c`; 6 selects `Window::Maximize` at `0x11fb890`. All other 32-bit selectors skip insertion.

For a selected target, call `0x31d867(this, notification_name, target_string)` with common notification `Button::Press` at `0x11fa76c` and the selected target string. This is notification-to-target mapping insertion, not immediate dispatch: the retained helper hashes the notification name, looks up owner tree `+0x290`, allocates/inserts a string/hash record when absent and diagnoses an already defined notification otherwise. Return the object in EAX.

## Caller and callee context

The incoming call at `0x3260c1` is unowned by retained inventory rows. The helper's retained lookup, insertion and duplicate branch establish construction-time mapping only.

## Acceptance

Independent check: `python tools/_t115_review.py --rva 0x32ac36`. It re-decodes the capture, compares the retained body/census, binds caller sites, helper instructions, literal bytes, import declarations and RTTI, then checks this page's selected semantic anchors. Result is retained per RVA in the [batch acceptance record](../../../../_BZ_REA/evidence/deep/coverage/t115-acceptance.json). The separate review inspects original helper/caller bytes; mutation controls test the oracle. The shared regeneration, seven verifiers and full suite run once at the twelve-page boundary.

## What remains unknown

- Actual notification dispatch, window/slider actions, field interpretation and exact constructor symbol remain unknown.
- Hash-only lookup does not distinguish collision strings. Duplicate-diagnostic terminal behavior and allocation failure remain delegated.
- Negative and out-of-range selectors are stored unchanged, then skip the mapping; no validation error is visible.
- Direct-call discovery is a linear-sweep lower bound, not complete reachability. Import declarations do not establish loaded targets. No GPU candidate is accepted as semantics.
