# FUN_00fcdf7f (0x1edf7f)

- Ticket: T-149
- RVA: `0x1edf7f` / VA: `0xdfedf7f` (image base relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 308 bytes, decoded 308 bytes, 112 instructions
- Body SHA256: `2455dbfd08f6cb46794c5789d1969b6efff51d89f92915625c7b0041315548f5`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-149-0x1edf7f.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1edf7f.txt`

<!-- procedure-contracts: 0x1edf7f -->

## Observed static contract
- Control flow/branches: calls_direct:8, calls_indirect:5, jumps_conditional:8, jumps_direct:1, returns:1
- Direct call/callee targets observed (sample): 0x72e4c, 0x1ee85d, 0x1f0eb1, 0x219bd7, 0x21a755, 0x21a838, 0x21a8aa, 0x32fdeb
- Direct callers observed (sample): none observed
- Mnemonic profile (top): mov:31, push:25, call:13, cmp:6, lea:6, je:5, xor:4, test:3, jne:3, and:3, pop:3, sub:2
- SSE/FPU-related mnemonics observed: none
- Stack/frame memory operands: n/a
- Image immediates referenced (sample): none
- Data refs: 3; string refs: 0; strings (sample): none

This page records capture-bound static evidence only. It does not claim runtime behavior, higher-level game semantics, or GPU/runtime acceptance beyond the retained disassembly/scout facts.

## Disassembly excerpt
```asm
0x001edf7f  push ebp
0x001edf80  mov ebp, esp
0x001edf82  sub esp, 0x1c
0x001edf85  mov eax, dword ptr [0x123c034]
0x001edf8a  xor eax, ebp
0x001edf8c  mov dword ptr [ebp - 4], eax
0x001edf8f  cmp dword ptr [0x12a23cc], 0
0x001edf96  push esi
0x001edf97  mov esi, dword ptr [ebp + 8]
0x001edf9a  je 0xfce0a4
0x001edfa0  push ebx
0x001edfa1  mov ebx, 0x1185e00
0x001edfa6  push edi
0x001edfa7  mov eax, dword ptr [esi]
0x001edfa9  lea ecx, [ebp - 8]
0x001edfac  push ebx
0x001edfad  push 4
0x001edfaf  push ecx
0x001edfb0  mov ecx, esi
0x001edfb2  call dword ptr [eax + 0x94]
0x001edfb8  cmp dword ptr [ebp - 8], 0
0x001edfbc  je 0xfce0a2
0x001edfc2  mov eax, dword ptr [esi]
0x001edfc4  lea ecx, [ebp - 0x14]
0x001edfc7  push ebx
0x001edfc8  push 4
0x001edfca  push ecx
0x001edfcb  mov ecx, esi
0x001edfcd  call dword ptr [eax + 0x60]
0x001edfd0  mov eax, dword ptr [esi]
0x001edfd2  lea ecx, [ebp - 0xc]
0x001edfd5  push ebx
0x001edfd6  push 4
0x001edfd8  push ecx
0x001edfd9  mov ecx, esi
0x001edfdb  call dword ptr [eax + 0x8c]
0x001edfe1  mov eax, dword ptr [esi]
0x001edfe3  lea ecx, [ebp - 0x18]
0x001edfe6  push ebx
0x001edfe7  push 4
```

## Limits / uncertainty
- Static reverse-engineering evidence only; no dynamic execution proof in this artifact.
- Semantic naming remains conservative (`FUN_00fcdf7f`) pending stronger cross-evidence.
- Caller/callee/immediate samples are bounded excerpts; see scout/disassembly for full retained detail.
