# FUN_00dece0f (0xce0f)

- Ticket: T-334
- RVA: `0xce0f` / VA: `0xdece0f`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 56 bytes, decoded 56 bytes, 22 instructions
- Body SHA256: `da367a6e1dbf2bbcd06aaec18eb4e9c4ba281970301a13d5da314b2b2f612f52`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-334-0xce0f.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xce0f.txt`

<!-- procedure-contracts: 0xce0f -->

## Observed static contract
- Direct callees observed: 0xa952c (FUN_00e8952c), 0x32c88b (FUN_0110c88b), 0xabb0 (guard_check_icall)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: push:5, mov:4, pop:4, call:3, test:2, je:1, jne:1, jmp:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0xe8952c, 0xdece40, 0xdece33, 0x110c88b, 0xdece40, 0xdeabb0

## Supported behavioral claims
This body a 22-instruction body over 56 retained bytes with 0 observed direct callers. Mnemonic profile: push:5, mov:4, pop:4, call:3, test:2, je:1, jne:1, jmp:1. Branch census: {"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0xa952c (FUN_00e8952c), 0x32c88b (FUN_0110c88b), 0xabb0 (guard_check_icall). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xce0f; no runtime behavior is claimed.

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
00dece0f push ebp
00dece10 mov ebp esp
00dece12 push esi
00dece13 mov esi ecx
00dece15 call 0xe8952c
00dece1a test byte ptr [ebp + 8] 1
00dece1e je 0xdece40
00dece20 test byte ptr [ebp + 8] 4
00dece24 jne 0xdece33
00dece26 push esi
00dece27 mov ecx 0x1497dd8
00dece2c call 0x110c88b
00dece31 jmp 0xdece40
00dece33 push 0x15c
00dece38 push esi
00dece39 call 0xdeabb0
00dece3e pop ecx
00dece3f pop ecx
00dece40 mov eax esi
00dece42 pop esi
00dece43 pop ebp
00dece44 ret 4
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
