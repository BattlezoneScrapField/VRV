# FUN_00e3ca6c (0x5ca6c)

- Ticket: T-595
- RVA: `0x5ca6c` / VA: `0xe3ca6c`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 90 bytes, decoded 90 bytes, 39 instructions
- Body SHA256: `9c0dbb6152e14799dd51cb9f8348f55a6b47101d72d4e8ca92d9b171a0c48793`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-595-0x5ca6c.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x5ca6c.txt`

<!-- procedure-contracts: 0x5ca6c -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (2 total): 0x5ba86 (FUN_00e3b9ac), 0x5ba96 (FUN_00e3b9ac)
- Branch census: `{"jumps_conditional": 2, "returns": 1}`
- Mnemonic profile: mov:9, push:5, movzx:5, pop:3, test:2, cmp:2, xor:1, jle:1, neg:1, cmovns:1, cmovle:1, inc:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0xe3caae, 0xe3ca80, 0x11fd1d8

## Supported behavioral claims
A 39-instruction body over 90 retained bytes with 2 observed direct callers. Mnemonic profile: mov:9, push:5, movzx:5, pop:3, test:2, cmp:2, xor:1, jle:1, neg:1, cmovns:1, cmovle:1, inc:1. Branch census: {"jumps_conditional": 2, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0x5ba86 (FUN_00e3b9ac), 0x5ba96 (FUN_00e3b9ac). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x5ca6c; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 39 instructions)
```asm
00e3ca6c push ebp
00e3ca6d mov ebp esp
00e3ca6f push ecx
00e3ca70 push ebx
00e3ca71 push esi
00e3ca72 mov ebx edx
00e3ca74 mov dword ptr [ebp - 4] ecx
00e3ca77 xor esi esi
00e3ca79 push edi
00e3ca7a mov edi esi
00e3ca7c test ebx ebx
00e3ca7e jle 0xe3caae
00e3ca80 movzx edx word ptr [ecx + edi*2]
00e3ca84 mov eax edx
00e3ca86 neg eax
00e3ca88 test dx dx
00e3ca8b movzx ecx ax
00e3ca8e mov eax edx
00e3ca90 cmovns ecx eax
00e3ca93 movzx eax si
00e3ca96 movzx ecx cx
00e3ca99 cmp cx si
00e3ca9c mov edx ecx
00e3ca9e mov ecx dword ptr [ebp - 4]
00e3caa1 cmovle edx eax
00e3caa4 inc edi
00e3caa5 movzx eax dx
00e3caa8 mov esi eax
00e3caaa cmp edi ebx
00e3caac jl 0xe3ca80
00e3caae movsx eax si
00e3cab1 pop edi
```

## Acceptance
The per-RVA result in [acceptance-t595.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t595.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-595` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
