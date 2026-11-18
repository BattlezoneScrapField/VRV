# FUN_00fcec94 (0x1eec94)

- Ticket: T-149
- RVA: `0x1eec94` / VA: `0xdfeec94` (image base relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 145 bytes, decoded 145 bytes, 49 instructions
- Body SHA256: `28c45c23cc48197c6946b7552817485c29ae76e8f847b66f996ec0277216253f`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-149-0x1eec94.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1eec94.txt`

<!-- procedure-contracts: 0x1eec94 -->

## Observed static contract
- Control flow/branches: calls_direct:3, calls_indirect:2, jumps_conditional:4, returns:1
- Direct call/callee targets observed (sample): 0x72e4c, 0x2b75b0, 0x2bbdc0
- Direct callers observed (sample): 0x1ba7fb
- Mnemonic profile (top): mov:17, push:8, call:5, je:3, lea:3, xor:2, test:2, cmp:2, pop:2, sub:1, jne:1, and:1
- SSE/FPU-related mnemonics observed: none
- Stack/frame memory operands: n/a
- Image immediates referenced (sample): none
- Data refs: 1; string refs: 0; strings (sample): none

This page records capture-bound static evidence only. It does not claim runtime behavior, higher-level game semantics, or GPU/runtime acceptance beyond the retained disassembly/scout facts.

## Disassembly excerpt
```asm
0x001eec94  push ebp
0x001eec95  mov ebp, esp
0x001eec97  sub esp, 0x18
0x001eec9a  mov eax, dword ptr [0x123c034]
0x001eec9f  xor eax, ebp
0x001eeca1  mov dword ptr [ebp - 4], eax
0x001eeca4  push esi
0x001eeca5  push edi
0x001eeca6  mov edi, edx
0x001eeca8  test edi, edi
0x001eecaa  je 0xfced17
0x001eecac  cmp dword ptr [edi + 0x150], 0
0x001eecb3  je 0xfced17
0x001eecb5  test byte ptr [edi + 0x2e8], 0x10
0x001eecbc  jne 0xfced17
0x001eecbe  mov ecx, dword ptr [0x129a0e8]
0x001eecc4  push edi
0x001eecc5  call 0x109bdc0
0x001eecca  cmp eax, 0x40
0x001eeccd  je 0xfced17
0x001eeccf  lea ecx, [ebp - 0x18]
0x001eecd2  call 0x10975b0
0x001eecd7  mov eax, dword ptr [edi + 0x2e8]
0x001eecdd  lea esi, [edi + 0x25c]
0x001eece3  and eax, 0xf
0x001eece6  push esi
0x001eece7  push ecx
0x001eece8  mov ecx, edi
0x001eecea  mov eax, dword ptr [eax*4 + 0x16ae4e0]
0x001eecf1  mov dword ptr [ebp - 0xc], eax
0x001eecf4  mov eax, dword ptr [edi + 0x154]
0x001eecfa  mov dword ptr [ebp - 0x10], eax
0x001eecfd  mov eax, dword ptr [edi]
0x001eecff  call dword ptr [eax + 0x2c]
0x001eed02  mov eax, dword ptr [edi + 0x154]
0x001eed08  lea ecx, [ebp - 0x18]
0x001eed0b  mov dword ptr [ebp - 0x10], eax
0x001eed0e  mov eax, dword ptr [edi]
0x001eed10  push esi
0x001eed11  push ecx
```

## Limits / uncertainty
- Static reverse-engineering evidence only; no dynamic execution proof in this artifact.
- Semantic naming remains conservative (`FUN_00fcec94`) pending stronger cross-evidence.
- Caller/callee/immediate samples are bounded excerpts; see scout/disassembly for full retained detail.
