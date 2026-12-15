# FUN_00fcfa44 (0x1efa44)

- Ticket: T-488
- RVA: `0x1efa44` / VA: `0xfcfa44`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 201 bytes, decoded 201 bytes, 46 instructions
- Body SHA256: `1320e12361c7d3fa02ba83c264da44e42f200d88fa8297d9b51df1bcaa89014e`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-488-0x1efa44.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1efa44.txt`

<!-- procedure-contracts: 0x1efa44 -->

## Observed static contract
- Direct callees observed: 0x1eed32 (FUN_00fced32), 0x19b5c (FUN_00df9b5c), 0x19b5c (FUN_00df9b5c)
- Direct callers observed (1 total): 0x1f0ef8 (FUN_00fd0eec)
- Branch census: `{"calls_direct": 3, "returns": 1}`
- Mnemonic profile: mov:24, push:7, lea:4, pop:4, call:3, xor:2, and:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xfced32, 0xdf9b5c, 0xdf9b5c

## Supported behavioral claims
A 46-instruction body over 201 retained bytes with 1 observed direct caller. Mnemonic profile: mov:24, push:7, lea:4, pop:4, call:3, xor:2, and:1, ret:1. Branch census: {"calls_direct": 3, "returns": 1}. Resolved callees (sample): 0x1eed32 (FUN_00fced32), 0x19b5c (FUN_00df9b5c), 0x19b5c (FUN_00df9b5c). Direct callers (sample): 0x1f0ef8 (FUN_00fd0eec). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1efa44; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 46 instructions)
```asm
00fcfa44 push ebp
00fcfa45 mov ebp esp
00fcfa47 push ecx
00fcfa48 push esi
00fcfa49 mov esi dword ptr [ebp + 8]
00fcfa4c push edi
00fcfa4d push esi
00fcfa4e mov edi ecx
00fcfa50 call 0xfced32
00fcfa55 lea eax [esi + 0x170]
00fcfa5b push eax
00fcfa5c lea ecx [edi + 0x170]
00fcfa62 call 0xdf9b5c
00fcfa67 lea eax [esi + 0x1d0]
00fcfa6d push eax
00fcfa6e lea ecx [edi + 0x1d0]
00fcfa74 call 0xdf9b5c
00fcfa79 mov eax dword ptr [esi + 0x24c]
00fcfa7f xor eax dword ptr [edi + 0x24c]
00fcfa85 and eax 1
00fcfa88 xor dword ptr [edi + 0x24c] eax
00fcfa8e mov eax dword ptr [esi + 0x254]
00fcfa94 mov dword ptr [edi + 0x254] eax
00fcfa9a mov eax dword ptr [esi + 0x258]
00fcfaa0 mov dword ptr [edi + 0x258] eax
00fcfaa6 mov eax dword ptr [esi + 0x26c]
00fcfaac mov dword ptr [edi + 0x26c] eax
00fcfab2 mov eax dword ptr [esi + 0x270]
00fcfab8 mov dword ptr [edi + 0x270] eax
00fcfabe mov eax dword ptr [esi + 0x274]
00fcfac4 mov dword ptr [edi + 0x274] eax
00fcfaca mov eax dword ptr [esi + 0x278]
```

## Acceptance
The per-RVA result in [acceptance-t488.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t488.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-488` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
