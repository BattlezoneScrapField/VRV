# FUN_0108c6ed (0x2ac6ed)

- Ticket: T-561
- RVA: `0x2ac6ed` / VA: `0x108c6ed`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 190 bytes, decoded 190 bytes, 82 instructions
- Body SHA256: `f73e6ae9905c1900c9708f3531338bb843dae0403449e16a70bd4eb533f4667e`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-561-0x2ac6ed.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x2ac6ed.txt`

<!-- procedure-contracts: 0x2ac6ed -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (2 total): 0x2922d2 (FUN_010722c8), 0x2922de (FUN_010722c8)
- Branch census: `{"jumps_conditional": 5, "jumps_direct": 4, "returns": 1}`
- Mnemonic profile: mov:16, xor:10, add:10, shl:9, shr:7, jmp:4, movzx:4, push:3, sub:3, pop:3, test:2, jne:2
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0x108c703, 0x108c7a7, 0x108c72b, 0x108c70b, 0x108c76b, 0x108c758, 0x108c77d, 0x108c77b

## Supported behavioral claims
A 82-instruction body over 190 retained bytes with 2 observed direct callers. Mnemonic profile: mov:16, xor:10, add:10, shl:9, shr:7, jmp:4, movzx:4, push:3, sub:3, pop:3, test:2, jne:2. Branch census: {"jumps_conditional": 5, "jumps_direct": 4, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0x2922d2 (FUN_010722c8), 0x2922de (FUN_010722c8). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x2ac6ed; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 82 instructions)
```asm
0108c6ed push ebx
0108c6ee push esi
0108c6ef mov esi dword ptr [esp + 0xc]
0108c6f3 mov ebx edx
0108c6f5 push edi
0108c6f6 mov edi ecx
0108c6f8 test edi edi
0108c6fa jne 0x108c703
0108c6fc xor eax eax
0108c6fe jmp 0x108c7a7
0108c703 and edx 3
0108c706 sar ebx 2
0108c709 jmp 0x108c72b
0108c70b movzx eax word ptr [edi]
0108c70e movzx ecx word ptr [edi + 2]
0108c712 add esi eax
0108c714 mov eax esi
0108c716 add edi 4
0108c719 shl eax 5
0108c71c xor ecx eax
0108c71e shl ecx 0xb
0108c721 xor esi ecx
0108c723 mov eax esi
0108c725 shr eax 0xb
0108c728 add esi eax
0108c72a dec ebx
0108c72b test ebx ebx
0108c72d jg 0x108c70b
0108c72f sub edx 1
0108c732 je 0x108c76b
0108c734 sub edx 1
0108c737 je 0x108c758
```

## Acceptance
The per-RVA result in [acceptance-t561.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t561.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-561` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
