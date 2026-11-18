# FUN_00fce0b3 (0x1ee0b3)

- Ticket: T-149
- RVA: `0x1ee0b3` / VA: `0xdfee0b3` (image base relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 382 bytes, decoded 382 bytes, 129 instructions
- Body SHA256: `1475c8c84876c09d5c08c9c3fe32e1ef401f029ee3167de6ad00aa8b9e1480b2`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-149-0x1ee0b3.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1ee0b3.txt`

<!-- procedure-contracts: 0x1ee0b3 -->

## Observed static contract
- Control flow/branches: calls_direct:7, calls_indirect:6, jumps_conditional:7, jumps_direct:1, returns:1
- Direct call/callee targets observed (sample): 0x72e4c, 0x1ee231, 0x1ee85d, 0x1ef5f2, 0x21a58e, 0x21a607, 0x32fdeb
- Direct callers observed (sample): none observed
- Mnemonic profile (top): mov:44, push:30, call:13, lea:8, and:6, cmp:4, xor:3, test:3, je:3, jne:3, pop:3, sub:2
- SSE/FPU-related mnemonics observed: none
- Stack/frame memory operands: n/a
- Image immediates referenced (sample): none
- Data refs: 1; string refs: 5; strings (sample): count, Handle, ClassID, EntClassCRC, GOHandle

This page records capture-bound static evidence only. It does not claim runtime behavior, higher-level game semantics, or GPU/runtime acceptance beyond the retained disassembly/scout facts.

## Disassembly excerpt
```asm
0x001ee0b3  push ebp
0x001ee0b4  mov ebp, esp
0x001ee0b6  sub esp, 0x1c
0x001ee0b9  mov eax, dword ptr [0x123c034]
0x001ee0be  xor eax, ebp
0x001ee0c0  mov dword ptr [ebp - 4], eax
0x001ee0c3  mov ecx, dword ptr [0x12a23cc]
0x001ee0c9  mov dword ptr [ebp - 0x18], ecx
0x001ee0cc  push edi
0x001ee0cd  mov edi, dword ptr [ebp + 8]
0x001ee0d0  test ecx, ecx
0x001ee0d2  je 0xfce222
0x001ee0d8  and dword ptr [ebp - 8], 0
0x001ee0dc  xor eax, eax
0x001ee0de  push ebx
0x001ee0df  mov dword ptr [ebp - 0x1c], eax
0x001ee0e2  push esi
0x001ee0e3  mov esi, dword ptr [eax + ecx + 4]
0x001ee0e7  mov ebx, dword ptr [esi + 0xc]
0x001ee0ea  cmp ebx, dword ptr [eax + ecx + 0xc]
0x001ee0ee  je 0xfce1f9
0x001ee0f4  mov edx, dword ptr [ebx + 0x2e0]
0x001ee0fa  test edx, edx
0x001ee0fc  je 0xfce1e0
0x001ee102  cmp dword ptr [ebx + 0x384], 0
0x001ee109  jne 0xfce11f
0x001ee10b  push ebx
0x001ee10c  call 0xfce231
0x001ee111  push eax
0x001ee112  mov ecx, ebx
0x001ee114  call 0xfcf5f2
0x001ee119  mov edx, dword ptr [ebx + 0x2e0]
0x001ee11f  mov eax, dword ptr [edi]
0x001ee121  lea ecx, [ebp - 8]
0x001ee124  push 0x119aec4
0x001ee129  push 4
0x001ee12b  push ecx
0x001ee12c  mov ecx, edi
0x001ee12e  mov dword ptr [ebp - 8], edx
0x001ee131  call dword ptr [eax + 0x3c]
```

## Limits / uncertainty
- Static reverse-engineering evidence only; no dynamic execution proof in this artifact.
- Semantic naming remains conservative (`FUN_00fce0b3`) pending stronger cross-evidence.
- Caller/callee/immediate samples are bounded excerpts; see scout/disassembly for full retained detail.
