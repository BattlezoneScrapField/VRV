# FUN_00dfccb8 (0x1ccb8)

- Ticket: T-553
- RVA: `0x1ccb8` / VA: `0xdfccb8`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 87 bytes, decoded 87 bytes, 35 instructions
- Body SHA256: `2f15ec13829e9ec2a8da90ada755cb9887dfe9ad525f05defd35c59c9db14422`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-553-0x1ccb8.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1ccb8.txt`

<!-- procedure-contracts: 0x1ccb8 -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (1 total): 0x150613 (FUN_00f30470)
- Branch census: `{"jumps_conditional": 6, "jumps_direct": 3, "returns": 1}`
- Mnemonic profile: mov:7, cmp:6, jne:6, movzx:3, inc:3, jmp:3, push:2, xor:2, pop:2, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0x119f368, 0xdfccda, 0xdfccc9, 0xdfcd06, 0x119f374, 0xdfccf2, 0xdfcce1, 0xdfcd06

## Supported behavioral claims
A 35-instruction body over 87 retained bytes with 1 observed direct caller. Mnemonic profile: mov:7, cmp:6, jne:6, movzx:3, inc:3, jmp:3, push:2, xor:2, pop:2, ret:1. Branch census: {"jumps_conditional": 6, "jumps_direct": 3, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0x150613 (FUN_00f30470). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1ccb8; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 35 instructions)
```asm
00dfccb8 push esi
00dfccb9 mov esi dword ptr [ecx + 0x188]
00dfccbf xor ecx ecx
00dfccc1 push edi
00dfccc2 mov edi 0x119f368
00dfccc7 mov edx ecx
00dfccc9 movzx eax byte ptr [esi + edx]
00dfcccd cmp al byte ptr [edi + edx]
00dfccd0 jne 0xdfccda
00dfccd2 inc edx
00dfccd3 cmp edx 9
00dfccd6 jne 0xdfccc9
00dfccd8 jmp 0xdfcd06
00dfccda mov edi 0x119f374
00dfccdf mov edx ecx
00dfcce1 movzx eax byte ptr [esi + edx]
00dfcce5 cmp al byte ptr [edi + edx]
00dfcce8 jne 0xdfccf2
00dfccea inc edx
00dfcceb cmp edx 0xa
00dfccee jne 0xdfcce1
00dfccf0 jmp 0xdfcd06
00dfccf2 mov edx 0x119f380
00dfccf7 movzx eax byte ptr [esi + ecx]
00dfccfb cmp al byte ptr [edx + ecx]
00dfccfe jne 0xdfcd0a
00dfcd00 inc ecx
00dfcd01 cmp ecx 9
00dfcd04 jne 0xdfccf7
00dfcd06 mov al 1
00dfcd08 jmp 0xdfcd0c
00dfcd0a xor al al
```

## Acceptance
The per-RVA result in [acceptance-t553.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t553.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-553` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
