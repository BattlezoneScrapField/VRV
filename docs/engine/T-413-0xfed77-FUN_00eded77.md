# FUN_00eded77 (0xfed77)

- Ticket: T-413
- RVA: `0xfed77` / VA: `0xeded77`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 61 bytes, decoded 61 bytes, 13 instructions
- Body SHA256: `6bca84675f69bcc22878b50efabd3efa9e1cc20c019d2c28f2df854ee2114397`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-413-0xfed77.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xfed77.txt`

<!-- procedure-contracts: 0xfed77 -->

## Observed static contract
- Direct callees observed: 0x333574 (FUN_01113574), 0x333574 (FUN_01113574), 0x333574 (FUN_01113574), 0x333574 (FUN_01113574), 0x2201b7 (FUN_010001b7)
- Direct callers observed (1 total): 0x719d7 (FUN_00e519ca)
- Branch census: `{"calls_direct": 5, "returns": 1}`
- Mnemonic profile: call:5, mov:4, push:2, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 3
- Image immediates referenced: 0x1193720, 0x1113574, 0x1193790, 0x1113574, 0x1193d4c, 0x1113574, 0x11939cc, 0x1113574

## Supported behavioral claims
This body a 13-instruction body over 61 retained bytes with 1 observed direct callers. Mnemonic profile: call:5, mov:4, push:2, pop:1, ret:1. Branch census: {"calls_direct": 5, "returns": 1}. Resolved callees (sample): 0x333574 (FUN_01113574), 0x333574 (FUN_01113574), 0x333574 (FUN_01113574), 0x333574 (FUN_01113574), 0x2201b7 (FUN_010001b7). Direct callers (sample): 0x719d7 (FUN_00e519ca). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xfed77; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 13 instructions)
```asm
00eded77 push 0x1193720
00eded7c call 0x1113574
00eded81 mov dword ptr [esp] 0x1193790
00eded88 call 0x1113574
00eded8d mov dword ptr [esp] 0x1193d4c
00eded94 call 0x1113574
00eded99 mov dword ptr [esp] 0x11939cc
00ededa0 call 0x1113574
00ededa5 pop ecx
00ededa6 mov ecx dword ptr [0x12a2ec0]
00ededac push 0
00ededae call 0x10001b7
00ededb3 ret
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
