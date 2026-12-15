# FUN_00edc5ee (0xfc5ee)

- Ticket: T-547
- RVA: `0xfc5ee` / VA: `0xedc5ee`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 72 bytes, decoded 72 bytes, 14 instructions
- Body SHA256: `0a5b6283ca6969c9e02f26f5fbdfe33ad7fe58a5ae9f76274efb06179f923685`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-547-0xfc5ee.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xfc5ee.txt`

<!-- procedure-contracts: 0xfc5ee -->

## Observed static contract
- Direct callees observed: 0x2cf840 (FUN_010af840), 0x2ce4a0 (FUN_010ae4a0), 0x22535e (FUN_0100535e), 0x1e5da3 (FUN_00fc5da3), 0x1c29c9 (FUN_00fa29c9), 0x24fe6 (FUN_00e04fe6), 0x1c2677 (FUN_00fa2677), 0x1e7e18 (FUN_00fc7e18)
- Direct callers observed (1 total): 0xfc9cc (FUN_00edc76a)
- Branch census: `{"calls_direct": 12, "jumps_direct": 1}`
- Mnemonic profile: call:12, and:1, jmp:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0x10af840, 0x10ae4a0, 0x100535e, 0xfc5da3, 0xfa29c9, 0xe04fe6, 0xfa2677, 0xfc7e18

## Supported behavioral claims
A 14-instruction body over 72 retained bytes with 1 observed direct caller. Mnemonic profile: call:12, and:1, jmp:1. Branch census: {"calls_direct": 12, "jumps_direct": 1}. Resolved callees (sample): 0x2cf840 (FUN_010af840), 0x2ce4a0 (FUN_010ae4a0), 0x22535e (FUN_0100535e), 0x1e5da3 (FUN_00fc5da3), 0x1c29c9 (FUN_00fa29c9), 0x24fe6 (FUN_00e04fe6). Direct callers (sample): 0xfc9cc (FUN_00edc76a). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xfc5ee; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 14 instructions)
```asm
00edc5ee call 0x10af840
00edc5f3 call 0x10ae4a0
00edc5f8 call 0x100535e
00edc5fd call 0xfc5da3
00edc602 call 0xfa29c9
00edc607 and dword ptr [0xb65cc24] 0
00edc60e call 0xe04fe6
00edc613 call 0xfa2677
00edc618 call 0xfc7e18
00edc61d call 0xfb8d04
00edc622 call 0xfbd482
00edc627 call 0xfb8ac4
00edc62c call 0xffe20c
00edc631 jmp 0x100065e
```

## Acceptance
The per-RVA result in [acceptance-t547.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t547.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-547` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
