# FUN_00f0e3ab (0x12e3ab)

- Ticket: T-657
- RVA: `0x12e3ab` / VA: `0xf0e3ab`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 67 bytes, decoded 67 bytes, 25 instructions
- Body SHA256: `e315c915f5b364d1e1ceffa3446300a2c76066501e0bf94d09e7b9360572f0c4`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-657-0x12e3ab.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x12e3ab.txt`

<!-- procedure-contracts: 0x12e3ab -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (1 total): 0x193da (FUN_00df93d4)
- Branch census: `{"calls_indirect": 1, "jumps_conditional": 3, "jumps_direct": 1}`
- Mnemonic profile: mov:6, push:4, pop:3, cmp:2, xor:1, jle:1, lea:1, test:1, je:1, call:1, inc:1, add:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0x119a448, 0xf0e3df, 0xf0e3d2, 0xf0e3c6, 0x11a64d8, 0xf1e098

## Supported behavioral claims
A 25-instruction body over 67 retained bytes with 1 observed direct caller. Mnemonic profile: mov:6, push:4, pop:3, cmp:2, xor:1, jle:1, lea:1, test:1, je:1, call:1, inc:1, add:1. Branch census: {"calls_indirect": 1, "jumps_conditional": 3, "jumps_direct": 1}. Resolved callees (sample): none. Direct callers (sample): 0x193da (FUN_00df93d4). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x12e3ab; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 25 instructions)
```asm
00f0e3ab push esi
00f0e3ac mov esi ecx
00f0e3ae push edi
00f0e3af xor edi edi
00f0e3b1 mov dword ptr [esi] 0x119a448
00f0e3b7 cmp dword ptr [esi + 0x524] edi
00f0e3bd jle 0xf0e3df
00f0e3bf push ebx
00f0e3c0 lea ebx [esi + 0x9f0]
00f0e3c6 mov ecx dword ptr [ebx]
00f0e3c8 test ecx ecx
00f0e3ca je 0xf0e3d2
00f0e3cc mov eax dword ptr [ecx]
00f0e3ce push 1
00f0e3d0 call dword ptr [eax]
00f0e3d2 inc edi
00f0e3d3 add ebx 4
00f0e3d6 cmp edi dword ptr [esi + 0x524]
00f0e3dc jl 0xf0e3c6
00f0e3de pop ebx
00f0e3df pop edi
00f0e3e0 mov dword ptr [esi] 0x11a64d8
00f0e3e6 mov ecx esi
00f0e3e8 pop esi
00f0e3e9 jmp 0xf1e098
```

## Acceptance
The per-RVA result in [acceptance-t657.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t657.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-657` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
