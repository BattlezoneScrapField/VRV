# FUN_00e3a6cd (0x5a6cd)

- Ticket: T-307
- RVA: `0x5a6cd` / VA: `0xe3a6cd`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 227 bytes, decoded 227 bytes, 91 instructions
- Body SHA256: `0e102d48fcf8666f6d5120f4056ed15ecfcac86e557ecf1201609e40a6fab984`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-307-0x5a6cd.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x5a6cd.txt`

<!-- procedure-contracts: 0x5a6cd -->

## Observed static contract
- Direct callees observed: 0xb0d9 (_Allocate<8,std::_Default_allocate_traits,0>), 0xaef3 (FUN_00deaef3), 0xae90 (FUN_00deae90)
- Direct callers observed (1 total): 0x32c70e (FUN_0110c613)
- Branch census: `{"calls_direct": 3, "calls_indirect": 3, "jumps_conditional": 3, "jumps_direct": 2, "returns": 1}`
- Mnemonic profile: mov:28, push:17, sub:8, add:6, call:6, cmp:5, pop:4, sar:3, jmp:2, shl:2, je:1, lea:1
- SSE/FPU mnemonics: none
- Stack memory operands: 13
- Image immediates referenced: 0xe3a7ab, 0xe3a719, 0xe3a720, 0xdeb0d9, 0xe3a768, 0x11335fc, 0xe3a791, 0x11335fc

## Supported behavioral claims
This body a 91-instruction body over 227 retained bytes with 1 observed direct callers. Mnemonic profile: mov:28, push:17, sub:8, add:6, call:6, cmp:5, pop:4, sar:3. Branch census: {"calls_direct": 3, "calls_indirect": 3, "jumps_conditional": 3, "jumps_direct": 2, "returns": 1}. Resolved callees (sample): 0xb0d9 (_Allocate<8,std::_Default_allocate_traits,0>), 0xaef3 (FUN_00deaef3), 0xae90 (FUN_00deae90). Direct callers (sample): 0x32c70e (FUN_0110c613). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x5a6cd; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 91 instructions)
```asm
00e3a6cd push ebp
00e3a6ce mov ebp esp
00e3a6d0 sub esp 0x10
00e3a6d3 mov eax dword ptr [ebp + 8]
00e3a6d6 push ebx
00e3a6d7 push esi
00e3a6d8 push edi
00e3a6d9 mov edi ecx
00e3a6db mov dword ptr [ebp - 4] eax
00e3a6de mov esi eax
00e3a6e0 mov eax dword ptr [edi + 4]
00e3a6e3 sub eax dword ptr [edi]
00e3a6e5 sub esi dword ptr [edi]
00e3a6e7 sar eax 2
00e3a6ea sar esi 2
00e3a6ed cmp eax 0x3fffffff
00e3a6f2 je 0xe3a7ab
00e3a6f8 mov ecx dword ptr [edi + 8]
00e3a6fb lea edx [eax + 1]
00e3a6fe sub ecx dword ptr [edi]
00e3a700 mov eax 0x3fffffff
00e3a705 sar ecx 2
00e3a708 mov ebx ecx
00e3a70a mov dword ptr [ebp - 0x10] edx
00e3a70d shr ebx 1
00e3a70f sub eax ebx
00e3a711 cmp ecx eax
00e3a713 jbe 0xe3a719
00e3a715 mov ebx edx
00e3a717 jmp 0xe3a720
00e3a719 add ebx ecx
00e3a71b cmp ebx edx
```

## Acceptance
The per-RVA result in [acceptance-t307.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t307.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-307` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
