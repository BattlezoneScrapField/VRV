> Additive structural revision of a historically pinned page (unchanged). No behavioral claim is changed or added; only the exact body digest from the pinned capture is added.
> RVA: `0x32b373`
> Historical page: `UI-ICTICKER-CONSTRUCTOR-0x32b373.md`
> Historical page SHA-256: `4db8647cdb21f4edac81d1688be671ba1fc591bda650647887726249a1fc55c6`
> Revision ticket: T-610

# ICTicker constructor at `0x32b373`

27 instructions in a 106-byte body (`FUN_0110b373`, RVA `0x32b373`, VA `0x110b373`). 1 inbound site. 1 direct callee sites (1 unique): `0x31d9f8`.

Capture `public-2.0.185-live.exe`, SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`, image base `0xde0000`. Static captured bytes only; installed executable equivalence and runtime behavior are not claimed.
Body SHA-256: `96c685ba36b44d8f36e771e3049ac0ca68cd04e0e041d045856e9ebe4aeabb2c`.
[Retained instructions](../../../../_BZ_REA/evidence/deep/coverage/capture-disassembly-0x32b373.txt); [own census](../../../../_BZ_REA/evidence/deep/coverage/scout-T-115-0x32b373.json); [helper/import/literal evidence](../../../../_BZ_REA/evidence/deep/coverage/t115-helper-context.json); [RTTI evidence](../../../../_BZ_REA/evidence/deep/coverage/t115-type-context.json); [caller bindings](../../../../_BZ_REA/evidence/deep/coverage/t115-callers.json); [complete owned caller bodies](../../../../_BZ_REA/evidence/deep/coverage/t115-caller-bodies.json).

<!-- procedure-contracts: 0x32b373 -->

## Contract

ECX supplies the writable object. Call IControl constructor `0x31d9f8`, then store primary vtable `0x11fb998`. Its captured CompleteObjectLocator `0x1210d88` refers to type descriptor `0x1260774`, name `.?AVICTicker@@`.

Construct an inline member at `+0x2b8`: vtable `0x11fb990`, member+4/+8/+`0xc` all zero. Its separate captured CompleteObjectLocator `0x1210d74` points to type descriptor `0x126078c`, name `.?AV?$List@UMessage@ICTicker@@@@`. Thus owner head `+0x2bc`, tail `+0x2c0` and count `+0x2c4` begin empty. Store the member address at `+0x2c8`; reload its +4 into `+0x2cc`, therefore zero after these stores. The CompleteObjectLocator offsets are zero for both complete objects; the member offset is not an inheritance adjustment.

Clear `+0x2d0` and `+0x2d4`; OR flag dword `+0x11c` with `0x10`, preserving its other bits; set `+0x2e4=1` and `+0x2ac=10`. Return the object in EAX (`ret 4`). The consumed caller dword is not read here.

## Caller and callee context

Incoming call `0x3262db` has no retained inventory owner. Append entry `0x32aea0` uses this initialized List layout and reloads its head through `+0x2c8`; its owned caller is retained separately.

## Acceptance

Independent check: `python tools/_t115_review.py --rva 0x32b373`. It re-decodes the capture, compares the retained body/census, binds caller sites, helper instructions, literal bytes, import declarations and RTTI, then checks this page's selected semantic anchors. Result is retained per RVA in the [batch acceptance record](../../../../_BZ_REA/evidence/deep/coverage/t115-acceptance.json). The separate review inspects original helper/caller bytes; mutation controls test the oracle. The shared regeneration, seven verifiers and full suite run once at the twelve-page boundary.

## What remains unknown

- Numeric defaults 1 and 10 do not establish time units, message policy or display behavior.
- Member lifetime, later cursor transitions, flag meaning, object extent and inherited resource/tracker behavior remain unknown.
- Direct-call discovery is a linear-sweep lower bound, not complete reachability. Import declarations do not establish loaded targets. No GPU candidate is accepted as semantics.
