# FUN_00e7fbc0 (0x9fbc0)

- Ticket: T-413
- RVA: `0x9fbc0` / VA: `0xe7fbc0`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 24 bytes, decoded 24 bytes, 6 instructions
- Body SHA256: `4f106d90715cac9b4bca70b9a0eb6557b262910870dfee2391411e3a01cebfbe`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-413-0x9fbc0.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x9fbc0.txt`

<!-- procedure-contracts: 0x9fbc0 -->

## Observed static contract
- Direct callees observed: 0x333574 (FUN_01113574), 0x333574 (FUN_01113574)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 2, "returns": 1}`
- Mnemonic profile: call:2, push:1, mov:1, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0x1185cc4, 0x1113574, 0x1185cbc, 0x1113574

## Supported behavioral claims
This body a 6-instruction body over 24 retained bytes with 0 observed direct callers. Mnemonic profile: call:2, push:1, mov:1, pop:1, ret:1. Branch census: {"calls_direct": 2, "returns": 1}. Resolved callees (sample): 0x333574 (FUN_01113574), 0x333574 (FUN_01113574). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x9fbc0; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 6 instructions)
```asm
00e7fbc0 push 0x1185cc4
00e7fbc5 call 0x1113574
00e7fbca mov dword ptr [esp] 0x1185cbc
00e7fbd1 call 0x1113574
00e7fbd6 pop ecx
00e7fbd7 ret
```

## Acceptance
The per-RVA result in [acceptance-t413.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t413.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-413` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
