# FUN_00ea74eb (0xc74eb)

- Ticket: T-602
- RVA: `0xc74eb` / VA: `0xea74eb`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 3332 bytes, decoded 3332 bytes, 733 instructions
- Body SHA256: `67d1e7874100a5476e3c547a1e8013802ee6d113cf5ed69529e303d5acd6118a`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-602-0xc74eb.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xc74eb.txt`

<!-- procedure-contracts: 0xc74eb -->

## Observed static contract
- Direct callees observed: 0xabb1 (FUN_00deabb1), 0xc8c33 (FUN_00ea8c33), 0xc8c12 (FUN_00ea8c12), 0x140a1d (FUN_00f20a1d), 0x271b54 (FUN_01051b54), 0x271d6b (FUN_01051d6b), 0xf113 (FUN_00def113), 0xf113 (FUN_00def113)
- Direct callers observed (3 total): 0xc8904 (FUN_00ea8826), 0xc8d16 (FUN_00ea8c97), 0xc8d7f (FUN_00ea8d2f)
- Branch census: `{"calls_direct": 23, "calls_indirect": 7, "jumps_conditional": 36, "jumps_direct": 16, "returns": 1}`
- Mnemonic profile: movss:223, mulss:77, addss:54, mov:47, subss:40, movaps:40, call:30, push:22, lea:19, comiss:17, jmp:16, je:14
- SSE/FPU mnemonics: addss, comiss, cvtps2pd, divss, maxss, minss, movsd, movss, mulss, subss
- Stack memory operands: 239
- Image immediates referenced: 0x123c034, 0xea7527, 0xdeabb1, 0xea8c33, 0xea75ab, 0xea75ab, 0xea81db, 0xea8c12

## Supported behavioral claims
A 733-instruction body over 3332 retained bytes with 3 observed direct callers. Mnemonic profile: movss:223, mulss:77, addss:54, mov:47, subss:40, movaps:40, call:30, push:22, lea:19, comiss:17, jmp:16, je:14. Branch census: {"calls_direct": 23, "calls_indirect": 7, "jumps_conditional": 36, "jumps_direct": 16, "returns": 1}. Resolved callees (sample): 0xabb1 (FUN_00deabb1), 0xc8c33 (FUN_00ea8c33), 0xc8c12 (FUN_00ea8c12), 0x140a1d (FUN_00f20a1d), 0x271b54 (FUN_01051b54), 0x271d6b (FUN_01051d6b). Direct callers (sample): 0xc8904 (FUN_00ea8826), 0xc8d16 (FUN_00ea8c97), 0xc8d7f (FUN_00ea8d2f). SSE/FPU mnemonics: addss, comiss, cvtps2pd, divss, maxss, minss, movsd, movss, mulss, subss. These are static observations from the retained linear decode of 0xc74eb; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 733 instructions)
```asm
00ea74eb push ebp
00ea74ec mov ebp esp
00ea74ee and esp 0xfffffff8
00ea74f1 sub esp 0x88
00ea74f7 mov eax dword ptr [0x123c034]
00ea74fc xor eax esp
00ea74fe mov dword ptr [esp + 0x84] eax
00ea7505 push esi
00ea7506 push edi
00ea7507 mov edi edx
00ea7509 mov esi ecx
00ea750b xor edx edx
00ea750d mov dword ptr [esp + 0x64] edx
00ea7511 cmp byte ptr [ebp + 8] dl
00ea7514 jne 0xea7527
00ea7516 call 0xdeabb1
00ea751b and dword ptr [esi + 0x718] 0
00ea7522 xor edx edx
00ea7524 mov byte ptr [edi + 0x24] dl
00ea7527 movss xmm0 dword ptr [edi + 4]
00ea752c lea eax [esi + 0x80]
00ea7532 movss xmm1 dword ptr [eax]
00ea7536 mov ecx esi
00ea7538 movss xmm3 dword ptr [eax + 8]
00ea753d subss xmm0 xmm1
00ea7541 movss xmm2 dword ptr [edi + 8]
00ea7546 movss dword ptr [esp + 0x68] xmm1
00ea754c movaps xmm1 xmm2
00ea754f subss xmm1 xmm3
00ea7553 movss dword ptr [esp + 0x6c] xmm3
00ea7559 mulss xmm0 xmm0
00ea755d mulss xmm1 xmm1
```

## Acceptance
The per-RVA result in [acceptance-t602.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t602.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-602` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
