# FUN_00deeeed (0xeeed)

- Ticket: T-334
- RVA: `0xeeed` / VA: `0xdeeeed`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 34 bytes, decoded 34 bytes, 11 instructions
- Body SHA256: `33eeff3fedb52132ce3ed1d31d1f59600fab8981cf1afb21301dc5e2a6137e74`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-334-0xeeed.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xeeed.txt`

<!-- procedure-contracts: 0xeeed -->

## Observed static contract
- Direct callees observed: 0x72e8d (FUN_00e52e8d)
- Direct callers observed (1 total): 0xc0304 (FUN_00ea02f6)
- Branch census: `{"calls_direct": 1, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: push:2, pop:2, and:2, mov:1, test:1, je:1, call:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xdeef00, 0xe52e8d

## Supported behavioral claims
This body a 11-instruction body over 34 retained bytes with 1 observed direct callers. Mnemonic profile: push:2, pop:2, and:2, mov:1, test:1, je:1, call:1, ret:1. Branch census: {"calls_direct": 1, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0x72e8d (FUN_00e52e8d). Direct callers (sample): 0xc0304 (FUN_00ea02f6). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xeeed; no runtime behavior is claimed.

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
00deeeed mov eax dword ptr [0x14a8b08]
00deeef2 test eax eax
00deeef4 je 0xdeef00
00deeef6 push 8
00deeef8 push eax
00deeef9 call 0xe52e8d
00deeefe pop ecx
00deeeff pop ecx
00deef00 and dword ptr [0x14a8b08] 0
00deef07 and dword ptr [0x14a8b0c] 0
00deef0e ret
```

## Acceptance
The per-RVA result in [acceptance-t334.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t334.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-334` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
