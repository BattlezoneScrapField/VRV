# FUN_00dfe7bd (0x1e7bd)

- Ticket: T-332
- RVA: `0x1e7bd` / VA: `0xdfe7bd`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 177 bytes, decoded 177 bytes, 76 instructions
- Body SHA256: `cb46b7438b700bb4316a7aa6062c76424ce760aa16a6f72637aeb930632fac27`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-332-0x1e7bd.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1e7bd.txt`

<!-- procedure-contracts: 0x1e7bd -->

## Observed static contract
- Direct callees observed: 0x1e98d (FUN_00dfe98d), 0x1e9b8 (FUN_00dfe9b8), 0x1201c (basic_string<char,std::char_traits<char>,std::allocator<char>_>), 0x1eace (FUN_00dfeace), 0x1eace (FUN_00dfeace), 0x1e92a (FUN_00dfe92a), 0xae90 (FUN_00deae90)
- Direct callers observed (2 total): 0x1e238 (FUN_00dfe219), 0x16a96e (FUN_00f4a8b3)
- Branch census: `{"calls_direct": 7, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:22, push:20, call:7, pop:5, add:4, sub:3, cdq:2, idiv:2, cmp:2, lea:2, je:1, inc:1
- SSE/FPU mnemonics: none
- Stack memory operands: 11
- Image immediates referenced: 0xdfe869, 0xdfe98d, 0xdfe9b8, 0xdf201c, 0xdfe82b, 0xdfe844, 0xdfeace, 0xdfeace

## Supported behavioral claims
This body a 76-instruction body over 177 retained bytes with 2 observed direct callers. Mnemonic profile: mov:22, push:20, call:7, pop:5, add:4, sub:3, cdq:2, idiv:2. Branch census: {"calls_direct": 7, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x1e98d (FUN_00dfe98d), 0x1e9b8 (FUN_00dfe9b8), 0x1201c (basic_string<char,std::char_traits<char>,std::allocator<char>_>), 0x1eace (FUN_00dfeace), 0x1eace (FUN_00dfeace), 0x1e92a (FUN_00dfe92a). Direct callers (sample): 0x1e238 (FUN_00dfe219), 0x16a96e (FUN_00f4a8b3). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1e7bd; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 76 instructions)
```asm
00dfe7bd push ebp
00dfe7be mov ebp esp
00dfe7c0 sub esp 0xc
00dfe7c3 push ebx
00dfe7c4 push esi
00dfe7c5 mov esi ecx
00dfe7c7 push edi
00dfe7c8 push 0x18
00dfe7ca mov ecx dword ptr [esi]
00dfe7cc mov eax dword ptr [esi + 4]
00dfe7cf sub eax ecx
00dfe7d1 mov dword ptr [ebp - 4] ecx
00dfe7d4 cdq
00dfe7d5 pop ecx
00dfe7d6 idiv ecx
00dfe7d8 cmp eax 0xaaaaaaa
00dfe7dd je 0xdfe869
00dfe7e3 inc eax
00dfe7e4 mov ecx esi
00dfe7e6 push eax
00dfe7e7 mov dword ptr [ebp - 0xc] eax
00dfe7ea call 0xdfe98d
00dfe7ef push eax
00dfe7f0 mov ecx esi
00dfe7f2 mov dword ptr [ebp - 8] eax
00dfe7f5 call 0xdfe9b8
00dfe7fa mov ebx dword ptr [ebp + 8]
00dfe7fd mov edi eax
00dfe7ff mov eax ebx
00dfe801 sub eax dword ptr [ebp - 4]
00dfe804 push 0x18
00dfe806 pop ecx
```

## Acceptance
The per-RVA result in [acceptance-t332.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t332.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-332` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
