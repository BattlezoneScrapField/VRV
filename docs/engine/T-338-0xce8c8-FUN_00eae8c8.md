# FUN_00eae8c8 (0xce8c8)

- Ticket: T-338
- RVA: `0xce8c8` / VA: `0xeae8c8`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 32 bytes, decoded 32 bytes, 10 instructions
- Body SHA256: `d771509174ada4d0a247dac960a3d015d416b4af39c06d53b1f1c47899b3b59a`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-338-0xce8c8.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xce8c8.txt`

<!-- procedure-contracts: 0xce8c8 -->

## Observed static contract
- Direct callees observed: 0x7458d (memset), 0x7458d (memset)
- Direct callers observed (1 total): 0xce961 (FUN_00eae8e8)
- Branch census: `{"calls_direct": 2, "returns": 1}`
- Mnemonic profile: push:6, call:2, add:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xe5458d, 0xe5458d

## Supported behavioral claims
This body a 10-instruction body over 32 retained bytes with 1 observed direct callers. Mnemonic profile: push:6, call:2, add:1, ret:1. Branch census: {"calls_direct": 2, "returns": 1}. Resolved callees (sample): 0x7458d (memset), 0x7458d (memset). Direct callers (sample): 0xce961 (FUN_00eae8e8). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xce8c8; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 10 instructions)
```asm
00eae8c8 push 0x30
00eae8ca push 1
00eae8cc push 0xb643570
00eae8d1 call 0xe5458d
00eae8d6 push 0x30
00eae8d8 push 1
00eae8da push 0xb6435a0
00eae8df call 0xe5458d
00eae8e4 add esp 0x18
00eae8e7 ret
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
