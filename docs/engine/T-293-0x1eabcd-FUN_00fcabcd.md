# FUN_00fcabcd (0x1eabcd)

- Ticket: T-293
- RVA: `0x1eabcd` / VA: `0xfcabcd`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 26 bytes, decoded 26 bytes, 10 instructions
- Body SHA256: `7f29d1ec73e9111dc4030cbde7523b30e5423f437257a9b03f8ac6afd41a08c9`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-293-0x1eabcd.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1eabcd.txt`

<!-- procedure-contracts: 0x1eabcd -->

## Observed static contract
- Direct callees observed: 0x1e93e1 (FUN_00fc93e1)
- Direct callers observed (2 total): 0x1c4a79 (FUN_00fa4269), 0x1d0f44 (FUN_00fb0ed6)
- Branch census: `{"calls_direct": 1, "returns": 1}`
- Mnemonic profile: push:2, mov:2, pop:2, test:1, cmove:1, call:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xfc93e1

## Supported behavioral claims
This body a 10-instruction body over 26 retained bytes with 2 observed direct callers. Mnemonic profile: push:2, mov:2, pop:2, test:1, cmove:1, call:1, ret:1. Branch census: {"calls_direct": 1, "returns": 1}. Resolved callees (sample): 0x1e93e1 (FUN_00fc93e1). Direct callers (sample): 0x1c4a79 (FUN_00fa4269), 0x1d0f44 (FUN_00fb0ed6). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1eabcd; no runtime behavior is claimed.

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
00fcabcd push ecx
00fcabce mov eax dword ptr [0x12a21e4]
00fcabd3 test eax eax
00fcabd5 push 6
00fcabd7 pop ecx
00fcabd8 cmove eax ecx
00fcabdb mov dword ptr [0x12a21e4] eax
00fcabe0 call 0xfc93e1
00fcabe5 pop ecx
00fcabe6 ret
```

## Acceptance
The per-RVA result in [acceptance-t293.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t293.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-293` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
