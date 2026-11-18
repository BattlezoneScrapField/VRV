# FUN_00fd0ae5 (0x1f0ae5)

- Ticket: T-149
- RVA: `0x1f0ae5` / VA: `0xdff0ae5` (image base relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 614 bytes, decoded 614 bytes, 168 instructions
- Body SHA256: `ef904b7c89c43567079e913960ee6c0f8146ad859908fc40d0e70a08aa668bff`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-149-0x1f0ae5.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1f0ae5.txt`

<!-- procedure-contracts: 0x1f0ae5 -->

## Observed static contract
- Control flow/branches: calls_direct:11, calls_indirect:4, jumps_conditional:15, jumps_direct:3, returns:1
- Direct call/callee targets observed (sample): 0x2b75b0, 0x2b8e10, 0x2bbdc0, 0x2f699, 0x2f7a6, 0x72e4c, 0x1ee40f, 0x2c8fa0
- Direct callers observed (sample): 0xfbb31
- Mnemonic profile (top): mov:62, push:18, call:15, cmp:8, movss:7, je:6, test:6, lea:6, subss:5, jne:5, pop:4, and:3
- SSE/FPU-related mnemonics observed: none
- Stack/frame memory operands: n/a
- Image immediates referenced (sample): none
- Data refs: 8; string refs: 0; strings (sample): none

This page records capture-bound static evidence only. It does not claim runtime behavior, higher-level game semantics, or GPU/runtime acceptance beyond the retained disassembly/scout facts.

## Disassembly excerpt
```asm
0x001f0ae5  push ebx
0x001f0ae6  mov ebx, esp
0x001f0ae8  push ecx
0x001f0ae9  push ecx
0x001f0aea  and esp, 0xfffffff8
0x001f0aed  add esp, 4
0x001f0af0  push ebp
0x001f0af1  mov ebp, dword ptr [ebx + 4]
0x001f0af4  mov dword ptr [esp + 4], ebp
0x001f0af8  mov ebp, esp
0x001f0afa  sub esp, 0x30
0x001f0afd  mov eax, dword ptr [0x123c034]
0x001f0b02  xor eax, ebp
0x001f0b04  mov dword ptr [ebp - 4], eax
0x001f0b07  push esi
0x001f0b08  push edi
0x001f0b09  xor edi, edi
0x001f0b0b  mov dword ptr [ebp - 0x24], ecx
0x001f0b0e  mov dword ptr [0x1257094], edi
0x001f0b14  mov eax, edi
0x001f0b16  mov dword ptr [ebp - 0x20], edi
0x001f0b19  mov edx, dword ptr [0x12a23cc]
0x001f0b1f  mov dword ptr [ebp - 0x2c], edx
0x001f0b22  mov esi, dword ptr [eax + edx + 4]
0x001f0b26  jmp 0xfd0bc6
0x001f0b2b  cmp dword ptr [ecx + 0x2e0], edi
0x001f0b31  je 0xfd0bc3
0x001f0b37  cmp dword ptr [ecx + 0x150], edi
0x001f0b3d  je 0xfd0bc3
0x001f0b43  call 0x1098e10
0x001f0b48  mov ecx, dword ptr [ebp - 0x24]
0x001f0b4b  movss xmm0, dword ptr [eax + 0x30]
0x001f0b50  subss xmm0, dword ptr [ecx + 0xc0]
0x001f0b58  movss xmm1, dword ptr [eax + 0x34]
0x001f0b5d  subss xmm1, dword ptr [ecx + 0xc4]
0x001f0b65  mulss xmm0, dword ptr [ecx + 0xb0]
0x001f0b6d  mulss xmm1, dword ptr [ecx + 0xb4]
0x001f0b75  addss xmm1, xmm0
0x001f0b79  movss xmm0, dword ptr [eax + 0x38]
0x001f0b7e  subss xmm0, dword ptr [ecx + 0xc8]
```

## Limits / uncertainty
- Static reverse-engineering evidence only; no dynamic execution proof in this artifact.
- Semantic naming remains conservative (`FUN_00fd0ae5`) pending stronger cross-evidence.
- Caller/callee/immediate samples are bounded excerpts; see scout/disassembly for full retained detail.
