# FUN_00e1fc8a (0x3fc8a)

- Ticket: T-331
- RVA: `0x3fc8a` / VA: `0xe1fc8a`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 251 bytes, decoded 251 bytes, 99 instructions
- Body SHA256: `3683adf4b7cfebd3c5eb21420ece50234484e9b9f0d67b07bf876aec58d03b28`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-331-0x3fc8a.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x3fc8a.txt`

<!-- procedure-contracts: 0x3fc8a -->

## Observed static contract
- Direct callees observed: 0xb0d9 (_Allocate<8,std::_Default_allocate_traits,0>), 0x3fc3f (FUN_00e1fc3f), 0xae90 (FUN_00deae90)
- Direct callers observed (1 total): 0x26a641 (FUN_0104a52c)
- Branch census: `{"calls_direct": 3, "calls_indirect": 3, "jumps_conditional": 3, "jumps_direct": 2, "returns": 1}`
- Mnemonic profile: mov:27, push:18, sub:8, call:6, pop:5, cmp:5, add:5, cdq:3, idiv:3, movsd:3, lea:2, jmp:2
- SSE/FPU mnemonics: movsd
- Stack memory operands: 12
- Image immediates referenced: 0xe1fd80, 0xe1fce1, 0xe1fce9, 0xdeb0d9, 0xe1fd39, 0x11335fc, 0xe1fd63, 0x11335fc

## Supported behavioral claims
This body a 99-instruction body over 251 retained bytes with 1 observed direct callers. Mnemonic profile: mov:27, push:18, sub:8, call:6, pop:5, cmp:5, add:5, cdq:3. Branch census: {"calls_direct": 3, "calls_indirect": 3, "jumps_conditional": 3, "jumps_direct": 2, "returns": 1}. Resolved callees (sample): 0xb0d9 (_Allocate<8,std::_Default_allocate_traits,0>), 0x3fc3f (FUN_00e1fc3f), 0xae90 (FUN_00deae90). Direct callers (sample): 0x26a641 (FUN_0104a52c). SSE/FPU mnemonics: movsd. These are static observations from the retained linear decode of 0x3fc8a; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 99 instructions)
```asm
00e1fc8a push ebp
00e1fc8b mov ebp esp
00e1fc8d sub esp 0x14
00e1fc90 mov eax dword ptr [ebp + 8]
00e1fc93 mov ecx dword ptr [0x185fed4]
00e1fc99 push ebx
00e1fc9a mov dword ptr [ebp - 4] eax
00e1fc9d sub eax ecx
00e1fc9f push esi
00e1fca0 push edi
00e1fca1 cdq
00e1fca2 push 0xc
00e1fca4 pop ebx
00e1fca5 idiv ebx
00e1fca7 mov edi eax
00e1fca9 mov eax dword ptr [0x185fed8]
00e1fcae sub eax ecx
00e1fcb0 cdq
00e1fcb1 idiv ebx
00e1fcb3 mov dword ptr [ebp - 0xc] eax
00e1fcb6 cmp eax 0x15555555
00e1fcbb je 0xe1fd80
00e1fcc1 lea esi [eax + 1]
00e1fcc4 mov eax dword ptr [0x185fedc]
00e1fcc9 sub eax ecx
00e1fccb mov ecx 0x15555555
00e1fcd0 cdq
00e1fcd1 idiv ebx
00e1fcd3 mov edx eax
00e1fcd5 shr edx 1
00e1fcd7 sub ecx edx
00e1fcd9 cmp eax ecx
```

## Acceptance
The per-RVA result in [acceptance-t331.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t331.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-331` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
