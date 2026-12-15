# FUN_00dfebde (0x1ebde)

- Ticket: T-332
- RVA: `0x1ebde` / VA: `0xdfebde`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 19 bytes, decoded 19 bytes, 9 instructions
- Body SHA256: `b3659cd168803f8c5463b743e9f0648c4da9ceb7ed867b6f7882f86423f0a2f4`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-332-0x1ebde.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1ebde.txt`

<!-- procedure-contracts: 0x1ebde -->

## Observed static contract
- Direct callees observed: 0xb26e (FUN_00deb26e)
- Direct callers observed (2 total): 0x1f33f (unnamed), 0x1f3b9 (unnamed)
- Branch census: `{"calls_direct": 1, "returns": 1}`
- Mnemonic profile: push:3, pop:3, mov:1, call:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xdeb26e

## Supported behavioral claims
This body a 9-instruction body over 19 retained bytes with 2 observed direct callers. Mnemonic profile: push:3, pop:3, mov:1, call:1, ret:1. Branch census: {"calls_direct": 1, "returns": 1}. Resolved callees (sample): 0xb26e (FUN_00deb26e). Direct callers (sample): 0x1f33f (unnamed), 0x1f3b9 (unnamed). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1ebde; no runtime behavior is claimed.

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
00dfebde push ebp
00dfebdf mov ebp esp
00dfebe1 push 0x4c
00dfebe3 push dword ptr [ebp + 8]
00dfebe6 call 0xdeb26e
00dfebeb pop ecx
00dfebec pop ecx
00dfebed pop ebp
00dfebee ret 8
```

## Acceptance
The per-RVA result in [acceptance-t332.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t332.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-332` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
