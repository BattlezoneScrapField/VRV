# FUN_00ef7baa (0x117baa)

- Ticket: T-338
- RVA: `0x117baa` / VA: `0xef7baa`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 44 bytes, decoded 44 bytes, 12 instructions
- Body SHA256: `18e52bdd917c5d15f32d05933a79e41d69fff0d75ad2f313ec7b209b436fbe89`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-338-0x117baa.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x117baa.txt`

<!-- procedure-contracts: 0x117baa -->

## Observed static contract
- Direct callees observed: 0x11749c (FUN_00ef749c)
- Direct callers observed (1 total): 0x117018 (FUN_00ef6fe3)
- Branch census: `{"calls_direct": 1, "returns": 1}`
- Mnemonic profile: push:7, mov:1, pop:1, call:1, add:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xef7abf, 0xef7aef, 0xef7af4, 0xef7abe, 0xef7b2c, 0x1196804, 0xef749c

## Supported behavioral claims
This body a 12-instruction body over 44 retained bytes with 1 observed direct callers. Mnemonic profile: push:7, mov:1, pop:1, call:1, add:1, ret:1. Branch census: {"calls_direct": 1, "returns": 1}. Resolved callees (sample): 0x11749c (FUN_00ef749c). Direct callers (sample): 0x117018 (FUN_00ef6fe3). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x117baa; no runtime behavior is claimed.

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
00ef7baa push 0xef7abf
00ef7baf push 0xef7aef
00ef7bb4 push 0xef7af4
00ef7bb9 push 0xef7abe
00ef7bbe push 0xef7b2c
00ef7bc3 push 5
00ef7bc5 push 0xb
00ef7bc7 mov edx 0x1196804
00ef7bcc pop ecx
00ef7bcd call 0xef749c
00ef7bd2 add esp 0x18
00ef7bd5 ret
```

## Acceptance
The per-RVA result in [acceptance-t338.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t338.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-338` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
