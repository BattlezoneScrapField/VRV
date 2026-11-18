# FUN_00fceedc (0x1eeedc)

- Ticket: T-149
- RVA: `0x1eeedc` / VA: `0xdfeeedc` (image base relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 128 bytes, decoded 128 bytes, 48 instructions
- Body SHA256: `d016e2e4ee84fada0aa0cac23097797fa8b5995fdfa26cac8ac251754ff92b5a`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-149-0x1eeedc.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1eeedc.txt`

<!-- procedure-contracts: 0x1eeedc -->

## Observed static contract
- Control flow/branches: calls_direct:1, calls_indirect:4, jumps_conditional:2, returns:1
- Direct call/callee targets observed (sample): 0x72e4c
- Direct callers observed (sample): 0x1ef9a3
- Mnemonic profile (top): mov:14, push:13, call:5, xor:2, lea:2, cmp:2, setne:2, test:2, je:2, pop:2, leave:1, ret:1
- SSE/FPU-related mnemonics observed: none
- Stack/frame memory operands: n/a
- Image immediates referenced (sample): none
- Data refs: 1; string refs: 2; strings (sample): hasChild, hasSibling

This page records capture-bound static evidence only. It does not claim runtime behavior, higher-level game semantics, or GPU/runtime acceptance beyond the retained disassembly/scout facts.

## Disassembly excerpt
```asm
0x001eeedc  push ebp
0x001eeedd  mov ebp, esp
0x001eeedf  push ecx
0x001eeee0  push ecx
0x001eeee1  mov eax, dword ptr [0x123c034]
0x001eeee6  xor eax, ebp
0x001eeee8  mov dword ptr [ebp - 4], eax
0x001eeeeb  push esi
0x001eeeec  mov esi, dword ptr [ebp + 8]
0x001eeeef  push edi
0x001eeef0  mov edi, ecx
0x001eeef2  lea ecx, [ebp - 5]
0x001eeef5  push 0x11b677c
0x001eeefa  mov eax, dword ptr [esi]
0x001eeefc  push 1
0x001eeefe  cmp dword ptr [edi + 0xf4], 0
0x001eef05  push ecx
0x001eef06  mov ecx, esi
0x001eef08  setne byte ptr [ebp - 5]
0x001eef0c  call dword ptr [eax + 0x4c]
0x001eef0f  mov ecx, dword ptr [edi + 0xf4]
0x001eef15  test ecx, ecx
0x001eef17  je 0xfcef1f
0x001eef19  mov eax, dword ptr [ecx]
0x001eef1b  push esi
0x001eef1c  call dword ptr [eax + 0x70]
0x001eef1f  cmp dword ptr [edi + 0xf8], 0
0x001eef26  lea ecx, [ebp - 6]
0x001eef29  mov eax, dword ptr [esi]
0x001eef2b  push 0x11b6788
0x001eef30  push 1
0x001eef32  push ecx
0x001eef33  mov ecx, esi
0x001eef35  setne byte ptr [ebp - 6]
0x001eef39  call dword ptr [eax + 0x4c]
0x001eef3c  mov ecx, dword ptr [edi + 0xf8]
0x001eef42  test ecx, ecx
0x001eef44  je 0xfcef4c
0x001eef46  mov eax, dword ptr [ecx]
0x001eef48  push esi
```

## Limits / uncertainty
- Static reverse-engineering evidence only; no dynamic execution proof in this artifact.
- Semantic naming remains conservative (`FUN_00fceedc`) pending stronger cross-evidence.
- Caller/callee/immediate samples are bounded excerpts; see scout/disassembly for full retained detail.
