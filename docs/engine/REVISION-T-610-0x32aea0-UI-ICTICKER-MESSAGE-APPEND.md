> Additive structural revision of a historically pinned page (unchanged). No behavioral claim is changed or added; only the exact body digest from the pinned capture is added.
> RVA: `0x32aea0`
> Historical page: `UI-ICTICKER-MESSAGE-APPEND-0x32aea0.md`
> Historical page SHA-256: `21e285d8025ea55edfa380c0824f81b0241ce6a6310cbaf072fd8613eea853ef`
> Revision ticket: T-610

# Ticker-layout wide-message append at `0x32aea0`

48 instructions in a 167-byte body (`FUN_0110aea0`, RVA `0x32aea0`, VA `0x110aea0`). 1 inbound site. 5 direct callee sites (4 unique): `0x739f5`, `0x72e5d`, `0x5a4f1`, `0x739be`. 1 indirect call instruction.

Capture `public-2.0.185-live.exe`, SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`, image base `0xde0000`. Static captured bytes only; installed executable equivalence and runtime behavior are not claimed.
Body SHA-256: `af0508aba362de829d25c66588636fc16696065189b40267f8608f0122e39b69`.
[Retained instructions](../../../../_BZ_REA/evidence/deep/coverage/capture-disassembly-0x32aea0.txt); [own census](../../../../_BZ_REA/evidence/deep/coverage/scout-T-115-0x32aea0.json); [helper/import/literal evidence](../../../../_BZ_REA/evidence/deep/coverage/t115-helper-context.json); [RTTI evidence](../../../../_BZ_REA/evidence/deep/coverage/t115-type-context.json); [caller bindings](../../../../_BZ_REA/evidence/deep/coverage/t115-callers.json); [complete owned caller bodies](../../../../_BZ_REA/evidence/deep/coverage/t115-caller-bodies.json).

<!-- procedure-contracts: 0x32aea0 -->

## Contract

ECX supplies owner head `+0x2bc`, tail `+0x2c0`, count `+0x2c4` and list pointer `+0x2c8`; this matches the independently RTTI-bound ICTicker constructor `0x32b373`. Two stack arguments are a wide string and a metadata dword (`ret 8`). This append body stores no vtable and does not independently prove a method symbol.

Allocate a 12-byte payload. Compute `wcslen(string)` through captured slot `0x113394c`. Pass three stack arguments to `0x5a4f1`: string, measured length, caller metadata. The helper stores measured length at payload+4, caller metadata at payload+8, then recomputes `wcslen` itself and allocates an owned two-byte-character buffer. Its length+1 increment has no wrap guard; its multiplication by two substitutes `0xffffffff` on unsigned overflow. Nonempty input calls captured `wcsncpy_s` slot `0x11338f8` with capacity length+1 and count `0xffffffff`; empty input writes a zero word. Buffer pointer is payload+0. Copy status is not checked here.

Allocate a 12-byte list node with payload at +0, next at +4=0 and previous at +8=0. Count zero sets head. Nonzero count sets old_tail+4=node and node+8=old_tail. Publish tail and incremented count. After append, read owner+`0x2c8`, load that object's +4 into owner+`0x2cc`, then clear owner+`0x2d0`. The ctor's `+0x2c8` points to its inline List, so this reload selects its head under that invariant. No local payload/node/buffer allocation-null recovery is present; no semantic return contract is assigned.

## Caller and callee context

Incoming call `0x32b2b2` belongs to retained `FUN_0110b200` at `0x32b200`. Its complete body computes a hash with `0x32dd81`, then maps `0xba190163` to metadata 0, `0xe2ddd72b` to 1, `0xf975a769` to 2, `0xef54f336` to the preselected 3; unrecognized values take a diagnostic branch. It supplies the prepared wide-string pointer and metadata. Hash constants alone do not establish public option names.

## Acceptance

Independent check: `python tools/_t115_review.py --rva 0x32aea0`. It re-decodes the capture, compares the retained body/census, binds caller sites, helper instructions, literal bytes, import declarations and RTTI, then checks this page's selected semantic anchors. Result is retained per RVA in the [batch acceptance record](../../../../_BZ_REA/evidence/deep/coverage/t115-acceptance.json). The separate review inspects original helper/caller bytes; mutation controls test the oracle. The shared regeneration, seven verifiers and full suite run once at the twelve-page boundary.

## What remains unknown

- Metadata meaning, message display duration, release/removal and exact method identity remain unknown.
- Input must be readable and NUL-terminated. The two separate length scans permit inconsistency if input changes; concurrent mutation was not observed.
- Valid list and `+0x2c8` invariants are required; the post-append dereference is unconditional. Count overflow and delegated failure behavior are not tested.
- Direct-call discovery is a linear-sweep lower bound, not complete reachability. Import declarations do not establish loaded targets. No GPU candidate is accepted as semantics.
