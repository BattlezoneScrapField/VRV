# FUN_00fcdaf9 (0x1edaf9)

- Ticket: T-337
- RVA: `0x1edaf9` / VA: `0xfcdaf9`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 31 bytes, decoded 31 bytes, 11 instructions
- Body SHA256: `267eb7c3ee1442e267e8fbc248bea81aee5e77acc3dc4fc59476c7404ec40add`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-337-0x1edaf9.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1edaf9.txt`

<!-- procedure-contracts: 0x1edaf9 -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (3 total): 0x1edc0a (FUN_00fcdbf0), 0x1ee527 (FUN_00fce486), 0x280dda (FUN_010609e9)
- Branch census: `{"calls_indirect": 2, "returns": 1}`
- Mnemonic profile: push:3, call:2, and:2, mov:1, or:1, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0x1133140, 0x1133144

## Supported behavioral claims
This body a 11-instruction body over 31 retained bytes with 3 observed direct callers. Mnemonic profile: push:3, call:2, and:2, mov:1, or:1, pop:1, ret:1. Branch census: {"calls_indirect": 2, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0x1edc0a (FUN_00fcdbf0), 0x1ee527 (FUN_00fce486), 0x280dda (FUN_010609e9). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1edaf9; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 11 instructions)
```asm
00fcdaf9 push esi
00fcdafa mov esi ecx
00fcdafc push esi
00fcdafd call dword ptr [0x1133140]
00fcdb03 or dword ptr [esi + 0x18] 0xffffffff
00fcdb07 and dword ptr [esi + 0x20] 0
00fcdb0b and dword ptr [esi + 0x28] 0
00fcdb0f push esi
00fcdb10 call dword ptr [0x1133144]
00fcdb16 pop esi
00fcdb17 ret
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
