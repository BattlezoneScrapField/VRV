# FUN_00def4dc (0xf4dc)

- Ticket: T-334
- RVA: `0xf4dc` / VA: `0xdef4dc`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 53 bytes, decoded 53 bytes, 22 instructions
- Body SHA256: `4152c80a93f53163c133c211d063f70a6aa02f2d21e945d07a608f2b6c938295`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-334-0xf4dc.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xf4dc.txt`

<!-- procedure-contracts: 0xf4dc -->

## Observed static contract
- Direct callees observed: 0xc7452 (FUN_00ea7452), 0x32c88b (FUN_0110c88b), 0xabb0 (guard_check_icall)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: push:5, mov:4, pop:4, call:3, test:2, je:1, jne:1, jmp:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0xea7452, 0xdef50a, 0xdef500, 0x110c88b, 0xdef50a, 0xdeabb0

## Supported behavioral claims
This body a 22-instruction body over 53 retained bytes with 0 observed direct callers. Mnemonic profile: push:5, mov:4, pop:4, call:3, test:2, je:1, jne:1, jmp:1. Branch census: {"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0xc7452 (FUN_00ea7452), 0x32c88b (FUN_0110c88b), 0xabb0 (guard_check_icall). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xf4dc; no runtime behavior is claimed.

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
00def4dc push ebp
00def4dd mov ebp esp
00def4df push esi
00def4e0 mov esi ecx
00def4e2 call 0xea7452
00def4e7 test byte ptr [ebp + 8] 1
00def4eb je 0xdef50a
00def4ed test byte ptr [ebp + 8] 4
00def4f1 jne 0xdef500
00def4f3 push esi
00def4f4 mov ecx 0x14ad878
00def4f9 call 0x110c88b
00def4fe jmp 0xdef50a
00def500 push 0x60
00def502 push esi
00def503 call 0xdeabb0
00def508 pop ecx
00def509 pop ecx
00def50a mov eax esi
00def50c pop esi
00def50d pop ebp
00def50e ret 4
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
