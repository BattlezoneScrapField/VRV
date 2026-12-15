# FUN_00e1da1b (0x3da1b)

- Ticket: T-331
- RVA: `0x3da1b` / VA: `0xe1da1b`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 251 bytes, decoded 251 bytes, 99 instructions
- Body SHA256: `c130ac481bc3553ce0e1b2f606ffec39d0b3c2fc8f6a077e0118f48892b5c5a9`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-331-0x3da1b.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x3da1b.txt`

<!-- procedure-contracts: 0x3da1b -->

## Observed static contract
- Direct callees observed: 0xb0d9 (_Allocate<8,std::_Default_allocate_traits,0>), 0x3db17 (FUN_00e1db17), 0xae90 (FUN_00deae90)
- Direct callers observed (1 total): 0x24d0c0 (FUN_0102d07b)
- Branch census: `{"calls_direct": 3, "calls_indirect": 3, "jumps_conditional": 3, "jumps_direct": 2, "returns": 1}`
- Mnemonic profile: mov:27, push:18, sub:8, call:6, pop:5, cmp:5, add:5, cdq:3, idiv:3, movsd:3, lea:2, jmp:2
- SSE/FPU mnemonics: movsd
- Stack memory operands: 12
- Image immediates referenced: 0xe1db11, 0xe1da72, 0xe1da7a, 0xdeb0d9, 0xe1daca, 0x11335fc, 0xe1daf4, 0x11335fc

## Supported behavioral claims
This body a 99-instruction body over 251 retained bytes with 1 observed direct callers. Mnemonic profile: mov:27, push:18, sub:8, call:6, pop:5, cmp:5, add:5, cdq:3. Branch census: {"calls_direct": 3, "calls_indirect": 3, "jumps_conditional": 3, "jumps_direct": 2, "returns": 1}. Resolved callees (sample): 0xb0d9 (_Allocate<8,std::_Default_allocate_traits,0>), 0x3db17 (FUN_00e1db17), 0xae90 (FUN_00deae90). Direct callers (sample): 0x24d0c0 (FUN_0102d07b). SSE/FPU mnemonics: movsd. These are static observations from the retained linear decode of 0x3da1b; no runtime behavior is claimed.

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
00e1da1b push ebp
00e1da1c mov ebp esp
00e1da1e sub esp 0x14
00e1da21 mov eax dword ptr [ebp + 8]
00e1da24 mov ecx dword ptr [0x188fd4c]
00e1da2a push ebx
00e1da2b mov dword ptr [ebp - 4] eax
00e1da2e sub eax ecx
00e1da30 push esi
00e1da31 push edi
00e1da32 cdq
00e1da33 push 0xc
00e1da35 pop ebx
00e1da36 idiv ebx
00e1da38 mov edi eax
00e1da3a mov eax dword ptr [0x188fd50]
00e1da3f sub eax ecx
00e1da41 cdq
00e1da42 idiv ebx
00e1da44 mov dword ptr [ebp - 0xc] eax
00e1da47 cmp eax 0x15555555
00e1da4c je 0xe1db11
00e1da52 lea esi [eax + 1]
00e1da55 mov eax dword ptr [0x188fd54]
00e1da5a sub eax ecx
00e1da5c mov ecx 0x15555555
00e1da61 cdq
00e1da62 idiv ebx
00e1da64 mov edx eax
00e1da66 shr edx 1
00e1da68 sub ecx edx
00e1da6a cmp eax ecx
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
