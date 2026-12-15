# FUN_00eaf7b3 (0xcf7b3)

- Ticket: T-334
- RVA: `0xcf7b3` / VA: `0xeaf7b3`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 470 bytes, decoded 470 bytes, 117 instructions
- Body SHA256: `3c98975d3b028036bb60322104b644343c22161c2a0d68643de5287b5e4151bb`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-334-0xcf7b3.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xcf7b3.txt`

<!-- procedure-contracts: 0xcf7b3 -->

## Observed static contract
- Direct callees observed: 0xe8d2c (FUN_00ec8d2c), 0xde77 (FUN_00dede77), 0x1a0030 (FUN_00f80030), 0xde77 (FUN_00dede77), 0x1a0030 (FUN_00f80030), 0xabb1 (FUN_00deabb1), 0xde77 (FUN_00dede77), 0x1a0030 (FUN_00f80030)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 14, "calls_indirect": 2, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: mov:21, push:19, call:16, movss:11, lea:9, pop:6, mulss:5, addss:4, xor:3, add:3, subss:3, cvtps2pd:3
- SSE/FPU mnemonics: addss, cvtdq2ps, cvtps2pd, movsd, movss, mulss, subss
- Stack memory operands: 18
- Image immediates referenced: 0x123c034, 0xec8d2c, 0x118c1fc, 0x118c1f0, 0x118c208, 0xdede77, 0x124a498, 0x124a494

## Supported behavioral claims
This body a 117-instruction body over 470 retained bytes with 0 observed direct callers. Mnemonic profile: mov:21, push:19, call:16, movss:11, lea:9, pop:6, mulss:5, addss:4. Branch census: {"calls_direct": 14, "calls_indirect": 2, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0xe8d2c (FUN_00ec8d2c), 0xde77 (FUN_00dede77), 0x1a0030 (FUN_00f80030), 0xde77 (FUN_00dede77), 0x1a0030 (FUN_00f80030), 0xabb1 (FUN_00deabb1). Direct callers (sample): none observed. SSE/FPU mnemonics: addss, cvtdq2ps, cvtps2pd, movsd, movss, mulss, subss. These are static observations from the retained linear decode of 0xcf7b3; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 117 instructions)
```asm
00eaf7b3 push ebp
00eaf7b4 mov ebp esp
00eaf7b6 and esp 0xfffffff8
00eaf7b9 sub esp 0x218
00eaf7bf mov eax dword ptr [0x123c034]
00eaf7c4 xor eax esp
00eaf7c6 mov dword ptr [esp + 0x214] eax
00eaf7cd push esi
00eaf7ce push edi
00eaf7cf mov edi ecx
00eaf7d1 call 0xec8d2c
00eaf7d6 mov eax dword ptr [edi + 0x14]
00eaf7d9 mov ecx 0x118c1fc
00eaf7de mov edx 0x118c1f0
00eaf7e3 cmp dword ptr [eax + 0x590] 2
00eaf7ea lea eax [esp + 0x18]
00eaf7ee cmovne edx ecx
00eaf7f1 push edx
00eaf7f2 push 0x118c208
00eaf7f7 push eax
00eaf7f8 call 0xdede77
00eaf7fd mov edx dword ptr [0x124a498]
00eaf803 lea ecx [esp + 0x24]
00eaf807 add esp 0xc
00eaf80a xor esi esi
00eaf80c push esi
00eaf80d push dword ptr [0x124a494]
00eaf813 call 0xf80030
00eaf818 movd xmm0 dword ptr [edi + 0xd4]
00eaf820 mov eax dword ptr [0x12a8e18]
00eaf825 cvtdq2ps xmm0 xmm0
00eaf828 subss xmm0 dword ptr [eax + 0xb0]
```

## Acceptance
The per-RVA result in [acceptance-t334.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t334.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-334` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
