# FUN_00fb5cb0 (0x1d5cb0)

- Ticket: T-469
- RVA: `0x1d5cb0` / VA: `0xfb5cb0`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 199 bytes, decoded 199 bytes, 65 instructions
- Body SHA256: `fc4649a914868f7c479d9f443766cf959a55c7a2ab49324098964e14bde34ce7`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-469-0x1d5cb0.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1d5cb0.txt`

<!-- procedure-contracts: 0x1d5cb0 -->

## Observed static contract
- Direct callees observed: 0x1dc5f3 (FUN_00fbc5f3), 0x194b9b (FUN_00f74b9b), 0x73069 (FUN_00e53069), 0x195b00 (FUN_00f75b00), 0x7301f (FUN_00e5301f), 0x73069 (FUN_00e53069), 0x195b00 (FUN_00f75b00), 0x7301f (FUN_00e5301f)
- Direct callers observed (1 total): 0xe99c8 (FUN_00ec9971)
- Branch census: `{"calls_direct": 8, "jumps_conditional": 8, "jumps_direct": 3, "returns": 1}`
- Mnemonic profile: mov:18, push:9, call:8, cmp:7, pop:7, jne:3, jmp:3, jg:2, xor:1, test:1, jle:1, je:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xfb5cda, 0xfb5cd0, 0xfb5cfa, 0xfb5cc6, 0xfb5d2a, 0xfb5d4f, 0xfbc5f3, 0xf74b9b

## Supported behavioral claims
A 65-instruction body over 199 retained bytes with 1 observed direct caller. Mnemonic profile: mov:18, push:9, call:8, cmp:7, pop:7, jne:3, jmp:3, jg:2, xor:1, test:1, jle:1, je:1. Branch census: {"calls_direct": 8, "jumps_conditional": 8, "jumps_direct": 3, "returns": 1}. Resolved callees (sample): 0x1dc5f3 (FUN_00fbc5f3), 0x194b9b (FUN_00f74b9b), 0x73069 (FUN_00e53069), 0x195b00 (FUN_00f75b00), 0x7301f (FUN_00e5301f), 0x73069 (FUN_00e53069). Direct callers (sample): 0xe99c8 (FUN_00ec9971). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1d5cb0; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 65 instructions)
```asm
00fb5cb0 push ebx
00fb5cb1 push esi
00fb5cb2 push edi
00fb5cb3 mov edi dword ptr [0x129aa58]
00fb5cb9 xor esi esi
00fb5cbb mov ebx edx
00fb5cbd test edi edi
00fb5cbf jle 0xfb5cda
00fb5cc1 mov eax dword ptr [0x129aa54]
00fb5cc6 cmp dword ptr [eax] ecx
00fb5cc8 jne 0xfb5cd0
00fb5cca cmp dword ptr [eax + 0xc] 5
00fb5cce je 0xfb5cfa
00fb5cd0 inc esi
00fb5cd1 add eax 0xf70
00fb5cd6 cmp esi edi
00fb5cd8 jl 0xfb5cc6
00fb5cda mov eax dword ptr fs:[0x2c]
00fb5ce0 mov edi 0xb6da3d0
00fb5ce5 mov ecx dword ptr [eax]
00fb5ce7 mov eax dword ptr [0xb6da3cc]
00fb5cec cmp eax dword ptr [ecx + 4]
00fb5cf2 jg 0xfb5d2a
00fb5cf4 mov eax edi
00fb5cf6 pop edi
00fb5cf7 pop esi
00fb5cf8 pop ebx
00fb5cf9 ret
00fb5cfa mov eax dword ptr fs:[0x2c]
00fb5d00 mov ecx dword ptr [eax]
00fb5d02 mov eax dword ptr [0xb6da3a0]
00fb5d07 cmp eax dword ptr [ecx + 4]
```

## Acceptance
The per-RVA result in [acceptance-t469.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t469.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-469` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
