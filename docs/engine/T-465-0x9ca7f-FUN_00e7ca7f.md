# FUN_00e7ca7f (0x9ca7f)

- Ticket: T-465
- RVA: `0x9ca7f` / VA: `0xe7ca7f`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 9 bytes, decoded 9 bytes, 4 instructions
- Body SHA256: `8a726824a44d9355a40e7724643636f71c680a3cb5835e370977944b21504f74`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-465-0x9ca7f.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x9ca7f.txt`

<!-- procedure-contracts: 0x9ca7f -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (162 total): 0x57d69 (FUN_00e37d50), 0x57d8e (FUN_00e37d50), 0x57d9c (FUN_00e37d50), 0x57da7 (FUN_00e37d50), 0x57db5 (FUN_00e37d50), 0x57df9 (FUN_00e37de0), 0x57e18 (FUN_00e37de0), 0x57e49 (FUN_00e37e30)
- Branch census: `{"jumps_direct": 1}`
- Mnemonic profile: push:1, mov:1, pop:1, jmp:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xe7c479

## Supported behavioral claims
This body a 4-instruction body over 9 retained bytes with 162 observed direct callers. Mnemonic profile: push:1, mov:1, pop:1, jmp:1. Branch census: {"jumps_direct": 1}. Resolved callees (sample): none. Direct callers (sample): 0x57d69 (FUN_00e37d50), 0x57d8e (FUN_00e37d50), 0x57d9c (FUN_00e37d50), 0x57da7 (FUN_00e37d50), 0x57db5 (FUN_00e37d50), 0x57df9 (FUN_00e37de0). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x9ca7f; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 4 instructions)
```asm
00e7ca7f push ebp
00e7ca80 mov ebp esp
00e7ca82 pop ebp
00e7ca83 jmp 0xe7c479
```

## Acceptance
The per-RVA result in [acceptance-t465.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t465.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-465` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
