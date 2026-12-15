# FUN_0108d0ad (0x2ad0ad)

- Ticket: T-336
- RVA: `0x2ad0ad` / VA: `0x108d0ad`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 136 bytes, decoded 136 bytes, 53 instructions
- Body SHA256: `1802902e0881bbdb01d58ffebc8e0620aac946b5e6bbc1b144b9bf1cbb9af231`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-336-0x2ad0ad.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x2ad0ad.txt`

<!-- procedure-contracts: 0x2ad0ad -->

## Observed static contract
- Direct callees observed: 0x2ad1a2 (FUN_0108d1a2), 0x4b108 (FUN_00e2b108), 0x4b141 (FUN_00e2b141), 0x4b020 (FUN_00e2b020)
- Direct callers observed (1 total): 0x2af574 (FUN_0108eb68)
- Branch census: `{"calls_direct": 4, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:20, push:10, lea:4, call:4, sub:3, cmp:2, pop:2, ja:1, jmp:1, add:1, jbe:1, inc:1
- SSE/FPU mnemonics: none
- Stack memory operands: 8
- Image immediates referenced: 0x108d0c7, 0x108d0cf, 0x108d0f8, 0x108d1a2, 0xe2b108, 0xe2b141, 0xe2b020

## Supported behavioral claims
This body a 53-instruction body over 136 retained bytes with 1 observed direct callers. Mnemonic profile: mov:20, push:10, lea:4, call:4, sub:3, cmp:2, pop:2, ja:1. Branch census: {"calls_direct": 4, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x2ad1a2 (FUN_0108d1a2), 0x4b108 (FUN_00e2b108), 0x4b141 (FUN_00e2b141), 0x4b020 (FUN_00e2b020). Direct callers (sample): 0x2af574 (FUN_0108eb68). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x2ad0ad; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 53 instructions)
```asm
0108d0ad push ebp
0108d0ae mov ebp esp
0108d0b0 sub esp 0x10
0108d0b3 push esi
0108d0b4 mov esi ecx
0108d0b6 push edi
0108d0b7 mov ecx dword ptr [esi + 0x28]
0108d0ba lea edi [esi + 0x20]
0108d0bd cmp dword ptr [esi + 0x24] ecx
0108d0c0 ja 0x108d0c7
0108d0c2 sub ecx dword ptr [esi + 0x24]
0108d0c5 jmp 0x108d0cf
0108d0c7 mov eax dword ptr [esi + 0x2c]
0108d0ca sub eax dword ptr [esi + 0x24]
0108d0cd add ecx eax
0108d0cf cmp ecx 0x200
0108d0d5 jbe 0x108d0f8
0108d0d7 mov eax dword ptr [esi + 0x50]
0108d0da push ecx
0108d0db mov ecx esp
0108d0dd mov dword ptr [ecx] eax
0108d0df mov ecx esi
0108d0e1 call 0x108d1a2
0108d0e6 lea eax [ebp - 0x10]
0108d0e9 mov ecx edi
0108d0eb push eax
0108d0ec call 0xe2b108
0108d0f1 inc dword ptr [esi + 0x50]
0108d0f4 mov byte ptr [esi + 0x53] 0
0108d0f8 push 0xefe
0108d0fd push ecx
0108d0fe lea ecx [esi + 0x30]
```

## Acceptance
The per-RVA result in [acceptance-t336.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t336.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-336` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
