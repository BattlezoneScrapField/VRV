# FUN_00e07ccd (0x27ccd)

- Ticket: T-332
- RVA: `0x27ccd` / VA: `0xe07ccd`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 285 bytes, decoded 285 bytes, 103 instructions
- Body SHA256: `418d40b421bc26729865874818fb31cf30edb68a9c2beda47c03409f15aa93b3`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-332-0x27ccd.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x27ccd.txt`

<!-- procedure-contracts: 0x27ccd -->

## Observed static contract
- Direct callees observed: 0xb0d9 (_Allocate<8,std::_Default_allocate_traits,0>), 0xb26e (FUN_00deb26e), 0xae90 (FUN_00deae90)
- Direct callers observed (1 total): 0x1df3f1 (FUN_00fbf3c6)
- Branch census: `{"calls_direct": 3, "calls_indirect": 3, "jumps_conditional": 4, "jumps_direct": 2, "returns": 1}`
- Mnemonic profile: mov:35, push:16, sub:9, call:6, pop:6, cmp:5, add:5, sar:3, lea:3, je:2, jmp:2, shr:1
- SSE/FPU mnemonics: none
- Stack memory operands: 9
- Image immediates referenced: 0xe07de5, 0xe07d1f, 0xe07d26, 0xdeb0d9, 0xe07d75, 0x11335fc, 0xe07da2, 0x11335fc

## Supported behavioral claims
This body a 103-instruction body over 285 retained bytes with 1 observed direct callers. Mnemonic profile: mov:35, push:16, sub:9, call:6, pop:6, cmp:5, add:5, sar:3. Branch census: {"calls_direct": 3, "calls_indirect": 3, "jumps_conditional": 4, "jumps_direct": 2, "returns": 1}. Resolved callees (sample): 0xb0d9 (_Allocate<8,std::_Default_allocate_traits,0>), 0xb26e (FUN_00deb26e), 0xae90 (FUN_00deae90). Direct callers (sample): 0x1df3f1 (FUN_00fbf3c6). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x27ccd; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 103 instructions)
```asm
00e07ccd push ebp
00e07cce mov ebp esp
00e07cd0 mov eax dword ptr [0x16adc94]
00e07cd5 sub esp 0xc
00e07cd8 push ebx
00e07cd9 mov ebx dword ptr [ebp + 8]
00e07cdc push esi
00e07cdd push edi
00e07cde mov edi dword ptr [0x16adc90]
00e07ce4 mov esi ebx
00e07ce6 sub eax edi
00e07ce8 sub esi edi
00e07cea sar eax 3
00e07ced sar esi 3
00e07cf0 cmp eax 0x1fffffff
00e07cf5 je 0xe07de5
00e07cfb mov ecx dword ptr [0x16adc98]
00e07d01 lea edx [eax + 1]
00e07d04 sub ecx edi
00e07d06 mov dword ptr [ebp - 8] edx
00e07d09 sar ecx 3
00e07d0c mov eax 0x1fffffff
00e07d11 mov edi ecx
00e07d13 shr edi 1
00e07d15 sub eax edi
00e07d17 cmp ecx eax
00e07d19 jbe 0xe07d1f
00e07d1b mov ecx edx
00e07d1d jmp 0xe07d26
00e07d1f add ecx edi
00e07d21 cmp ecx edx
00e07d23 cmovb ecx edx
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
