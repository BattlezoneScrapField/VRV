# FUN_00e0ed8c (0x2ed8c)

- Ticket: T-333
- RVA: `0x2ed8c` / VA: `0xe0ed8c`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 65 bytes, decoded 65 bytes, 32 instructions
- Body SHA256: `fe6f9df812781a2b898a70f37b3aaf987a863c4c3d6ad9836966aab85704bed5`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-333-0x2ed8c.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x2ed8c.txt`

<!-- procedure-contracts: 0x2ed8c -->

## Observed static contract
- Direct callees observed: 0x1201c (basic_string<char,std::char_traits<char>,std::allocator<char>_>), 0x1201c (basic_string<char,std::char_traits<char>,std::allocator<char>_>)
- Direct callers observed (3 total): 0x2ebde (FUN_00e0ebba), 0x2ed36 (FUN_00e0ec94), 0x2ed45 (FUN_00e0ec94)
- Branch census: `{"calls_direct": 2, "jumps_conditional": 2, "returns": 1}`
- Mnemonic profile: mov:8, push:7, add:3, pop:3, cmp:2, call:2, lea:2, je:1, sub:1, jne:1, leave:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 3
- Image immediates referenced: 0xe0edc6, 0xdf201c, 0xdf201c, 0xe0eda5

## Supported behavioral claims
This body a 32-instruction body over 65 retained bytes with 3 observed direct callers. Mnemonic profile: mov:8, push:7, add:3, pop:3, cmp:2, call:2, lea:2, je:1. Branch census: {"calls_direct": 2, "jumps_conditional": 2, "returns": 1}. Resolved callees (sample): 0x1201c (basic_string<char,std::char_traits<char>,std::allocator<char>_>), 0x1201c (basic_string<char,std::char_traits<char>,std::allocator<char>_>). Direct callers (sample): 0x2ebde (FUN_00e0ebba), 0x2ed36 (FUN_00e0ec94), 0x2ed45 (FUN_00e0ec94). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x2ed8c; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 32 instructions)
```asm
00e0ed8c push ebp
00e0ed8d mov ebp esp
00e0ed8f push ecx
00e0ed90 push ebx
00e0ed91 push esi
00e0ed92 mov esi dword ptr [ebp + 8]
00e0ed95 mov eax edx
00e0ed97 push edi
00e0ed98 mov edi ecx
00e0ed9a mov dword ptr [ebp - 4] eax
00e0ed9d cmp edi eax
00e0ed9f je 0xe0edc6
00e0eda1 mov ebx edi
00e0eda3 sub ebx esi
00e0eda5 push edi
00e0eda6 mov ecx esi
00e0eda8 call 0xdf201c
00e0edad lea eax [ebx + 0x18]
00e0edb0 add eax esi
00e0edb2 lea ecx [esi + 0x18]
00e0edb5 push eax
00e0edb6 call 0xdf201c
00e0edbb add edi 0x30
00e0edbe add esi 0x30
00e0edc1 cmp edi dword ptr [ebp - 4]
00e0edc4 jne 0xe0eda5
00e0edc6 pop edi
00e0edc7 mov eax esi
00e0edc9 pop esi
00e0edca pop ebx
00e0edcb leave
00e0edcc ret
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
