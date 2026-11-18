# FUN_00fcf93e (0x1ef93e)

- Ticket: T-149
- RVA: `0x1ef93e` / VA: `0xdfef93e` (image base relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 122 bytes, decoded 122 bytes, 47 instructions
- Body SHA256: `e9ddf3ee964db8d3978e0fa25dec92f597025b669d6ce2ed0f80936bf7d8ed62`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-149-0x1ef93e.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1ef93e.txt`

<!-- procedure-contracts: 0x1ef93e -->

## Observed static contract
- Control flow/branches: calls_direct:4, calls_indirect:1, returns:1
- Direct call/callee targets observed (sample): 0x72e4c, 0x1ee85d, 0x1eeedc, 0x32fdeb
- Direct callers observed (sample): 0x1efbbf
- Mnemonic profile (top): push:13, mov:13, call:5, and:3, lea:3, sub:2, xor:2, pop:2, shl:1, add:1, leave:1, ret:1
- SSE/FPU-related mnemonics observed: none
- Stack/frame memory operands: n/a
- Image immediates referenced (sample): none
- Data refs: 1; string refs: 1; strings (sample): count

This page records capture-bound static evidence only. It does not claim runtime behavior, higher-level game semantics, or GPU/runtime acceptance beyond the retained disassembly/scout facts.

## Disassembly excerpt
```asm
0x001ef93e  push ebp
0x001ef93f  mov ebp, esp
0x001ef941  sub esp, 0xc
0x001ef944  mov eax, dword ptr [0x123c034]
0x001ef949  xor eax, ebp
0x001ef94b  mov dword ptr [ebp - 4], eax
0x001ef94e  and dword ptr [ebp - 0xc], 0
0x001ef952  lea eax, [ebp - 0xc]
0x001ef955  push esi
0x001ef956  mov esi, dword ptr [ebp + 8]
0x001ef959  push edi
0x001ef95a  push ecx
0x001ef95b  push eax
0x001ef95c  push ecx
0x001ef95d  mov edi, ecx
0x001ef95f  call 0xfce85d
0x001ef964  and dword ptr [ebp - 8], 0
0x001ef968  mov eax, 0xb674bfb
0x001ef96d  and eax, 0xfffffffc
0x001ef970  mov edx, 0xb674bf8
0x001ef975  push ecx
0x001ef976  sub eax, edx
0x001ef978  lea ecx, [ebp - 8]
0x001ef97b  push eax
0x001ef97c  mov eax, dword ptr [ebp - 0xc]
0x001ef97f  shl eax, 2
0x001ef982  push eax
0x001ef983  call 0x110fdeb
0x001ef988  add esp, 0xc
0x001ef98b  mov dword ptr [ebp - 8], eax
0x001ef98e  mov eax, dword ptr [esi]
0x001ef990  lea ecx, [ebp - 8]
0x001ef993  push 0x1185d5c
0x001ef998  push 4
0x001ef99a  push ecx
0x001ef99b  mov ecx, esi
0x001ef99d  call dword ptr [eax + 0x3c]
0x001ef9a0  push esi
0x001ef9a1  mov ecx, edi
0x001ef9a3  call 0xfceedc
```

## Limits / uncertainty
- Static reverse-engineering evidence only; no dynamic execution proof in this artifact.
- Semantic naming remains conservative (`FUN_00fcf93e`) pending stronger cross-evidence.
- Caller/callee/immediate samples are bounded excerpts; see scout/disassembly for full retained detail.
