# FUN_00decf60 (0xcf60)

- Ticket: T-334
- RVA: `0xcf60` / VA: `0xdecf60`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 53 bytes, decoded 53 bytes, 22 instructions
- Body SHA256: `62a3e14f1efc20177f27f31a1599909b25449f5b6bfb7192e5fc2e33a3f56a31`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-334-0xcf60.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xcf60.txt`

<!-- procedure-contracts: 0xcf60 -->

## Observed static contract
- Direct callees observed: 0xaa39e (FUN_00e8a39e), 0x32c88b (FUN_0110c88b), 0xabb0 (guard_check_icall)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: push:5, mov:4, pop:4, call:3, test:2, je:1, jne:1, jmp:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0xe8a39e, 0xdecf8e, 0xdecf84, 0x110c88b, 0xdecf8e, 0xdeabb0

## Supported behavioral claims
This body a 22-instruction body over 53 retained bytes with 0 observed direct callers. Mnemonic profile: push:5, mov:4, pop:4, call:3, test:2, je:1, jne:1, jmp:1. Branch census: {"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0xaa39e (FUN_00e8a39e), 0x32c88b (FUN_0110c88b), 0xabb0 (guard_check_icall). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xcf60; no runtime behavior is claimed.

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
00decf60 push ebp
00decf61 mov ebp esp
00decf63 push esi
00decf64 mov esi ecx
00decf66 call 0xe8a39e
00decf6b test byte ptr [ebp + 8] 1
00decf6f je 0xdecf8e
00decf71 test byte ptr [ebp + 8] 4
00decf75 jne 0xdecf84
00decf77 push esi
00decf78 mov ecx 0x1497f38
00decf7d call 0x110c88b
00decf82 jmp 0xdecf8e
00decf84 push 0x7c
00decf86 push esi
00decf87 call 0xdeabb0
00decf8c pop ecx
00decf8d pop ecx
00decf8e mov eax esi
00decf90 pop esi
00decf91 pop ebp
00decf92 ret 4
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
