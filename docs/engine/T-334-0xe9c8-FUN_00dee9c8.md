# FUN_00dee9c8 (0xe9c8)

- Ticket: T-334
- RVA: `0xe9c8` / VA: `0xdee9c8`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 56 bytes, decoded 56 bytes, 22 instructions
- Body SHA256: `721b07584c065e20207523404e4caaaddfeaeee8232acde5a77ae83182ee4023`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-334-0xe9c8.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xe9c8.txt`

<!-- procedure-contracts: 0xe9c8 -->

## Observed static contract
- Direct callees observed: 0xbbbea (FUN_00e9bbea), 0x32c88b (FUN_0110c88b), 0xabb0 (guard_check_icall)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: push:5, mov:4, pop:4, call:3, test:2, je:1, jne:1, jmp:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0xe9bbea, 0xdee9f9, 0xdee9ec, 0x110c88b, 0xdee9f9, 0xdeabb0

## Supported behavioral claims
This body a 22-instruction body over 56 retained bytes with 0 observed direct callers. Mnemonic profile: push:5, mov:4, pop:4, call:3, test:2, je:1, jne:1, jmp:1. Branch census: {"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0xbbbea (FUN_00e9bbea), 0x32c88b (FUN_0110c88b), 0xabb0 (guard_check_icall). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xe9c8; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 22 instructions)
```asm
00dee9c8 push ebp
00dee9c9 mov ebp esp
00dee9cb push esi
00dee9cc mov esi ecx
00dee9ce call 0xe9bbea
00dee9d3 test byte ptr [ebp + 8] 1
00dee9d7 je 0xdee9f9
00dee9d9 test byte ptr [ebp + 8] 4
00dee9dd jne 0xdee9ec
00dee9df push esi
00dee9e0 mov ecx 0x14a8a58
00dee9e5 call 0x110c88b
00dee9ea jmp 0xdee9f9
00dee9ec push 0x18c
00dee9f1 push esi
00dee9f2 call 0xdeabb0
00dee9f7 pop ecx
00dee9f8 pop ecx
00dee9f9 mov eax esi
00dee9fb pop esi
00dee9fc pop ebp
00dee9fd ret 4
```

## Acceptance
The per-RVA result in [acceptance-t334.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t334.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-334` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
