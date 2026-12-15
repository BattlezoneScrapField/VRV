# FUN_00df1dfb (0x11dfb)

- Ticket: T-416
- RVA: `0x11dfb` / VA: `0xdf1dfb`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 29 bytes, decoded 29 bytes, 13 instructions
- Body SHA256: `2843560138b99b087470b922a48c093ae7be1c65ac71c7a6e694d0338f0389f7`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-416-0x11dfb.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x11dfb.txt`

<!-- procedure-contracts: 0x11dfb -->

## Observed static contract
- Direct callees observed: 0x120ed (FUN_00df20ed)
- Direct callers observed (1 total): 0x11f59 (unnamed)
- Branch census: `{"calls_direct": 1, "jumps_conditional": 1, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:3, push:2, pop:2, jmp:1, call:1, add:1, cmp:1, jne:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0xdf1e0e, 0xdf20ed, 0xdf1e04

## Supported behavioral claims
This body a 13-instruction body over 29 retained bytes with 1 observed direct callers. Mnemonic profile: mov:3, push:2, pop:2, jmp:1, call:1, add:1, cmp:1, jne:1, ret:1. Branch census: {"calls_direct": 1, "jumps_conditional": 1, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x120ed (FUN_00df20ed). Direct callers (sample): 0x11f59 (unnamed). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x11dfb; no runtime behavior is claimed.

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
00df1dfb push ebp
00df1dfc mov ebp esp
00df1dfe push esi
00df1dff mov esi dword ptr [ebp + 8]
00df1e02 jmp 0xdf1e0e
00df1e04 mov ecx esi
00df1e06 call 0xdf20ed
00df1e0b add esi 0x1c
00df1e0e cmp esi dword ptr [ebp + 0xc]
00df1e11 jne 0xdf1e04
00df1e13 pop esi
00df1e14 pop ebp
00df1e15 ret 8
```

## Acceptance
The per-RVA result in [acceptance-t416.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t416.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-416` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
