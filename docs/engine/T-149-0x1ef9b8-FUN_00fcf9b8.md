# FUN_00fcf9b8 (0x1ef9b8)

- Ticket: T-149
- RVA: `0x1ef9b8` / VA: `0xdfef9b8` (image base relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 140 bytes, decoded 140 bytes, 54 instructions
- Body SHA256: `cde853b08faeaaa97b4f8614c116205b2edf6c087e11f4ec236645dadcbb2972`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-149-0x1ef9b8.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1ef9b8.txt`

<!-- procedure-contracts: 0x1ef9b8 -->

## Observed static contract
- Control flow/branches: calls_direct:5, calls_indirect:1, jumps_conditional:1, jumps_direct:1, returns:1
- Direct call/callee targets observed (sample): 0x72e4c, 0x1ee85d, 0x1eef5c, 0x21a838, 0x32fdeb
- Direct callers observed (sample): 0x1efca1
- Mnemonic profile (top): push:14, mov:14, call:6, and:3, lea:3, pop:3, sub:2, xor:2, shl:1, add:1, cmp:1, jne:1
- SSE/FPU-related mnemonics observed: none
- Stack/frame memory operands: n/a
- Image immediates referenced (sample): none
- Data refs: 2; string refs: 0; strings (sample): none

This page records capture-bound static evidence only. It does not claim runtime behavior, higher-level game semantics, or GPU/runtime acceptance beyond the retained disassembly/scout facts.

## Disassembly excerpt
```asm
0x001ef9b8  push ebp
0x001ef9b9  mov ebp, esp
0x001ef9bb  sub esp, 0x10
0x001ef9be  mov eax, dword ptr [0x123c034]
0x001ef9c3  xor eax, ebp
0x001ef9c5  mov dword ptr [ebp - 4], eax
0x001ef9c8  and dword ptr [ebp - 8], 0
0x001ef9cc  lea eax, [ebp - 8]
0x001ef9cf  push ebx
0x001ef9d0  push esi
0x001ef9d1  push edi
0x001ef9d2  mov edi, dword ptr [ebp + 8]
0x001ef9d5  mov ebx, ecx
0x001ef9d7  push ecx
0x001ef9d8  push eax
0x001ef9d9  push ecx
0x001ef9da  call 0xfce85d
0x001ef9df  and dword ptr [ebp - 0x10], 0
0x001ef9e3  mov eax, 0xb674bfb
0x001ef9e8  and eax, 0xfffffffc
0x001ef9eb  mov edx, 0xb674bf8
0x001ef9f0  push ecx
0x001ef9f1  sub eax, edx
0x001ef9f3  lea ecx, [ebp - 0x10]
0x001ef9f6  push eax
0x001ef9f7  mov eax, dword ptr [ebp - 8]
0x001ef9fa  shl eax, 2
0x001ef9fd  push eax
0x001ef9fe  call 0x110fdeb
0x001efa03  mov edx, dword ptr [edi]
0x001efa05  add esp, 0xc
0x001efa08  mov esi, eax
0x001efa0a  mov ecx, edi
0x001efa0c  lea eax, [ebp - 0xc]
0x001efa0f  push 0x1185e00
0x001efa14  push 4
0x001efa16  push eax
0x001efa17  call dword ptr [edx + 0x94]
0x001efa1d  cmp esi, dword ptr [ebp - 0xc]
0x001efa20  jne 0xfcfa2c
```

## Limits / uncertainty
- Static reverse-engineering evidence only; no dynamic execution proof in this artifact.
- Semantic naming remains conservative (`FUN_00fcf9b8`) pending stronger cross-evidence.
- Caller/callee/immediate samples are bounded excerpts; see scout/disassembly for full retained detail.
