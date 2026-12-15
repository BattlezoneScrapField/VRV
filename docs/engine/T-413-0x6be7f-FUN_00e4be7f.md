# FUN_00e4be7f (0x6be7f)

- Ticket: T-413
- RVA: `0x6be7f` / VA: `0xe4be7f`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 216 bytes, decoded 216 bytes, 38 instructions
- Body SHA256: `69016232b4b5724bb37fd1fe3dbf30e8d80f2a2235b3b3ebaddeed1b057e6e4a`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-413-0x6be7f.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x6be7f.txt`

<!-- procedure-contracts: 0x6be7f -->

## Observed static contract
- Direct callees observed: 0x333574 (FUN_01113574), 0x333574 (FUN_01113574), 0x333574 (FUN_01113574), 0x333574 (FUN_01113574), 0x333574 (FUN_01113574), 0x333574 (FUN_01113574), 0x333574 (FUN_01113574), 0x333574 (FUN_01113574)
- Direct callers observed (1 total): 0x71a0c (FUN_00e519ca)
- Branch census: `{"calls_direct": 18, "returns": 1}`
- Mnemonic profile: call:18, mov:17, push:1, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 17
- Image immediates referenced: 0x1135ee0, 0x1113574, 0x1135eec, 0x1113574, 0x1135f04, 0x1113574, 0x1135ee4, 0x1113574

## Supported behavioral claims
This body a 38-instruction body over 216 retained bytes with 1 observed direct callers. Mnemonic profile: call:18, mov:17, push:1, pop:1, ret:1. Branch census: {"calls_direct": 18, "returns": 1}. Resolved callees (sample): 0x333574 (FUN_01113574), 0x333574 (FUN_01113574), 0x333574 (FUN_01113574), 0x333574 (FUN_01113574), 0x333574 (FUN_01113574), 0x333574 (FUN_01113574). Direct callers (sample): 0x71a0c (FUN_00e519ca). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x6be7f; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 38 instructions)
```asm
00e4be7f push 0x1135ee0
00e4be84 call 0x1113574
00e4be89 mov dword ptr [esp] 0x1135eec
00e4be90 call 0x1113574
00e4be95 mov dword ptr [esp] 0x1135f04
00e4be9c call 0x1113574
00e4bea1 mov dword ptr [esp] 0x1135ee4
00e4bea8 call 0x1113574
00e4bead mov dword ptr [esp] 0x1136010
00e4beb4 call 0x1113574
00e4beb9 mov dword ptr [esp] 0x1136068
00e4bec0 call 0x1113574
00e4bec5 mov dword ptr [esp] 0x1136018
00e4becc call 0x1113574
00e4bed1 mov dword ptr [esp] 0x1136060
00e4bed8 call 0x1113574
00e4bedd mov dword ptr [esp] 0x11cc150
00e4bee4 call 0x1113574
00e4bee9 mov dword ptr [esp] 0x113604c
00e4bef0 call 0x1113574
00e4bef5 mov dword ptr [esp] 0x11369dc
00e4befc call 0x1113574
00e4bf01 mov dword ptr [esp] 0x113603c
00e4bf08 call 0x1113574
00e4bf0d mov dword ptr [esp] 0x1136028
00e4bf14 call 0x1113574
00e4bf19 mov dword ptr [esp] 0x1136044
00e4bf20 call 0x1113574
00e4bf25 mov dword ptr [esp] 0x1136038
00e4bf2c call 0x1113574
00e4bf31 mov dword ptr [esp] 0x11360a0
00e4bf38 call 0x1113574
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
