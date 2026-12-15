# FUN_00e81bfb (0xa1bfb)

- Ticket: T-558
- RVA: `0xa1bfb` / VA: `0xe81bfb`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 27 bytes, decoded 27 bytes, 11 instructions
- Body SHA256: `cb17268fe84a77b095f7ef801674e41f133f6dbc8ab19f442fbabe478899a287`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-558-0xa1bfb.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xa1bfb.txt`

<!-- procedure-contracts: 0xa1bfb -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (4 total): 0xc7e43 (FUN_00ea74eb), 0xc844c (FUN_00ea838d), 0xc8702 (FUN_00ea86b8), 0xc8941 (FUN_00ea8826)
- Branch census: `{"jumps_conditional": 3, "returns": 2}`
- Mnemonic profile: cmp:3, mov:2, jle:2, ret:2, je:1, xor:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xe81c13, 0xe81c10, 0xe81c13

## Supported behavioral claims
A 11-instruction body over 27 retained bytes with 4 observed direct callers. Mnemonic profile: cmp:3, mov:2, jle:2, ret:2, je:1, xor:1. Branch census: {"jumps_conditional": 3, "returns": 2}. Resolved callees (sample): none. Direct callers (sample): 0xc7e43 (FUN_00ea74eb), 0xc844c (FUN_00ea838d), 0xc8702 (FUN_00ea86b8), 0xc8941 (FUN_00ea8826). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xa1bfb; no runtime behavior is claimed.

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
00e81bfb mov eax dword ptr [ecx + 0x2ec]
00e81c01 cmp eax 1
00e81c04 je 0xe81c13
00e81c06 cmp eax 4
00e81c09 jle 0xe81c10
00e81c0b cmp eax 6
00e81c0e jle 0xe81c13
00e81c10 xor al al
00e81c12 ret
00e81c13 mov al 1
00e81c15 ret
```

## Acceptance
The per-RVA result in [acceptance-t558.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t558.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-558` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
