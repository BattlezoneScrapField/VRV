# FUN_00fcdabc (0x1edabc)

- Ticket: T-555
- RVA: `0x1edabc` / VA: `0xfcdabc`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 36 bytes, decoded 36 bytes, 9 instructions
- Body SHA256: `b841b7720ed5a6e58130efdbb84381efbeaa7f8ba7a46df79a9fc9cdd530f8d6`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-555-0x1edabc.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1edabc.txt`

<!-- procedure-contracts: 0x1edabc -->

## Observed static contract
- Direct callees observed: 0x1e56f2 (FUN_00fc56f2)
- Direct callers observed (3 total): 0x1d29c7 (FUN_00fb2949), 0x1d5b62 (FUN_00fb5b1a), 0x1eda7e (FUN_00fcda5b)
- Branch census: `{"calls_direct": 1, "calls_indirect": 1, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: mov:2, call:2, push:1, cmp:1, je:1, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xfc56f2, 0xfcdade, 0x1133694

## Supported behavioral claims
A 9-instruction body over 36 retained bytes with 3 observed direct callers. Mnemonic profile: mov:2, call:2, push:1, cmp:1, je:1, pop:1, ret:1. Branch census: {"calls_direct": 1, "calls_indirect": 1, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0x1e56f2 (FUN_00fc56f2). Direct callers (sample): 0x1d29c7 (FUN_00fb2949), 0x1d5b62 (FUN_00fb5b1a), 0x1eda7e (FUN_00fcda5b). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1edabc; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 9 instructions)
```asm
00fcdabc push ecx
00fcdabd mov ecx dword ptr [0x12a21a0]
00fcdac3 call 0xfc56f2
00fcdac8 cmp byte ptr [0x12a2393] 0
00fcdacf je 0xfcdade
00fcdad1 call dword ptr [0x1133694]
00fcdad7 mov byte ptr [0x12a2393] 0
00fcdade pop ecx
00fcdadf ret
```

## Acceptance
The per-RVA result in [acceptance-t555.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t555.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-555` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
