# FUN_00ebfdac (0xdfdac)

- Ticket: T-308
- RVA: `0xdfdac` / VA: `0xebfdac`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 14 bytes, decoded 14 bytes, 4 instructions
- Body SHA256: `c32ea9720866e2ae803410bab0694d0f2884b08c9ff0645e158d6a3efcaa667e`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-308-0xdfdac.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xdfdac.txt`

<!-- procedure-contracts: 0xdfdac -->

## Observed static contract
- Direct callees observed: 0xe07dc (FUN_00ec07dc)
- Direct callers observed (1 total): 0xdfded (FUN_00ebfdc0)
- Branch census: `{"calls_direct": 1, "returns": 1}`
- Mnemonic profile: mov:2, call:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xec07dc, 0x118e948

## Supported behavioral claims
This body a 4-instruction body over 14 retained bytes with 1 observed direct callers. Mnemonic profile: mov:2, call:1, ret:1. Branch census: {"calls_direct": 1, "returns": 1}. Resolved callees (sample): 0xe07dc (FUN_00ec07dc). Direct callers (sample): 0xdfded (FUN_00ebfdc0). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xdfdac; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 4 instructions)
```asm
00ebfdac call 0xec07dc
00ebfdb1 mov dword ptr [ecx] 0x118e948
00ebfdb7 mov eax ecx
00ebfdb9 ret
```

## Acceptance
The per-RVA result in [acceptance-t308.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t308.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-308` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
