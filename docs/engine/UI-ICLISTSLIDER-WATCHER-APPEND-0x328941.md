# List-slider-layout watcher append at `0x328941`

117 instructions in a 354-byte body (`FUN_01108941`, RVA `0x328941`, VA `0x1108941`). 4 inbound sites. 14 direct callee sites (7 unique): `0x739f5`, `0x72e5d`, `0x593ba`, `0x32c613`, `0x31ddb0`, `0x32749b`, `0x739be`.

Capture `public-2.0.185-live.exe`, SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`, image base `0xde0000`. Static captured bytes only; installed executable equivalence and runtime behavior are not claimed.
[Retained instructions](../../../../_BZ_REA/evidence/deep/coverage/capture-disassembly-0x328941.txt); [own census](../../../../_BZ_REA/evidence/deep/coverage/scout-T-115-0x328941.json); [helper/import/literal evidence](../../../../_BZ_REA/evidence/deep/coverage/t115-helper-context.json); [RTTI evidence](../../../../_BZ_REA/evidence/deep/coverage/t115-type-context.json); [caller bindings](../../../../_BZ_REA/evidence/deep/coverage/t115-callers.json); [complete owned caller bodies](../../../../_BZ_REA/evidence/deep/coverage/t115-caller-bodies.json).

<!-- procedure-contracts: 0x328941 -->

## Contract

ECX supplies the owner with head `+0x328`, tail `+0x32c` and count `+0x330`; one stack argument supplies the watched object (`ret 4`). This layout matches the inline List in the independently RTTI-bound `0x328894` constructor; the append body itself stores no vtable.

Allocate a 24-byte payload through `0x72e5d` and initialize six dwords to zero. Call `0x593ba` on payload+`0xc` with the watched object. That helper is a three-dword reaper descriptor binding, not a string copy: null target clears the descriptor; a nonnull target with nonzero target+8 supplies descriptor+0=target+4, descriptor+4=target+8 and descriptor+8=target. Zero target+8 takes the retained dead-object diagnostic path; its terminal behavior is not inferred.

Construct up to three optional 32-byte variable-binding records from pool `0xb642008`. Each nonnull allocation is cleared with eight dword stores before `0x32749b`; each null allocation contributes zero. Generate names from the watched object's pointer and captured suffixes `count`, `top`, `vis` at `0x1185d5c`, `0x11fa49c`, `0x11fa4bc`. Pass the append owner, not the watched object, as the binding owner. Publish the three component pointers at payload+0/+4/+8.

Allocate a 12-byte node: node+0=payload, node+4=next=0, node+8=previous=0. Count zero selects the empty branch and sets owner head. Otherwise set old_tail+4=node and node+8=old_tail. Publish owner tail=node, then count=old_count+1 with 32-bit wrap. No local null branch protects the payload or node allocations; optional component allocations have explicit null branches. No semantic return value is established.

## Caller and callee context

Four incoming calls are retained at `0x317b65`, `0x317d45`, `0x3239ad`, `0x323aa2`, in `FUN_010f7af6`, `FUN_010f7c8a`, `FUN_01103965`, `FUN_011039e7`. Their complete caller bodies and local windows show the calling UI object passed as the watched argument, a selected object supplied in ECX. They do not prove every selected object's dynamic class.

## Acceptance

Independent check: `python tools/_t115_review.py --rva 0x328941`. It re-decodes the capture, compares the retained body/census, binds caller sites, helper instructions, literal bytes, import declarations and RTTI, then checks this page's selected semantic anchors. Result is retained per RVA in the [batch acceptance record](../../../../_BZ_REA/evidence/deep/coverage/t115-acceptance.json). The separate review inspects original helper/caller bytes; mutation controls test the oracle. The shared regeneration, seven verifiers and full suite run once at the twelve-page boundary.

## What remains unknown

- Watcher lifetime, removal, dead-object handling and exact method symbol remain unknown.
- Head/tail/count must already agree. The nonempty branch dereferences the old tail without validation; overflow is not guarded.
- A null watched argument is supported by the descriptor helper but is later encoded as a zero pointer in variable names; this is not proof of useful null-watcher behavior.
- Delegated allocation failures and exception cleanup were not executed.
- Direct-call discovery is a linear-sweep lower bound, not complete reachability. Import declarations do not establish loaded targets. No GPU candidate is accepted as semantics.
