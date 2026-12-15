# FUN_00feaca9 (0x20aca9)

- Ticket: T-555
- RVA: `0x20aca9` / VA: `0xfeaca9`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 75 bytes, decoded 75 bytes, 33 instructions
- Body SHA256: `c5c6b96d0202f429cfeaf62ba0bde727a3be7124d06c78da7ed7204eea70ed56`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-555-0x20aca9.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x20aca9.txt`

<!-- procedure-contracts: 0x20aca9 -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (3 total): 0x11f5ad (FUN_00eff527), 0x11f61f (FUN_00eff527), 0x1215d7 (unnamed)
- Branch census: `{"jumps_conditional": 3, "jumps_direct": 2, "returns": 1}`
- Mnemonic profile: mov:8, push:5, pop:5, test:2, jmp:2, js:1, je:1, sub:1, cdq:1, idiv:1, cmp:1, jae:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0xfeacea, 0xfeacdd, 0xfeacea, 0xfeaced, 0xfeaccd

## Supported behavioral claims
A 33-instruction body over 75 retained bytes with 3 observed direct callers. Mnemonic profile: mov:8, push:5, pop:5, test:2, jmp:2, js:1, je:1, sub:1, cdq:1, idiv:1, cmp:1, jae:1. Branch census: {"jumps_conditional": 3, "jumps_direct": 2, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0x11f5ad (FUN_00eff527), 0x11f61f (FUN_00eff527), 0x1215d7 (unnamed). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x20aca9; no runtime behavior is claimed.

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
00feaca9 push ebp
00feacaa mov ebp esp
00feacac mov al byte ptr [ebp + 8]
00feacaf push ebx
00feacb0 push esi
00feacb1 mov esi dword ptr [ebp + 0xc]
00feacb4 push edi
00feacb5 mov edi ecx
00feacb7 test esi esi
00feacb9 js 0xfeacea
00feacbb push 0x70
00feacbd pop ebx
00feacbe test al al
00feacc0 je 0xfeacdd
00feacc2 mov eax dword ptr [0x16bb540]
00feacc7 mov ecx dword ptr [0x16bb53c]
00feaccd sub eax ecx
00feaccf cdq
00feacd0 idiv ebx
00feacd2 cmp esi eax
00feacd4 jae 0xfeacea
00feacd6 imul eax esi 0x70
00feacd9 add eax ecx
00feacdb jmp 0xfeaced
00feacdd mov eax dword ptr [0x16bb54c]
00feace2 mov ecx dword ptr [0x16bb548]
00feace8 jmp 0xfeaccd
00feacea lea eax [edi + 4]
00feaced pop edi
00feacee pop esi
00feacef pop ebx
00feacf0 pop ebp
```

## Acceptance
The per-RVA result in [acceptance-t555.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t555.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-555` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
