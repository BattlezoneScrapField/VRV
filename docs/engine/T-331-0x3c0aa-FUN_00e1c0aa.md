# FUN_00e1c0aa (0x3c0aa)

- Ticket: T-331
- RVA: `0x3c0aa` / VA: `0xe1c0aa`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 110 bytes, decoded 110 bytes, 45 instructions
- Body SHA256: `aa78ff3f27c51df7c82cbd6c8893309b41709d1109669460286bf5bf5daf7c29`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-331-0x3c0aa.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x3c0aa.txt`

<!-- procedure-contracts: 0x3c0aa -->

## Observed static contract
- Direct callees observed: 0x3c17e (FUN_00e1c17e), 0xb0d9 (_Allocate<8,std::_Default_allocate_traits,0>)
- Direct callers observed (1 total): 0x231830 (FUN_0101176d)
- Branch census: `{"calls_direct": 2, "jumps_conditional": 2, "returns": 1}`
- Mnemonic profile: mov:22, push:5, pop:4, inc:2, cmp:2, call:2, and:2, ja:1, lea:1, add:1, dec:1, jne:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xe1c0c7, 0xe1c17e, 0xe1c0f3, 0xdeb0d9

## Supported behavioral claims
This body a 45-instruction body over 110 retained bytes with 1 observed direct callers. Mnemonic profile: mov:22, push:5, pop:4, inc:2, cmp:2, call:2, and:2, ja:1. Branch census: {"calls_direct": 2, "jumps_conditional": 2, "returns": 1}. Resolved callees (sample): 0x3c17e (FUN_00e1c17e), 0xb0d9 (_Allocate<8,std::_Default_allocate_traits,0>). Direct callers (sample): 0x231830 (FUN_0101176d). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x3c0aa; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 45 instructions)
```asm
00e1c0aa push ebp
00e1c0ab mov ebp esp
00e1c0ad push esi
00e1c0ae mov esi ecx
00e1c0b0 push edi
00e1c0b1 mov eax dword ptr [esi + 0x10]
00e1c0b4 mov ecx dword ptr [esi + 8]
00e1c0b7 inc eax
00e1c0b8 cmp ecx eax
00e1c0ba ja 0xe1c0c7
00e1c0bc push ecx
00e1c0bd mov ecx esi
00e1c0bf call 0xe1c17e
00e1c0c4 mov ecx dword ptr [esi + 8]
00e1c0c7 lea eax [ecx - 1]
00e1c0ca and dword ptr [esi + 0xc] eax
00e1c0cd mov edi dword ptr [esi + 0x10]
00e1c0d0 add edi dword ptr [esi + 0xc]
00e1c0d3 mov eax dword ptr [esi + 8]
00e1c0d6 mov edx dword ptr [esi + 4]
00e1c0d9 dec eax
00e1c0da and edi eax
00e1c0dc cmp dword ptr [edx + edi*4] 0
00e1c0e0 jne 0xe1c0f3
00e1c0e2 push 0x10
00e1c0e4 call 0xdeb0d9
00e1c0e9 pop ecx
00e1c0ea mov ecx dword ptr [esi + 4]
00e1c0ed mov dword ptr [ecx + edi*4] eax
00e1c0f0 mov edx dword ptr [esi + 4]
00e1c0f3 mov edx dword ptr [edx + edi*4]
00e1c0f6 mov ecx dword ptr [ebp + 8]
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
