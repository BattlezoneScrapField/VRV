# FUN_00f9aad3 (0x1baad3)

- Ticket: T-313
- RVA: `0x1baad3` / VA: `0xf9aad3`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 925 bytes, decoded 925 bytes, 222 instructions
- Body SHA256: `f8933fece5155cbafd507da3dbe1cf6d45bd9fb01f40240b4c6dfcf39a9ce448`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-313-0x1baad3.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1baad3.txt`

<!-- procedure-contracts: 0x1baad3 -->

## Observed static contract
- Direct callees observed: 0x11749 (FUN_00df1749), 0xabb1 (FUN_00deabb1), 0x219706 (FUN_00ff9706), 0xabb1 (FUN_00deabb1), 0x22828 (FUN_00e02828), 0xabb1 (FUN_00deabb1), 0x22828 (FUN_00e02828), 0x271d6b (FUN_01051d6b)
- Direct callers observed (1 total): 0x1bae9c (unnamed)
- Branch census: `{"calls_direct": 13, "calls_indirect": 1, "jumps_conditional": 24, "jumps_direct": 4, "returns": 1}`
- Mnemonic profile: mov:38, movss:31, mulss:24, push:17, call:14, test:11, je:11, cmp:9, movaps:7, addss:7, pop:6, xor:5
- SSE/FPU mnemonics: addss, comiss, divss, movss, mulss, subss
- Stack memory operands: 44
- Image immediates referenced: 0x123c034, 0xf9ae19, 0xf9ae02, 0xdf1749, 0xf9ae02, 0xdeabb1, 0x11fd1d4, 0x1256f00

## Supported behavioral claims
This body a 222-instruction body over 925 retained bytes with 1 observed direct callers. Mnemonic profile: mov:38, movss:31, mulss:24, push:17, call:14, test:11, je:11, cmp:9. Branch census: {"calls_direct": 13, "calls_indirect": 1, "jumps_conditional": 24, "jumps_direct": 4, "returns": 1}. Resolved callees (sample): 0x11749 (FUN_00df1749), 0xabb1 (FUN_00deabb1), 0x219706 (FUN_00ff9706), 0xabb1 (FUN_00deabb1), 0x22828 (FUN_00e02828), 0xabb1 (FUN_00deabb1). Direct callers (sample): 0x1bae9c (unnamed). SSE/FPU mnemonics: addss, comiss, divss, movss, mulss, subss. These are static observations from the retained linear decode of 0x1baad3; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 222 instructions)
```asm
00f9aad3 push ebp
00f9aad4 mov ebp esp
00f9aad6 and esp 0xfffffff8
00f9aad9 sub esp 0x83c
00f9aadf mov eax dword ptr [0x123c034]
00f9aae4 xor eax esp
00f9aae6 mov dword ptr [esp + 0x838] eax
00f9aaed mov eax dword ptr fs:[0x2c]
00f9aaf3 push ebx
00f9aaf4 push esi
00f9aaf5 push edi
00f9aaf6 mov ecx dword ptr [eax]
00f9aaf8 mov eax dword ptr [0xb6da0f0]
00f9aafd cmp eax dword ptr [ecx + 4]
00f9ab03 jg 0xf9ae19
00f9ab09 mov edi dword ptr [0x126d8c8]
00f9ab0f test edi edi
00f9ab11 je 0xf9ae02
00f9ab17 mov ecx edi
00f9ab19 call 0xdf1749
00f9ab1e mov ebx eax
00f9ab20 mov dword ptr [esp + 0x34] ebx
00f9ab24 test ebx ebx
00f9ab26 je 0xf9ae02
00f9ab2c mov ecx edi
00f9ab2e call 0xdeabb1
00f9ab33 movss xmm2 dword ptr [ebx + 0x10]
00f9ab38 xor esi esi
00f9ab3a movaps xmm0 xmm2
00f9ab3d mov dword ptr [esp + 0xc] esi
00f9ab41 mulss xmm0 xmm2
00f9ab45 add eax 0x30
```

## Acceptance
The per-RVA result in [acceptance-t313.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t313.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-313` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
