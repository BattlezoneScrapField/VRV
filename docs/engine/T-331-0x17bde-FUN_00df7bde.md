# FUN_00df7bde (0x17bde)

- Ticket: T-331
- RVA: `0x17bde` / VA: `0xdf7bde`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 48 bytes, decoded 48 bytes, 21 instructions
- Body SHA256: `bc8a8d5cd5db817e4b231824ec62feb0c41fc43febcf0f7c7b944953f2e2dd39`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-331-0x17bde.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x17bde.txt`

<!-- procedure-contracts: 0x17bde -->

## Observed static contract
- Direct callees observed: 0x185a2 (basic_string<>), 0x1201c (basic_string<char,std::char_traits<char>,std::allocator<char>_>)
- Direct callers observed (9 total): 0x17b02 (FUN_00df7a77), 0x17b25 (FUN_00df7a77), 0x17b8e (FUN_00df7a77), 0x17bbf (FUN_00df7a77), 0x18070 (FUN_00df803a), 0x180d8 (FUN_00df80b1), 0x1816d (FUN_00df8130), 0x183e6 (FUN_00df83cc)
- Branch census: `{"calls_direct": 2, "returns": 1}`
- Mnemonic profile: mov:8, push:5, pop:3, call:2, lea:2, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xdf85a2, 0xdf201c

## Supported behavioral claims
This body a 21-instruction body over 48 retained bytes with 9 observed direct callers. Mnemonic profile: mov:8, push:5, pop:3, call:2, lea:2, ret:1. Branch census: {"calls_direct": 2, "returns": 1}. Resolved callees (sample): 0x185a2 (basic_string<>), 0x1201c (basic_string<char,std::char_traits<char>,std::allocator<char>_>). Direct callers (sample): 0x17b02 (FUN_00df7a77), 0x17b25 (FUN_00df7a77), 0x17b8e (FUN_00df7a77), 0x17bbf (FUN_00df7a77), 0x18070 (FUN_00df803a), 0x180d8 (FUN_00df80b1). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x17bde; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 21 instructions)
```asm
00df7bde push ebp
00df7bdf mov ebp esp
00df7be1 push esi
00df7be2 mov esi dword ptr [ebp + 8]
00df7be5 push edi
00df7be6 push esi
00df7be7 mov edi ecx
00df7be9 call 0xdf85a2
00df7bee lea eax [esi + 0x18]
00df7bf1 push eax
00df7bf2 lea ecx [edi + 0x18]
00df7bf5 call 0xdf201c
00df7bfa mov eax dword ptr [esi + 0x30]
00df7bfd mov dword ptr [edi + 0x30] eax
00df7c00 mov eax dword ptr [esi + 0x34]
00df7c03 mov dword ptr [edi + 0x34] eax
00df7c06 mov eax edi
00df7c08 pop edi
00df7c09 pop esi
00df7c0a pop ebp
00df7c0b ret 4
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
