# FUN_00ea8f1a (0xc8f1a)

- Ticket: T-332
- RVA: `0xc8f1a` / VA: `0xea8f1a`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 317 bytes, decoded 317 bytes, 76 instructions
- Body SHA256: `a105aa29f6790d4d885636ddcf0ec25b3362172304ed30344658888d7897c4f0`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-332-0xc8f1a.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xc8f1a.txt`

<!-- procedure-contracts: 0xc8f1a -->

## Observed static contract
- Direct callees observed: 0xabb1 (FUN_00deabb1), 0x1346e8 (FUN_00f146e8), 0x13462c (FUN_00f1462c), 0x134769 (FUN_00f14769), 0xc90dc (FUN_00ea90dc), 0xe7be5 (FUN_00ec7be5), 0xe7a4c (FUN_00ec7a4c), 0xe8aff (FUN_00ec8aff)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 8, "jumps_conditional": 7, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:28, call:8, push:5, movss:4, cmp:3, je:3, mulss:3, pop:3, subss:2, addss:2, test:2, dec:1
- SSE/FPU mnemonics: addss, comiss, cvttss2si, movss, mulss, subss
- Stack memory operands: 0
- Image immediates referenced: 0xea9055, 0xea9054, 0xdeabb1, 0xea8f7e, 0x11fd5d8, 0xea904a, 0xea9053, 0xf146e8

## Supported behavioral claims
This body a 76-instruction body over 317 retained bytes with 0 observed direct callers. Mnemonic profile: mov:28, call:8, push:5, movss:4, cmp:3, je:3, mulss:3, pop:3. Branch census: {"calls_direct": 8, "jumps_conditional": 7, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0xabb1 (FUN_00deabb1), 0x1346e8 (FUN_00f146e8), 0x13462c (FUN_00f1462c), 0x134769 (FUN_00f14769), 0xc90dc (FUN_00ea90dc), 0xe7be5 (FUN_00ec7be5). Direct callers (sample): none observed. SSE/FPU mnemonics: addss, comiss, cvttss2si, movss, mulss, subss. These are static observations from the retained linear decode of 0xc8f1a; no runtime behavior is claimed.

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
00ea8f1a push esi
00ea8f1b mov esi ecx
00ea8f1d mov eax dword ptr [esi + 0x11c]
00ea8f23 cmp eax 0x13
00ea8f26 je 0xea9055
00ea8f2c mov ecx dword ptr [esi + 0x14]
00ea8f2f dec eax
00ea8f30 push ebx
00ea8f31 mov ebx dword ptr [ecx + 0x478]
00ea8f37 sub eax 1
00ea8f3a jne 0xea9054
00ea8f40 call 0xdeabb1
00ea8f45 movss xmm0 dword ptr [eax + 0x30]
00ea8f4a movss xmm1 dword ptr [eax + 0x38]
00ea8f4f subss xmm1 dword ptr [esi + 0x17c]
00ea8f57 subss xmm0 dword ptr [esi + 0x174]
00ea8f5f mov eax dword ptr [0x12a8e18]
00ea8f64 mulss xmm1 xmm1
00ea8f68 mov eax dword ptr [eax + 0x60]
00ea8f6b mulss xmm0 xmm0
00ea8f6f addss xmm1 xmm0
00ea8f73 cmp eax dword ptr [esi + 0x180]
00ea8f79 jle 0xea8f7e
00ea8f7b xorps xmm1 xmm1
00ea8f7e movss xmm0 dword ptr [0x11fd5d8]
00ea8f86 comiss xmm0 xmm1
00ea8f89 push edi
00ea8f8a jbe 0xea904a
00ea8f90 mov eax dword ptr [esi + 0x14]
00ea8f93 mov edi dword ptr [eax + 0x4b8]
00ea8f99 test edi edi
00ea8f9b je 0xea9053
```

## Acceptance
The per-RVA result in [acceptance-t332.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t332.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-332` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
