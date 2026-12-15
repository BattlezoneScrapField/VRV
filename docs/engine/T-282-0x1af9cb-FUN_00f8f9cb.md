# FUN_00f8f9cb (0x1af9cb)

- Ticket: T-282
- RVA: `0x1af9cb` / VA: `0xf8f9cb`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 545 bytes, decoded 545 bytes, 146 instructions
- Body SHA256: `c6b77d1165465a6725ec73cc4bf3866312ab8472dbe603205d0d34541e8906e5`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-282-0x1af9cb.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1af9cb.txt`

<!-- procedure-contracts: 0x1af9cb -->

## Observed static contract
- Direct callees observed: 0x21f83f (FUN_00fff83f), 0x280429 (FUN_01060429), 0x2803bc (FUN_010603bc), 0x280894 (FUN_01060894), 0x280429 (FUN_01060429), 0x2803bc (FUN_010603bc), 0x72e4c (__security_check_cookie)
- Direct callers observed (3 total): 0x1ad50a (FUN_00f8d45c), 0x1adc0c (FUN_00f8daeb), 0x1af99e (FUN_00f8f974)
- Branch census: `{"calls_direct": 7, "calls_indirect": 1, "jumps_conditional": 7, "jumps_direct": 2, "returns": 1}`
- Mnemonic profile: movss:30, mov:22, push:12, subss:10, call:8, addss:6, movaps:5, pop:5, sub:4, cmp:4, movd:4, cvtdq2ps:4
- SSE/FPU mnemonics: addss, cvtdq2ps, cvtps2pd, movsd, movss, mulss, subss
- Stack memory operands: 34
- Image immediates referenced: 0x123c034, 0xf8fbdd, 0xf8fbdd, 0xf8fbdd, 0xfff83f, 0x11fd418, 0x11337d4, 0xf8fac1

## Supported behavioral claims
This body a 146-instruction body over 545 retained bytes with 3 observed direct callers. Mnemonic profile: movss:30, mov:22, push:12, subss:10, call:8, addss:6, movaps:5, pop:5. Branch census: {"calls_direct": 7, "calls_indirect": 1, "jumps_conditional": 7, "jumps_direct": 2, "returns": 1}. Resolved callees (sample): 0x21f83f (FUN_00fff83f), 0x280429 (FUN_01060429), 0x2803bc (FUN_010603bc), 0x280894 (FUN_01060894), 0x280429 (FUN_01060429), 0x2803bc (FUN_010603bc). Direct callers (sample): 0x1ad50a (FUN_00f8d45c), 0x1adc0c (FUN_00f8daeb), 0x1af99e (FUN_00f8f974). SSE/FPU mnemonics: addss, cvtdq2ps, cvtps2pd, movsd, movss, mulss, subss. These are static observations from the retained linear decode of 0x1af9cb; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 146 instructions)
```asm
00f8f9cb push ebp
00f8f9cc mov ebp esp
00f8f9ce sub esp 0x20
00f8f9d1 mov eax dword ptr [0x123c034]
00f8f9d6 xor eax ebp
00f8f9d8 mov dword ptr [ebp - 8] eax
00f8f9db push ebx
00f8f9dc push esi
00f8f9dd mov esi ecx
00f8f9df mov ebx edx
00f8f9e1 mov dword ptr [ebp - 0x20] ebx
00f8f9e4 push edi
00f8f9e5 test esi esi
00f8f9e7 je 0xf8fbdd
00f8f9ed mov eax dword ptr [esi + 0xc]
00f8f9f0 test eax eax
00f8f9f2 je 0xf8fbdd
00f8f9f8 xor edi edi
00f8f9fa inc edi
00f8f9fb cmp dword ptr [esi + 8] edi
00f8f9fe jl 0xf8fbdd
00f8fa04 movss xmm2 dword ptr [eax]
00f8fa08 movss xmm1 dword ptr [eax + 4]
00f8fa0d mov eax dword ptr [0x129a174]
00f8fa12 mov ecx dword ptr [0x12a2ec0]
00f8fa18 subss xmm2 dword ptr [eax + 8]
00f8fa1d movd xmm0 dword ptr [eax + 0x10]
00f8fa22 subss xmm1 dword ptr [eax + 0xc]
00f8fa27 cvtdq2ps xmm0 xmm0
00f8fa2a mulss xmm2 dword ptr [eax + 4]
00f8fa2f mulss xmm1 dword ptr [eax + 4]
00f8fa34 addss xmm2 xmm0
```

## Acceptance
The per-RVA result in [acceptance-t282.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t282.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-282` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
