# FUN_00e1ddcb (0x3ddcb)

- Ticket: T-331
- RVA: `0x3ddcb` / VA: `0xe1ddcb`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 108 bytes, decoded 108 bytes, 47 instructions
- Body SHA256: `94f3749073ded70462cf045b39de58dbdc03daea7db0408893dd52d8b61d1008`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-331-0x3ddcb.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x3ddcb.txt`

<!-- procedure-contracts: 0x3ddcb -->

## Observed static contract
- Direct callees observed: 0x3d68d (FUN_00e1d68d), 0xb0d9 (_Allocate<8,std::_Default_allocate_traits,0>)
- Direct callers observed (6 total): 0x24fca2 (FUN_0102fc46), 0x24ff27 (FUN_0102fc46), 0x24fff1 (FUN_0102ff9c), 0x2502d1 (FUN_0102ff9c), 0x25037c (FUN_0103031e), 0x25043d (FUN_0103031e)
- Branch census: `{"calls_direct": 2, "jumps_conditional": 2, "returns": 1}`
- Mnemonic profile: mov:17, push:8, pop:5, inc:2, cmp:2, call:2, lea:2, and:2, ja:1, cmove:1, dec:1, jne:1
- SSE/FPU mnemonics: none
- Stack memory operands: 3
- Image immediates referenced: 0xe1ddea, 0xe1d68d, 0xe1de1c, 0xdeb0d9

## Supported behavioral claims
This body a 47-instruction body over 108 retained bytes with 6 observed direct callers. Mnemonic profile: mov:17, push:8, pop:5, inc:2, cmp:2, call:2, lea:2, and:2. Branch census: {"calls_direct": 2, "jumps_conditional": 2, "returns": 1}. Resolved callees (sample): 0x3d68d (FUN_00e1d68d), 0xb0d9 (_Allocate<8,std::_Default_allocate_traits,0>). Direct callers (sample): 0x24fca2 (FUN_0102fc46), 0x24ff27 (FUN_0102fc46), 0x24fff1 (FUN_0102ff9c), 0x2502d1 (FUN_0102ff9c), 0x25037c (FUN_0103031e), 0x25043d (FUN_0103031e). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x3ddcb; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 47 instructions)
```asm
00e1ddcb push ebp
00e1ddcc mov ebp esp
00e1ddce push ecx
00e1ddcf push ebx
00e1ddd0 mov ebx ecx
00e1ddd2 push esi
00e1ddd3 push edi
00e1ddd4 mov eax dword ptr [ebx + 0x10]
00e1ddd7 mov ecx dword ptr [ebx + 8]
00e1ddda inc eax
00e1dddb cmp ecx eax
00e1dddd ja 0xe1ddea
00e1dddf push ecx
00e1dde0 mov ecx ebx
00e1dde2 call 0xe1d68d
00e1dde7 mov ecx dword ptr [ebx + 8]
00e1ddea lea eax [ecx - 1]
00e1dded and dword ptr [ebx + 0xc] eax
00e1ddf0 mov eax dword ptr [ebx + 8]
00e1ddf3 mov ecx dword ptr [ebx + 0xc]
00e1ddf6 cmove ecx eax
00e1ddf9 dec ecx
00e1ddfa lea edi [eax - 1]
00e1ddfd mov dword ptr [ebp - 4] ecx
00e1de00 mov eax dword ptr [ebx + 4]
00e1de03 and edi ecx
00e1de05 cmp dword ptr [eax + edi*4] 0
00e1de09 jne 0xe1de1c
00e1de0b push 0x14
00e1de0d call 0xdeb0d9
00e1de12 pop ecx
00e1de13 mov ecx dword ptr [ebx + 4]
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
