# Aligned-size and narrow-name record constructor at `0x32deda`

24 instructions in a 78-byte body (`FUN_0110deda`, RVA `0x32deda`, VA `0x110deda`). 1 inbound site. 3 direct callee sites (3 unique): `0x739f5`, `0x121d8`, `0x739be`. 1 indirect call instruction.

Capture `public-2.0.185-live.exe`, SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`, image base `0xde0000`. Static captured bytes only; installed executable equivalence and runtime behavior are not claimed.
[Retained instructions](../../../../_BZ_REA/evidence/deep/coverage/capture-disassembly-0x32deda.txt); [own census](../../../../_BZ_REA/evidence/deep/coverage/scout-T-115-0x32deda.json); [helper/import/literal evidence](../../../../_BZ_REA/evidence/deep/coverage/t115-helper-context.json); [RTTI evidence](../../../../_BZ_REA/evidence/deep/coverage/t115-type-context.json); [caller bindings](../../../../_BZ_REA/evidence/deep/coverage/t115-callers.json); [complete owned caller bodies](../../../../_BZ_REA/evidence/deep/coverage/t115-caller-bodies.json).

<!-- procedure-contracts: 0x32deda -->

## Contract

ECX supplies the writable record; arguments are a narrow name and a size dword (`ret 8`). Initialize an embedded narrow string at object+4: capacity `+0x18=15`, length `+0x14=0`, first byte `+4=0`. Store `(size+3)&0xfffffffc` at object+0 with 32-bit wrap; the size increment has no overflow guard.

Compute `strlen(name)` using captured slot `0x11338f4`; pass name and measured byte length to `0x121d8` with ECX=object+4. Its retained instructions assign a narrow byte string with capacity threshold 16, `memmove` in the existing capacity and delegated growth otherwise. Return the original object in EAX. There is no direct vtable store, registry insertion, block allocation or exact RTTI class name in this body; a scalar aligned-size field alone does not establish an allocator.

## Caller and callee context

The sole incoming call at `0x5a75` is outside retained inventory rows. Only its target instruction is retained; storage extent and caller initialization are not inferred.

## Acceptance

Independent check: `python tools/_t115_review.py --rva 0x32deda`. It re-decodes the capture, compares the retained body/census, binds caller sites, helper instructions, literal bytes, import declarations and RTTI, then checks this page's selected semantic anchors. Result is retained per RVA in the [batch acceptance record](../../../../_BZ_REA/evidence/deep/coverage/t115-acceptance.json). The separate review inspects original helper/caller bytes; mutation controls test the oracle. The shared regeneration, seven verifiers and full suite run once at the twelve-page boundary.

## What remains unknown

- Exact class/record symbol, aligned-size purpose, extent and eventual string destruction remain unknown.
- Name must be readable and NUL-terminated; no local null guard. Size alignment can wrap to zero. Transitive allocation/exception behavior was not executed.
- Direct-call discovery is a linear-sweep lower bound, not complete reachability. Import declarations do not establish loaded targets. No GPU candidate is accepted as semantics.
