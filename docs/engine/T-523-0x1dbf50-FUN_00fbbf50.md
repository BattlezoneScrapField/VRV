# FUN_00fbbf50 (0x1dbf50)

- Ticket: T-523
- RVA: `0x1dbf50` / VA: `0xfbbf50`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 81 bytes, decoded 81 bytes, 33 instructions
- Body SHA256: `093a2542f4b4748458cfb541cfcbcd15194fe99d809a96fe129cde233909eb28`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-523-0x1dbf50.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1dbf50.txt`

<!-- procedure-contracts: 0x1dbf50 -->

## Observed static contract
- Direct callees observed: 0x1d9cb5 (FUN_00fb9cb5)
- Direct callers observed (4 total): 0x1d0b7f (FUN_00fb096a), 0x1d45db (FUN_00fb451e), 0x1d4684 (FUN_00fb451e), 0x1d4f6b (FUN_00fb4ed9)
- Branch census: `{"calls_direct": 1, "jumps_conditional": 2, "returns": 1}`
- Mnemonic profile: mov:9, push:8, pop:4, test:2, and:1, xor:1, sub:1, inc:1, call:1, cmovne:1, cmp:1, jge:1
- SSE/FPU mnemonics: none
- Stack memory operands: 4
- Image immediates referenced: 0xfb9cb5, 0xfbbf98, 0xfbbf64

## Supported behavioral claims
A 33-instruction body over 81 retained bytes with 4 observed direct callers. Mnemonic profile: mov:9, push:8, pop:4, test:2, and:1, xor:1, sub:1, inc:1, call:1, cmovne:1, cmp:1, jge:1. Branch census: {"calls_direct": 1, "jumps_conditional": 2, "returns": 1}. Resolved callees (sample): 0x1d9cb5 (FUN_00fb9cb5). Direct callers (sample): 0x1d0b7f (FUN_00fb096a), 0x1d45db (FUN_00fb451e), 0x1d4684 (FUN_00fb451e), 0x1d4f6b (FUN_00fb4ed9). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1dbf50; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 33 instructions)
```asm
00fbbf50 push ebp
00fbbf51 mov ebp esp
00fbbf53 and esp 0xfffffff8
00fbbf56 push ecx
00fbbf57 mov edx dword ptr [0xb6d8e9c]
00fbbf5d push ebx
00fbbf5e push esi
00fbbf5f push edi
00fbbf60 mov ebx ecx
00fbbf62 xor edi edi
00fbbf64 push dword ptr [ebp + 0xc]
00fbbf67 mov eax dword ptr [ebp + 8]
00fbbf6a mov esi edi
00fbbf6c sub eax edx
00fbbf6e mov ecx ebx
00fbbf70 push eax
00fbbf71 push dword ptr [ebp + 8]
00fbbf74 inc edi
00fbbf75 call 0xfb9cb5
00fbbf7a mov edx dword ptr [0xb6d8e9c]
00fbbf80 test al al
00fbbf82 cmovne edx dword ptr [ebp + 8]
00fbbf86 mov dword ptr [0xb6d8e9c] edx
00fbbf8c cmp esi 0x100
00fbbf92 jge 0xfbbf98
00fbbf94 test al al
00fbbf96 jne 0xfbbf64
00fbbf98 pop edi
00fbbf99 pop esi
00fbbf9a pop ebx
00fbbf9b mov esp ebp
00fbbf9d pop ebp
```

## Acceptance
The per-RVA result in [acceptance-t523.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t523.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-523` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
