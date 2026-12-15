# FUN_00decee4 (0xcee4)

- Ticket: T-334
- RVA: `0xcee4` / VA: `0xdecee4`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 56 bytes, decoded 56 bytes, 22 instructions
- Body SHA256: `f86fe7f31bd206f7e1de7c5989af84c9d6783bd70f88e5bc433c8a9b318f63f0`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-334-0xcee4.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xcee4.txt`

<!-- procedure-contracts: 0xcee4 -->

## Observed static contract
- Direct callees observed: 0xa9b5e (FUN_00e89b5e), 0x32c88b (FUN_0110c88b), 0xabb0 (guard_check_icall)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: push:5, mov:4, pop:4, call:3, test:2, je:1, jne:1, jmp:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0xe89b5e, 0xdecf15, 0xdecf08, 0x110c88b, 0xdecf15, 0xdeabb0

## Supported behavioral claims
This body a 22-instruction body over 56 retained bytes with 0 observed direct callers. Mnemonic profile: push:5, mov:4, pop:4, call:3, test:2, je:1, jne:1, jmp:1. Branch census: {"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0xa9b5e (FUN_00e89b5e), 0x32c88b (FUN_0110c88b), 0xabb0 (guard_check_icall). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xcee4; no runtime behavior is claimed.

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
00decee4 push ebp
00decee5 mov ebp esp
00decee7 push esi
00decee8 mov esi ecx
00deceea call 0xe89b5e
00deceef test byte ptr [ebp + 8] 1
00decef3 je 0xdecf15
00decef5 test byte ptr [ebp + 8] 4
00decef9 jne 0xdecf08
00decefb push esi
00decefc mov ecx 0x1497ee0
00decf01 call 0x110c88b
00decf06 jmp 0xdecf15
00decf08 push 0x15c
00decf0d push esi
00decf0e call 0xdeabb0
00decf13 pop ecx
00decf14 pop ecx
00decf15 mov eax esi
00decf17 pop esi
00decf18 pop ebp
00decf19 ret 4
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
