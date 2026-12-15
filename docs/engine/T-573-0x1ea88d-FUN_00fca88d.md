# FUN_00fca88d (0x1ea88d)

- Ticket: T-573
- RVA: `0x1ea88d` / VA: `0xfca88d`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 15 bytes, decoded 15 bytes, 6 instructions
- Body SHA256: `e8889c9e8eef7dd68107a4a41153e8f4597b84bc0f32902e5e7bc34105caff30`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-573-0x1ea88d.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1ea88d.txt`

<!-- procedure-contracts: 0x1ea88d -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (4 total): 0x1cb62d (FUN_00fab59f), 0x1cc54e (FUN_00fac29f), 0x1ccb54 (FUN_00facaf3), 0x1dfebf (FUN_00fbfcc6)
- Branch census: `{"jumps_conditional": 1, "returns": 2}`
- Mnemonic profile: mov:2, ret:2, cmp:1, ja:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xfca899

## Supported behavioral claims
A 6-instruction body over 15 retained bytes with 4 observed direct callers. Mnemonic profile: mov:2, ret:2, cmp:1, ja:1. Branch census: {"jumps_conditional": 1, "returns": 2}. Resolved callees (sample): none. Direct callers (sample): 0x1cb62d (FUN_00fab59f), 0x1cc54e (FUN_00fac29f), 0x1ccb54 (FUN_00facaf3), 0x1dfebf (FUN_00fbfcc6). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1ea88d; no runtime behavior is claimed.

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
00fca88d cmp ecx 1
00fca890 ja 0xfca899
00fca892 mov al byte ptr [ecx + 0xb6746ac]
00fca898 ret
00fca899 mov al 0x69
00fca89b ret
```

## Acceptance
The per-RVA result in [acceptance-t573.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t573.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-573` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
