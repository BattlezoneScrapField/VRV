# FUN_00eafaa5 (0xcfaa5)

- Ticket: T-334
- RVA: `0xcfaa5` / VA: `0xeafaa5`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 598 bytes, decoded 598 bytes, 146 instructions
- Body SHA256: `b88a60ebfe91880df4c4cc16cd1f1a2107ee22a6c1d49d8e0acb07dc52490b91`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-334-0xcfaa5.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xcfaa5.txt`

<!-- procedure-contracts: 0xcfaa5 -->

## Observed static contract
- Direct callees observed: 0xabb1 (FUN_00deabb1), 0xabb1 (FUN_00deabb1), 0x1f10d9 (FUN_00fd10d9), 0x1f10d9 (FUN_00fd10d9), 0x222cc5 (FUN_01002cc5), 0x72e4c (__security_check_cookie)
- Direct callers observed (1 total): 0xcfe18 (FUN_00eafcfb)
- Branch census: `{"calls_direct": 6, "calls_indirect": 3, "jumps_conditional": 5, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:30, movss:24, mulss:19, movaps:10, call:9, push:7, subss:7, addss:6, comiss:5, pop:5, xor:3, minss:3
- SSE/FPU mnemonics: addss, comiss, cvtps2pd, minss, movsd, movss, mulss, subss
- Stack memory operands: 25
- Image immediates referenced: 0x123c034, 0xdeabb1, 0xdeabb1, 0x11fd330, 0x11fd15c, 0x11fd1d4, 0x11fd808, 0xeafbd0

## Supported behavioral claims
This body a 146-instruction body over 598 retained bytes with 1 observed direct callers. Mnemonic profile: mov:30, movss:24, mulss:19, movaps:10, call:9, push:7, subss:7, addss:6. Branch census: {"calls_direct": 6, "calls_indirect": 3, "jumps_conditional": 5, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0xabb1 (FUN_00deabb1), 0xabb1 (FUN_00deabb1), 0x1f10d9 (FUN_00fd10d9), 0x1f10d9 (FUN_00fd10d9), 0x222cc5 (FUN_01002cc5), 0x72e4c (__security_check_cookie). Direct callers (sample): 0xcfe18 (FUN_00eafcfb). SSE/FPU mnemonics: addss, comiss, cvtps2pd, minss, movsd, movss, mulss, subss. These are static observations from the retained linear decode of 0xcfaa5; no runtime behavior is claimed.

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
00eafaa5 push ebp
00eafaa6 mov ebp esp
00eafaa8 sub esp 0x2c
00eafaab mov eax dword ptr [0x123c034]
00eafab0 xor eax ebp
00eafab2 mov dword ptr [ebp - 4] eax
00eafab5 push ebx
00eafab6 push esi
00eafab7 push edi
00eafab8 mov edi ecx
00eafaba mov ecx dword ptr [edi + 0x14]
00eafabd mov eax dword ptr [ecx]
00eafabf call dword ptr [eax + 0x88]
00eafac5 mov ecx dword ptr [edi + 0xb4]
00eafacb mov esi eax
00eafacd call 0xdeabb1
00eafad2 mov ecx dword ptr [edi + 0x14]
00eafad5 mov ebx eax
00eafad7 call 0xdeabb1
00eafadc movss xmm3 dword ptr [ebx + 0x30]
00eafae1 mov edx eax
00eafae3 mov eax dword ptr [edi + 0x14]
00eafae6 movss xmm1 dword ptr [ebx + 0x34]
00eafaeb movss xmm2 dword ptr [ebx + 0x38]
00eafaf0 subss xmm3 dword ptr [edx + 0x30]
00eafaf5 subss xmm1 dword ptr [edx + 0x34]
00eafafa movss xmm5 dword ptr [eax + 0x54]
00eafaff subss xmm2 dword ptr [edx + 0x38]
00eafb04 movss xmm4 dword ptr [eax + 0x74]
00eafb09 movaps xmm0 xmm3
00eafb0c mulss xmm0 dword ptr [eax + 0x50]
00eafb11 mulss xmm5 xmm1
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
