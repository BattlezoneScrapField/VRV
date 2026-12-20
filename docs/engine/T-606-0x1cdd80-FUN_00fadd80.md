# FUN_00fadd80 (0x1cdd80)

- Ticket: T-606
- RVA: `0x1cdd80` / VA: `0xfadd80`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 442 bytes, decoded 442 bytes, 143 instructions
- Body SHA256: `268b4cf9afc537b55ae278fdc0c230b47b5d8ef8f6526660bf3d05c3c23c5838`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-606-0x1cdd80.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1cdd80.txt`

<!-- procedure-contracts: 0x1cdd80 -->

## Observed static contract
- Direct callees observed: 0x1df166 (FUN_00fbf166), 0x318e53 (FUN_010f8e53), 0x10844 (FUN_00df0844), 0x1bf1e2 (FUN_00f9f1e2), 0x318847 (FUN_010f8847), 0x10844 (FUN_00df0844), 0x1bf1e2 (FUN_00f9f1e2), 0x326e78 (FUN_01106e78)
- Direct callers observed (2 total): 0x1c9e42 (FUN_00fa9df9), 0x1e9a65 (FUN_00fc9a00)
- Branch census: `{"calls_direct": 16, "calls_indirect": 10, "jumps_conditional": 8, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:43, push:35, call:26, pop:13, test:8, je:7, xor:3, inc:1, js:1, imul:1, lea:1, cmp:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0x11af764, 0xfbf166, 0xfade47, 0x10f8e53, 0xdf0844, 0xf9f1e2, 0x10f8847, 0x123d9fc

## Supported behavioral claims
A 143-instruction body over 442 retained bytes with 2 observed direct callers. Mnemonic profile: mov:43, push:35, call:26, pop:13, test:8, je:7, xor:3, inc:1, js:1, imul:1, lea:1, cmp:1. Branch census: {"calls_direct": 16, "calls_indirect": 10, "jumps_conditional": 8, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x1df166 (FUN_00fbf166), 0x318e53 (FUN_010f8e53), 0x10844 (FUN_00df0844), 0x1bf1e2 (FUN_00f9f1e2), 0x318847 (FUN_010f8847), 0x10844 (FUN_00df0844). Direct callers (sample): 0x1c9e42 (FUN_00fa9df9), 0x1e9a65 (FUN_00fc9a00). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1cdd80; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 143 instructions)
```asm
00fadd80 push ebx
00fadd81 push esi
00fadd82 xor ecx ecx
00fadd84 mov byte ptr [0xb673b1b] 1
00fadd8b push edi
00fadd8c push 0x651
00fadd91 mov edx 0x11af764
00fadd96 mov byte ptr [0x129a9fc] 1
00fadd9d inc ecx
00fadd9e call 0xfbf166
00fadda3 pop ecx
00fadda4 mov ecx dword ptr [0x129aa00]
00faddaa xor edi edi
00faddac test ecx ecx
00faddae je 0xfade47
00faddb4 call 0x10f8e53
00faddb9 push 0xb6745a8
00faddbe push dword ptr [0xb65cc94]
00faddc4 mov ebx 0x129aa60
00faddc9 push ebx
00faddca call 0xdf0844
00faddcf pop ecx
00faddd0 pop ecx
00faddd1 mov eax esp
00faddd3 mov ecx ebx
00faddd5 mov dword ptr [eax] edi
00faddd7 call 0xf9f1e2
00fadddc pop ecx
00fadddd mov ecx dword ptr [0x129aa00]
00fadde3 push 1
00fadde5 mov eax dword ptr [ecx]
00fadde7 call dword ptr [eax + 0x38]
```

## Acceptance
The per-RVA result in [acceptance-t606.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t606.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-606` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
