# FUN_00deac2f (0xac2f)

- Ticket: T-379
- RVA: `0xac2f` / VA: `0xdeac2f`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 6 bytes, decoded 6 bytes, 2 instructions
- Body SHA256: `4390dbd9530ae83941de5bc1be055405c8376eb21df130bb99311bf59b846bc1`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-379-0xac2f.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xac2f.txt`

<!-- procedure-contracts: 0xac2f -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (15 total): 0xac47 (FUN_00deac35), 0xb04a (FUN_00deb038), 0xc82b (FUN_00dec819), 0xdaac (FUN_00deda9c), 0x18d1b (FUN_00df8d0e), 0x338a2 (FUN_00e1388d), 0x3a4a2 (FUN_00e1a48a), 0x4040b (FUN_00e203f6)
- Branch census: `{"returns": 1}`
- Mnemonic profile: mov:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: none

## Supported behavioral claims
This body a 2-instruction body over 6 retained bytes with 15 observed direct callers. Mnemonic profile: mov:1, ret:1. Branch census: {"returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0xac47 (FUN_00deac35), 0xb04a (FUN_00deb038), 0xc82b (FUN_00dec819), 0xdaac (FUN_00deda9c), 0x18d1b (FUN_00df8d0e), 0x338a2 (FUN_00e1388d). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xac2f; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 2 instructions)
```asm
00deac2f mov eax 0x1263d58
00deac34 ret
```

## Acceptance
The per-RVA result in [acceptance-t379.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t379.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-379` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
