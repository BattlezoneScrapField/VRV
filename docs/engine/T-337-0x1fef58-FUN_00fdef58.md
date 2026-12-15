# FUN_00fdef58 (0x1fef58)

- Ticket: T-337
- RVA: `0x1fef58` / VA: `0xfdef58`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 100 bytes, decoded 100 bytes, 31 instructions
- Body SHA256: `bd3f9bab354d092c9b747c345e0a6eb3e4ffd71a17dbb6a7bf4601dbc54b591a`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-337-0x1fef58.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1fef58.txt`

<!-- procedure-contracts: 0x1fef58 -->

## Observed static contract
- Direct callees observed: 0x1f0eb1 (FUN_00fd0eb1), 0x72e8d (FUN_00e52e8d)
- Direct callers observed (1 total): 0x301dd (FUN_00e101d7)
- Branch census: `{"calls_direct": 2, "jumps_conditional": 4, "jumps_direct": 1}`
- Mnemonic profile: mov:8, push:4, pop:4, test:2, je:2, call:2, and:2, cmp:2, xor:1, inc:1, jb:1, jbe:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0x11b91e4, 0xfdef92, 0xfd0eb1, 0xfdef87, 0xfdef6e, 0xfdefa6, 0xe52e8d, 0x11b7554

## Supported behavioral claims
This body a 31-instruction body over 100 retained bytes with 1 observed direct callers. Mnemonic profile: mov:8, push:4, pop:4, test:2, je:2, call:2, and:2, cmp:2. Branch census: {"calls_direct": 2, "jumps_conditional": 4, "jumps_direct": 1}. Resolved callees (sample): 0x1f0eb1 (FUN_00fd0eb1), 0x72e8d (FUN_00e52e8d). Direct callers (sample): 0x301dd (FUN_00e101d7). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1fef58; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 31 instructions)
```asm
00fdef58 push esi
00fdef59 mov esi ecx
00fdef5b push edi
00fdef5c xor edi edi
00fdef5e mov eax dword ptr [esi + 0x4d4]
00fdef64 mov dword ptr [esi] 0x11b91e4
00fdef6a test eax eax
00fdef6c je 0xfdef92
00fdef6e mov ecx dword ptr [esi + 0x4d0]
00fdef74 mov ecx dword ptr [ecx + edi*4]
00fdef77 call 0xfd0eb1
00fdef7c test eax eax
00fdef7e je 0xfdef87
00fdef80 and dword ptr [eax + 0x404] 0
00fdef87 mov eax dword ptr [esi + 0x4d4]
00fdef8d inc edi
00fdef8e cmp edi eax
00fdef90 jb 0xfdef6e
00fdef92 cmp eax 8
00fdef95 jbe 0xfdefa6
00fdef97 push 4
00fdef99 push dword ptr [esi + 0x4d0]
00fdef9f call 0xe52e8d
00fdefa4 pop ecx
00fdefa5 pop ecx
00fdefa6 and dword ptr [esi + 0x4d0] 0
00fdefad mov ecx esi
00fdefaf pop edi
00fdefb0 mov dword ptr [esi] 0x11b7554
00fdefb6 pop esi
00fdefb7 jmp 0xfe41c2
```

## Acceptance
The per-RVA result in [acceptance-t337.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t337.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-337` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
