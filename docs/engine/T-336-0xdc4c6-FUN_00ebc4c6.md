# FUN_00ebc4c6 (0xdc4c6)

- Ticket: T-336
- RVA: `0xdc4c6` / VA: `0xebc4c6`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 143 bytes, decoded 143 bytes, 43 instructions
- Body SHA256: `dbe48934d9af7faad5d208a0445d20764b04c951685ebf10f152a0cf68a437af`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-336-0xdc4c6.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xdc4c6.txt`

<!-- procedure-contracts: 0xdc4c6 -->

## Observed static contract
- Direct callees observed: 0xb37d (FUN_00deb37d), 0xabb1 (FUN_00deabb1), 0xabb1 (FUN_00deabb1)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 3, "jumps_conditional": 3, "jumps_direct": 3, "returns": 1}`
- Mnemonic profile: mov:9, push:4, pop:4, jmp:3, call:3, movss:3, jne:2, xor:2, subss:2, mulss:2, cmp:1, test:1
- SSE/FPU mnemonics: addss, comiss, movss, mulss, subss
- Stack memory operands: 0
- Image immediates referenced: 0xebc4d9, 0xebc552, 0xdeb37d, 0xebc4f3, 0xebc53e, 0xdeabb1, 0xdeabb1, 0x11fd6a8

## Supported behavioral claims
This body a 43-instruction body over 143 retained bytes with 0 observed direct callers. Mnemonic profile: mov:9, push:4, pop:4, jmp:3, call:3, movss:3, jne:2, xor:2. Branch census: {"calls_direct": 3, "jumps_conditional": 3, "jumps_direct": 3, "returns": 1}. Resolved callees (sample): 0xb37d (FUN_00deb37d), 0xabb1 (FUN_00deabb1), 0xabb1 (FUN_00deabb1). Direct callers (sample): none observed. SSE/FPU mnemonics: addss, comiss, movss, mulss, subss. These are static observations from the retained linear decode of 0xdc4c6; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 43 instructions)
```asm
00ebc4c6 push esi
00ebc4c7 push edi
00ebc4c8 mov edi ecx
00ebc4ca push 0x13
00ebc4cc pop esi
00ebc4cd cmp dword ptr [edi + 0x11c] esi
00ebc4d3 jne 0xebc4d9
00ebc4d5 xor al al
00ebc4d7 jmp 0xebc552
00ebc4d9 mov ecx dword ptr [edi + 0x124]
00ebc4df push ebx
00ebc4e0 call 0xdeb37d
00ebc4e5 mov ebx eax
00ebc4e7 test ebx ebx
00ebc4e9 jne 0xebc4f3
00ebc4eb mov dword ptr [edi + 0x12c] esi
00ebc4f1 jmp 0xebc53e
00ebc4f3 mov ecx ebx
00ebc4f5 call 0xdeabb1
00ebc4fa mov ecx dword ptr [edi + 0x14]
00ebc4fd lea esi [eax + 0x30]
00ebc500 call 0xdeabb1
00ebc505 movss xmm0 dword ptr [eax + 0x30]
00ebc50a movss xmm1 dword ptr [eax + 0x38]
00ebc50f subss xmm0 dword ptr [esi]
00ebc513 subss xmm1 dword ptr [esi + 8]
00ebc518 mulss xmm0 xmm0
00ebc51c mulss xmm1 xmm1
00ebc520 addss xmm1 xmm0
00ebc524 movss xmm0 dword ptr [0x11fd6a8]
00ebc52c comiss xmm0 xmm1
00ebc52f jbe 0xebc542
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
