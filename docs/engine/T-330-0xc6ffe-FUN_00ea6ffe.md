# FUN_00ea6ffe (0xc6ffe)

- Ticket: T-330
- RVA: `0xc6ffe` / VA: `0xea6ffe`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 270 bytes, decoded 270 bytes, 76 instructions
- Body SHA256: `fdfc29280b4b3b98bd66524bdbaff2dc2f9813d94d88c2f26636b084dcc978d4`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-330-0xc6ffe.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xc6ffe.txt`

<!-- procedure-contracts: 0xc6ffe -->

## Observed static contract
- Direct callees observed: 0xde77 (FUN_00dede77), 0x1a0030 (FUN_00f80030), 0xe8d2c (FUN_00ec8d2c), 0xf549 (FUN_00def549), 0xf549 (FUN_00def549), 0xf113 (FUN_00def113), 0x24ccfb (FUN_0102ccfb), 0x72e4c (__security_check_cookie)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 8, "jumps_conditional": 4, "returns": 1}`
- Mnemonic profile: mov:16, push:10, call:8, movss:7, cmp:4, pop:4, xor:3, sub:2, lea:2, movd:2, cvtdq2ps:2, mulss:2
- SSE/FPU mnemonics: cvtdq2ps, cvtps2pd, movsd, movss, mulss
- Stack memory operands: 8
- Image immediates referenced: 0x123c034, 0x118a590, 0xdede77, 0x124a498, 0x124a494, 0xf80030, 0xec8d2c, 0xea70f7

## Supported behavioral claims
This body a 76-instruction body over 270 retained bytes with 0 observed direct callers. Mnemonic profile: mov:16, push:10, call:8, movss:7, cmp:4, pop:4, xor:3, sub:2. Branch census: {"calls_direct": 8, "jumps_conditional": 4, "returns": 1}. Resolved callees (sample): 0xde77 (FUN_00dede77), 0x1a0030 (FUN_00f80030), 0xe8d2c (FUN_00ec8d2c), 0xf549 (FUN_00def549), 0xf549 (FUN_00def549), 0xf113 (FUN_00def113). Direct callers (sample): none observed. SSE/FPU mnemonics: cvtdq2ps, cvtps2pd, movsd, movss, mulss. These are static observations from the retained linear decode of 0xc6ffe; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 76 instructions)
```asm
00ea6ffe push ebp
00ea6fff mov ebp esp
00ea7001 and esp 0xfffffff8
00ea7004 sub esp 0x20c
00ea700a mov eax dword ptr [0x123c034]
00ea700f xor eax esp
00ea7011 mov dword ptr [esp + 0x208] eax
00ea7018 mov eax dword ptr [0x12a8e18]
00ea701d push ebx
00ea701e push esi
00ea701f mov esi ecx
00ea7021 movss xmm1 dword ptr [eax + 0xcc]
00ea7029 lea eax [esp + 0xc]
00ea702d push edi
00ea702e sub esp 0x10
00ea7031 movd xmm0 dword ptr [esi + 0x170]
00ea7039 cvtdq2ps xmm0 xmm0
00ea703c mulss xmm0 xmm1
00ea7040 cvtps2pd xmm0 xmm0
00ea7043 movsd qword ptr [esp + 8] xmm0
00ea7049 movd xmm0 dword ptr [esi + 0xd4]
00ea7051 cvtdq2ps xmm0 xmm0
00ea7054 mulss xmm0 xmm1
00ea7058 cvtps2pd xmm0 xmm0
00ea705b movsd qword ptr [esp] xmm0
00ea7060 push 0x118a590
00ea7065 push eax
00ea7066 call 0xdede77
00ea706b mov edx dword ptr [0x124a498]
00ea7071 lea ecx [esp + 0x28]
00ea7075 push 0
00ea7077 push dword ptr [0x124a494]
```

## Acceptance
The per-RVA result in [acceptance-t330.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t330.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-330` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
