# Named pool-layout constructor and registry linking at `0x32c72e`

48 instructions in a 167-byte body (`FUN_0110c72e`, RVA `0x32c72e`, VA `0x110c72e`). 252 inbound sites. 5 direct callee sites (5 unique): `0x739f5`, `0x32c4c0`, `0x121d8`, `0x5a683`, `0x739be`. 1 indirect call instruction.

Capture `public-2.0.185-live.exe`, SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`, image base `0xde0000`. Static captured bytes only; installed executable equivalence and runtime behavior are not claimed.
[Retained instructions](../../../../_BZ_REA/evidence/deep/coverage/capture-disassembly-0x32c72e.txt); [own census](../../../../_BZ_REA/evidence/deep/coverage/scout-T-115-0x32c72e.json); [helper/import/literal evidence](../../../../_BZ_REA/evidence/deep/coverage/t115-helper-context.json); [RTTI evidence](../../../../_BZ_REA/evidence/deep/coverage/t115-type-context.json); [caller bindings](../../../../_BZ_REA/evidence/deep/coverage/t115-callers.json); [complete owned caller bodies](../../../../_BZ_REA/evidence/deep/coverage/t115-caller-bodies.json).

<!-- procedure-contracts: 0x32c72e -->

## Contract

ECX supplies a writable pool-layout object; arguments are a narrow name and a size dword (`ret 8`). No direct vtable store or exact RTTI class identity exists in this retained body. Clear dwords +0/+4/+8/+`0xc`. Initialize the embedded narrow string at `+0x10`: first byte zero, length `+0x20=0`, capacity `+0x24=15`. Clear vector begin/end/limit `+0x40/+0x44/+0x48`.

Set stride `+0x28=(size+3)&0xfffffffc` using 32-bit wrap, ownership byte `+0x38=1` and growth count `+0x30=8`. Call `0x32c4c0`, whose retained body resets item count `+0x2c`, optionally releases owned first block `+0x34`, clears `+0x34/+0x3c`, releases extra vector blocks and reserves at least sixteen dword slots in `+0x40`. This constructor does not initialize `+0x34` before the reset call: zeroed or valid prior storage is required; blanket uninitialized-storage safety is not established.

Compute name length with captured `strlen` slot `0x11338f4`; call narrow-string assignment `0x121d8` on object+`0x10`. The helper selects inline storage below capacity 16, uses captured `memmove` for an in-capacity assignment and delegates growth otherwise. Increment global dword `0x1259690`. Set object+0 and object+4 to sentinel `0x1259680`, object+`0xc` to itself, object+8 to old global tail `0x1259688`; update global tail to this and old_tail+4 to this. Reserve the vector again through `0x5a683(object+0x40)`; with the already-reserved valid descriptor this is a no-growth call. Return the object in EAX.

## Caller and callee context

All 252 measured incoming direct sites lie outside retained inventory rows. Every site's actual call target is independently decoded and retained; no startup phase, global zeroing or surrounding allocation is inferred from their count. The separately retained pool allocation helper `0x32c613` uses the same field offsets.

## Acceptance

Independent check: `python tools/_t115_review.py --rva 0x32c72e`. It re-decodes the capture, compares the retained body/census, binds caller sites, helper instructions, literal bytes, import declarations and RTTI, then checks this page's selected semantic anchors. Result is retained per RVA in the [batch acceptance record](../../../../_BZ_REA/evidence/deep/coverage/t115-acceptance.json). The separate review inspects original helper/caller bytes; mutation controls test the oracle. The shared regeneration, seven verifiers and full suite run once at the twelve-page boundary.

## What remains unknown

- Exact class symbol, object extent, global registry lifetime and concurrency remain unknown. The global values are addressed statically, not observed as live state.
- `size+3`, global count and pointer arithmetic have no wrap guard. A wrapped stride may be zero.
- Before reset, first-block storage must be zero or valid; constructor does not prove that prerequisite. Name and old tail are dereferenced without local validation.
- String growth, allocator failures, release policy and shutdown unlinking remain delegated or untested.
- Direct-call discovery is a linear-sweep lower bound, not complete reachability. Import declarations do not establish loaded targets. No GPU candidate is accepted as semantics.
