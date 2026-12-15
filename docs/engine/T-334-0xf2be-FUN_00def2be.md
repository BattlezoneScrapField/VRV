# FUN_00def2be (0xf2be)

- Ticket: T-334
- RVA: `0xf2be` / VA: `0xdef2be`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 56 bytes, decoded 56 bytes, 22 instructions
- Body SHA256: `e7f86dc8f1f9279543f970c8c035924403cf6d116642167815bf47b3d5784713`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-334-0xf2be.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xf2be.txt`

<!-- procedure-contracts: 0xf2be -->

## Observed static contract
- Direct callees observed: 0xc37e5 (FUN_00ea37e5), 0x32c88b (FUN_0110c88b), 0xabb0 (guard_check_icall)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: push:5, mov:4, pop:4, call:3, test:2, je:1, jne:1, jmp:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0xea37e5, 0xdef2ef, 0xdef2e2, 0x110c88b, 0xdef2ef, 0xdeabb0

## Supported behavioral claims
This body a 22-instruction body over 56 retained bytes with 0 observed direct callers. Mnemonic profile: push:5, mov:4, pop:4, call:3, test:2, je:1, jne:1, jmp:1. Branch census: {"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0xc37e5 (FUN_00ea37e5), 0x32c88b (FUN_0110c88b), 0xabb0 (guard_check_icall). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xf2be; no runtime behavior is claimed.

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
00def2be push ebp
00def2bf mov ebp esp
00def2c1 push esi
00def2c2 mov esi ecx
00def2c4 call 0xea37e5
00def2c9 test byte ptr [ebp + 8] 1
00def2cd je 0xdef2ef
00def2cf test byte ptr [ebp + 8] 4
00def2d3 jne 0xdef2e2
00def2d5 push esi
00def2d6 mov ecx 0x14ad608
00def2db call 0x110c88b
00def2e0 jmp 0xdef2ef
00def2e2 push 0x174
00def2e7 push esi
00def2e8 call 0xdeabb0
00def2ed pop ecx
00def2ee pop ecx
00def2ef mov eax esi
00def2f1 pop esi
00def2f2 pop ebp
00def2f3 ret 4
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
