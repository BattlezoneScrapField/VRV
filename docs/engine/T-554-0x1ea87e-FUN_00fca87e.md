# FUN_00fca87e (0x1ea87e)

- Ticket: T-554
- RVA: `0x1ea87e` / VA: `0xfca87e`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 15 bytes, decoded 15 bytes, 6 instructions
- Body SHA256: `e385e4ba5a52a2123105521ea000adec020b57340a455cf4f6b3dd34a55d2e08`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-554-0x1ea87e.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1ea87e.txt`

<!-- procedure-contracts: 0x1ea87e -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (5 total): 0x1cb624 (FUN_00fab59f), 0x1cb692 (FUN_00fab59f), 0x1cc50b (FUN_00fac29f), 0x1ccb4b (FUN_00facaf3), 0x1dfeac (FUN_00fbfcc6)
- Branch census: `{"jumps_conditional": 1, "returns": 2}`
- Mnemonic profile: mov:2, ret:2, cmp:1, ja:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xfca88a

## Supported behavioral claims
A 6-instruction body over 15 retained bytes with 5 observed direct callers. Mnemonic profile: mov:2, ret:2, cmp:1, ja:1. Branch census: {"jumps_conditional": 1, "returns": 2}. Resolved callees (sample): none. Direct callers (sample): 0x1cb624 (FUN_00fab59f), 0x1cb692 (FUN_00fab59f), 0x1cc50b (FUN_00fac29f), 0x1ccb4b (FUN_00facaf3), 0x1dfeac (FUN_00fbfcc6). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1ea87e; no runtime behavior is claimed.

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
00fca87e cmp ecx 1
00fca881 ja 0xfca88a
00fca883 mov al byte ptr [ecx + 0xb674484]
00fca889 ret
00fca88a mov al 1
00fca88c ret
```

## Acceptance
The per-RVA result in [acceptance-t554.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t554.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-554` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
