# FUN_00ef5cfe (0x115cfe)

- Ticket: T-337
- RVA: `0x115cfe` / VA: `0xef5cfe`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 44 bytes, decoded 44 bytes, 12 instructions
- Body SHA256: `61242e236400cbc15493fe7ba7ccc933b92a3ef1b02757a9d85855986dfb9002`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-337-0x115cfe.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x115cfe.txt`

<!-- procedure-contracts: 0x115cfe -->

## Observed static contract
- Direct callees observed: 0x11749c (FUN_00ef749c)
- Direct callers observed (1 total): 0x116ffa (FUN_00ef6fe3)
- Branch census: `{"calls_direct": 1, "returns": 1}`
- Mnemonic profile: push:7, mov:1, pop:1, call:1, add:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xef5c74, 0xef5c9b, 0xef5ca6, 0xef5c73, 0xef5cfd, 0x1196624, 0xef749c

## Supported behavioral claims
This body a 12-instruction body over 44 retained bytes with 1 observed direct callers. Mnemonic profile: push:7, mov:1, pop:1, call:1, add:1, ret:1. Branch census: {"calls_direct": 1, "returns": 1}. Resolved callees (sample): 0x11749c (FUN_00ef749c). Direct callers (sample): 0x116ffa (FUN_00ef6fe3). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x115cfe; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 12 instructions)
```asm
00ef5cfe push 0xef5c74
00ef5d03 push 0xef5c9b
00ef5d08 push 0xef5ca6
00ef5d0d push 0xef5c73
00ef5d12 push 0xef5cfd
00ef5d17 push 1
00ef5d19 push 5
00ef5d1b mov edx 0x1196624
00ef5d20 pop ecx
00ef5d21 call 0xef749c
00ef5d26 add esp 0x18
00ef5d29 ret
```

## Acceptance
The per-RVA result in [acceptance-t337.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t337.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-337` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
