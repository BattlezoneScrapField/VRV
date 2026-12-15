# FUN_00ec40aa (0xe40aa)

- Ticket: T-336
- RVA: `0xe40aa` / VA: `0xec40aa`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 182 bytes, decoded 182 bytes, 46 instructions
- Body SHA256: `1889935bebfdd0358238fb939f7fa2e1231bc79b22348b07b5f24f35251c339e`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-336-0xe40aa.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xe40aa.txt`

<!-- procedure-contracts: 0xe40aa -->

## Observed static contract
- Direct callees observed: 0x22218c (FUN_0100218c), 0x22218c (FUN_0100218c)
- Direct callers observed (1 total): 0xe8a0e (FUN_00ec88a1)
- Branch census: `{"calls_direct": 2, "returns": 1}`
- Mnemonic profile: movss:7, push:6, mov:6, addss:5, mulss:3, pop:3, and:2, movd:2, cvtdq2pd:2, shr:2, addsd:2, cvtpd2ps:2
- SSE/FPU mnemonics: addsd, addss, movss, mulss
- Stack memory operands: 5
- Image immediates referenced: 0x11fd1d4, 0x11ff0c0, 0x100218c, 0x11ff0c0, 0x11fd5b0, 0x100218c

## Supported behavioral claims
This body a 46-instruction body over 182 retained bytes with 1 observed direct callers. Mnemonic profile: movss:7, push:6, mov:6, addss:5, mulss:3, pop:3, and:2, movd:2. Branch census: {"calls_direct": 2, "returns": 1}. Resolved callees (sample): 0x22218c (FUN_0100218c), 0x22218c (FUN_0100218c). Direct callers (sample): 0xe8a0e (FUN_00ec88a1). SSE/FPU mnemonics: addsd, addss, movss, mulss. These are static observations from the retained linear decode of 0xe40aa; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 46 instructions)
```asm
00ec40aa push ebp
00ec40ab mov ebp esp
00ec40ad push ecx
00ec40ae push ecx
00ec40af mov eax dword ptr [0x12a8e18]
00ec40b4 push ebx
00ec40b5 push esi
00ec40b6 push edi
00ec40b7 mov edi ecx
00ec40b9 movss dword ptr [ebp - 4] xmm1
00ec40be movss xmm1 dword ptr [eax + 0xb0]
00ec40c6 mov ebx edx
00ec40c8 mulss xmm1 dword ptr [0x11fd1d4]
00ec40d0 mov esi dword ptr [edi + 0x2e0]
00ec40d6 and esi 0xfffff
00ec40dc movss dword ptr [ebp - 8] xmm1
00ec40e1 movd xmm0 esi
00ec40e5 cvtdq2pd xmm0 xmm0
00ec40e9 shr esi 0x1f
00ec40ec addsd xmm0 qword ptr [esi*8 + 0x11ff0c0]
00ec40f5 cvtpd2ps xmm0 xmm0
00ec40f9 addss xmm0 xmm1
00ec40fd call 0x100218c
00ec4102 mulss xmm0 dword ptr [ebp - 4]
00ec4107 movss xmm1 dword ptr [ebx]
00ec410b addss xmm1 xmm0
00ec410f movss dword ptr [ebx] xmm1
00ec4113 mov eax dword ptr [edi + 0x2e0]
00ec4119 and eax 0xfffff
00ec411e movd xmm0 eax
00ec4122 cvtdq2pd xmm0 xmm0
00ec4126 shr eax 0x1f
```

## Acceptance
The per-RVA result in [acceptance-t336.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t336.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-336` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
