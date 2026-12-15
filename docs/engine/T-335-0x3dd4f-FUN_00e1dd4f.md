# FUN_00e1dd4f (0x3dd4f)

- Ticket: T-335
- RVA: `0x3dd4f` / VA: `0xe1dd4f`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 124 bytes, decoded 124 bytes, 32 instructions
- Body SHA256: `616924db6475cc1b20889fd91ebaed4b881d2758352e36bc5ab68dfbfebe8527`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-335-0x3dd4f.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x3dd4f.txt`

<!-- procedure-contracts: 0x3dd4f -->

## Observed static contract
- Direct callees observed: 0x2803bc (FUN_010603bc)
- Direct callers observed (9 total): 0x250951 (FUN_010308d4), 0x2509af (FUN_010308d4), 0x2509ff (FUN_010308d4), 0x2559da (unnamed), 0x25c31e (FUN_0103c296), 0x25c49c (FUN_0103c296), 0x25c4c8 (FUN_0103c296), 0x25c505 (FUN_0103c296)
- Branch census: `{"calls_direct": 1, "returns": 1}`
- Mnemonic profile: movaps:5, subss:5, mov:4, addss:3, movss:3, movd:2, cvtdq2ps:2, mulss:2, push:1, sub:1, call:1, add:1
- SSE/FPU mnemonics: addss, cvtdq2ps, movss, mulss, subss
- Stack memory operands: 2
- Image immediates referenced: 0x11fd3f4, 0x10603bc

## Supported behavioral claims
This body a 32-instruction body over 124 retained bytes with 9 observed direct callers. Mnemonic profile: movaps:5, subss:5, mov:4, addss:3, movss:3, movd:2, cvtdq2ps:2, mulss:2. Branch census: {"calls_direct": 1, "returns": 1}. Resolved callees (sample): 0x2803bc (FUN_010603bc). Direct callers (sample): 0x250951 (FUN_010308d4), 0x2509af (FUN_010308d4), 0x2509ff (FUN_010308d4), 0x2559da (unnamed), 0x25c31e (FUN_0103c296), 0x25c49c (FUN_0103c296). SSE/FPU mnemonics: addss, cvtdq2ps, movss, mulss, subss. These are static observations from the retained linear decode of 0x3dd4f; no runtime behavior is claimed.

Every claim above is reproducible from the retained census and disassembly; no
quoted string, parameter name, runtime effect or allocation semantic is asserted
without the bytes being present. Shared helpers named by call edges have their
own semantics unclaimed here.

## Unknowns
- Exact argument types, structure layouts and return-value conventions are not
  established from these bytes alone.
- Absolute data references remain addresses; jump or pointer tables are not
  decoded into claimed messages.
- No runtime observation backs any statement in this page.

## Disassembly excerpt (first 32 of 32 instructions)
```asm
00e1dd4f movaps xmm2 xmm1
00e1dd52 movaps xmm4 xmm0
00e1dd55 push ecx
00e1dd56 mov eax dword ptr [0x129a174]
00e1dd5b sub esp 0xc
00e1dd5e subss xmm2 dword ptr [eax + 0xc]
00e1dd63 subss xmm4 dword ptr [eax + 8]
00e1dd68 movd xmm3 dword ptr [eax + 0x14]
00e1dd6d movd xmm1 dword ptr [eax + 0x10]
00e1dd72 cvtdq2ps xmm3 xmm3
00e1dd75 mulss xmm2 dword ptr [eax + 4]
00e1dd7a mulss xmm4 dword ptr [eax + 4]
00e1dd7f mov eax esp
00e1dd81 cvtdq2ps xmm1 xmm1
00e1dd84 mov dword ptr [eax] ecx
00e1dd86 mov ecx dword ptr [0x126d88c]
00e1dd8c subss xmm3 xmm2
00e1dd90 addss xmm4 xmm1
00e1dd94 movss xmm1 dword ptr [0x11fd3f4]
00e1dd9c movaps xmm0 xmm3
00e1dd9f subss xmm3 xmm1
00e1dda3 addss xmm0 xmm1
00e1dda7 movss dword ptr [esp + 8] xmm0
00e1ddad movaps xmm0 xmm4
00e1ddb0 subss xmm4 xmm1
00e1ddb4 addss xmm0 xmm1
00e1ddb8 movaps xmm2 xmm4
00e1ddbb movss dword ptr [esp + 4] xmm0
00e1ddc1 call 0x10603bc
00e1ddc6 add esp 0xc
00e1ddc9 pop ecx
00e1ddca ret
```

## Acceptance
The per-RVA result in [acceptance-t335.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t335.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-335` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
