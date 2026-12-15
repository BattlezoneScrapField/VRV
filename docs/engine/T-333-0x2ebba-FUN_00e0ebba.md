# FUN_00e0ebba (0x2ebba)

- Ticket: T-333
- RVA: `0x2ebba` / VA: `0xe0ebba`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 60 bytes, decoded 60 bytes, 29 instructions
- Body SHA256: `8e0b8428afba90a3a66029a6484fd67584d8a2d8b5d070fe3f0092fddd2fdaaf`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-333-0x2ebba.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x2ebba.txt`

<!-- procedure-contracts: 0x2ebba -->

## Observed static contract
- Direct callees observed: 0xb0d9 (_Allocate<8,std::_Default_allocate_traits,0>), 0x2ed8c (FUN_00e0ed8c), 0x2ebf6 (FUN_00e0ebf6)
- Direct callers observed (4 total): 0x1e8b7a (FUN_00fc8b2f), 0x1e8c2a (FUN_00fc8c04), 0x1e8c75 (FUN_00fc8c31), 0x1e8dc1 (FUN_00fc8d82)
- Branch census: `{"calls_direct": 3, "returns": 1}`
- Mnemonic profile: push:9, mov:7, pop:6, call:3, sub:1, cdq:1, idiv:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xdeb0d9, 0xe0ed8c, 0xe0ebf6

## Supported behavioral claims
This body a 29-instruction body over 60 retained bytes with 4 observed direct callers. Mnemonic profile: push:9, mov:7, pop:6, call:3, sub:1, cdq:1, idiv:1, ret:1. Branch census: {"calls_direct": 3, "returns": 1}. Resolved callees (sample): 0xb0d9 (_Allocate<8,std::_Default_allocate_traits,0>), 0x2ed8c (FUN_00e0ed8c), 0x2ebf6 (FUN_00e0ebf6). Direct callers (sample): 0x1e8b7a (FUN_00fc8b2f), 0x1e8c2a (FUN_00fc8c04), 0x1e8c75 (FUN_00fc8c31), 0x1e8dc1 (FUN_00fc8d82). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x2ebba; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 29 instructions)
```asm
00e0ebba push ebx
00e0ebbb mov ebx ecx
00e0ebbd push esi
00e0ebbe push edi
00e0ebbf push 0x30
00e0ebc1 mov eax dword ptr [ebx + 4]
00e0ebc4 sub eax dword ptr [ebx]
00e0ebc6 pop ecx
00e0ebc7 cdq
00e0ebc8 idiv ecx
00e0ebca push 0x600
00e0ebcf mov edi eax
00e0ebd1 call 0xdeb0d9
00e0ebd6 mov edx dword ptr [ebx + 4]
00e0ebd9 mov esi eax
00e0ebdb mov ecx dword ptr [ebx]
00e0ebdd push esi
00e0ebde call 0xe0ed8c
00e0ebe3 pop ecx
00e0ebe4 pop ecx
00e0ebe5 push 0x20
00e0ebe7 push edi
00e0ebe8 push esi
00e0ebe9 mov ecx ebx
00e0ebeb call 0xe0ebf6
00e0ebf0 pop edi
00e0ebf1 pop esi
00e0ebf2 pop ebx
00e0ebf3 ret 4
```

## Acceptance
The per-RVA result in [acceptance-t333.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t333.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-333` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
