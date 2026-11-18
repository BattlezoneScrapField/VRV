# FUN_00fceb23 (0x1eeb23)

- Ticket: T-149
- RVA: `0x1eeb23` / VA: `0xdfeeb23` (image base relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 107 bytes, decoded 107 bytes, 30 instructions
- Body SHA256: `0c2df5ee457a1f03d6405f8d6efff5105630b13fc2d8de4861d532f3b6018ea1`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-149-0x1eeb23.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1eeb23.txt`

<!-- procedure-contracts: 0x1eeb23 -->

## Observed static contract
- Control flow/branches: calls_direct:3, jumps_conditional:1, returns:1
- Direct call/callee targets observed (sample): 0x2f5ba, 0x72e4c, 0x32e3d4
- Direct callers observed (sample): 0x19ee7, 0x19f42, 0x1a13b, 0xb5c5e, 0xb91e4, 0xbb233, 0xbdfdb, 0xbf07f, 0xcc3ad, 0xcd77c, 0x1278cd, 0x12a161
- Mnemonic profile (top): mov:13, call:3, push:2, xor:2, lea:2, and:2, sub:1, test:1, jne:1, pop:1, leave:1, ret:1
- SSE/FPU-related mnemonics observed: none
- Stack/frame memory operands: n/a
- Image immediates referenced (sample): none
- Data refs: 1; string refs: 0; strings (sample): none

This page records capture-bound static evidence only. It does not claim runtime behavior, higher-level game semantics, or GPU/runtime acceptance beyond the retained disassembly/scout facts.

## Disassembly excerpt
```asm
0x001eeb23  push ebp
0x001eeb24  mov ebp, esp
0x001eeb26  sub esp, 0xc
0x001eeb29  mov eax, dword ptr [0x123c034]
0x001eeb2e  xor eax, ebp
0x001eeb30  mov dword ptr [ebp - 4], eax
0x001eeb33  mov dword ptr [ebp - 8], ecx
0x001eeb36  lea edx, [ebp - 0xc]
0x001eeb39  push esi
0x001eeb3a  lea ecx, [ebp - 8]
0x001eeb3d  call 0xe0f5ba
0x001eeb42  mov esi, dword ptr [ebp - 0xc]
0x001eeb45  mov ecx, dword ptr [ebp - 8]
0x001eeb48  mov dword ptr [0xb684bf8], ecx
0x001eeb4e  mov eax, dword ptr [esi*4 + 0xb690c30]
0x001eeb55  test eax, eax
0x001eeb57  jne 0xfceb77
0x001eeb59  call 0x110e3d4
0x001eeb5e  mov dword ptr [esi*4 + 0xb690c30], eax
0x001eeb65  and dword ptr [eax + 4], 0
0x001eeb69  and dword ptr [eax + 0x2e0], 0
0x001eeb70  mov eax, dword ptr [esi*4 + 0xb690c30]
0x001eeb77  mov ecx, dword ptr [eax + 4]
0x001eeb7a  mov dword ptr [esi*4 + 0xb690c30], ecx
0x001eeb81  mov ecx, dword ptr [ebp - 4]
0x001eeb84  xor ecx, ebp
0x001eeb86  pop esi
0x001eeb87  call 0xe52e4c
0x001eeb8c  leave
0x001eeb8d  ret
```

## Limits / uncertainty
- Static reverse-engineering evidence only; no dynamic execution proof in this artifact.
- Semantic naming remains conservative (`FUN_00fceb23`) pending stronger cross-evidence.
- Caller/callee/immediate samples are bounded excerpts; see scout/disassembly for full retained detail.
