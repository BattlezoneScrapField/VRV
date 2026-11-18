# 28-byte-element storage release at `0x11e18`

`FUN_00df1e18`, RVA `0x11e18`, VA `0x00df1e18`: 22 bytes, 10 instructions. Stack arguments are a pointer and an element count; `ret 8` consumes both. `ECX` is not read.

Binary: `public-2.0.185-live.exe`, capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`. Body SHA-256 `84a6d3e2dd5ef804c558f4ec1215667638142c426e0a0c66eee45d82604c2399`.

Evidence: [disassembly](../../../../_BZ_REA/evidence/deep/coverage/capture-disassembly-0x11e18.txt), [census](../../../../_BZ_REA/evidence/deep/coverage/scout-t120-0x11e18.json), [helper and caller window](../../../../_BZ_REA/evidence/deep/coverage/support-t120.json).

<!-- procedure-contracts: 0x11e18 -->

## Observed contract

At `0x11e1b`, multiply the second argument by `0x1c`, retaining the low 32 bits. At `0x11e23`, call `0xb26e(first_argument, count*0x1c)`. There is no element traversal, destructor call, null check, multiplication-overflow check or object-field store. No return value is deliberately established.

This is a sized allocation-release adapter for 28-byte elements, not destruction of their contents. The recorded caller performs a separate cleanup call before invoking this adapter on its exception-cleanup path.

## Call evidence

One incoming direct site, `0x11f64`, has no containing inventory name in the census. The retained window at `0x11f53..0x11f77` shows a preceding call to `0x11dfb`, the pointer/count pushes and subsequent exception-runtime calls. One outgoing direct site: `0x11e23` to `0xb26e`. This is static call evidence, not an observed exception.

## Acceptance

The per-RVA record in [T-120 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t120.json) binds body/page hashes and independent review. `python tools/check_t120.py` reproduces structural checks. The full corpus boundary gate is shared by all twelve procedures.

## Limits and unknowns

The element's complete 28-byte layout and the exact exception-runtime contract are not recovered. Arithmetic can wrap for invalid counts; this wrapper does not validate them. It does not establish whether null pointers are accepted downstream. No runtime execution or GPU candidate supports the interpretation.
