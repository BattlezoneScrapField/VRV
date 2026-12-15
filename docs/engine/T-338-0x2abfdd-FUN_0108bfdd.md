# FUN_0108bfdd (0x2abfdd)

- Ticket: T-338
- RVA: `0x2abfdd` / VA: `0x108bfdd`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 22 bytes, decoded 22 bytes, 8 instructions
- Body SHA256: `8c572b5d1c1927664786c3be6113be1f3411fec80c39c7a676d88a4dcc0b72b2`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-338-0x2abfdd.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x2abfdd.txt`

<!-- procedure-contracts: 0x2abfdd -->

## Observed static contract
- Direct callees observed: 0x2ac017 (FUN_0108c017)
- Direct callers observed (1 total): 0x2ac5b3 (FUN_0108c5a5)
- Branch census: `{"calls_direct": 1, "returns": 1}`
- Mnemonic profile: mov:3, push:1, call:1, and:1, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0x108c017, 0x11cbcf0

## Supported behavioral claims
This body a 8-instruction body over 22 retained bytes with 1 observed direct callers. Mnemonic profile: mov:3, push:1, call:1, and:1, pop:1, ret:1. Branch census: {"calls_direct": 1, "returns": 1}. Resolved callees (sample): 0x2ac017 (FUN_0108c017). Direct callers (sample): 0x2ac5b3 (FUN_0108c5a5). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x2abfdd; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 8 instructions)
```asm
0108bfdd push esi
0108bfde mov esi ecx
0108bfe0 call 0x108c017
0108bfe5 and dword ptr [esi + 0x60] 0
0108bfe9 mov eax esi
0108bfeb mov dword ptr [esi] 0x11cbcf0
0108bff1 pop esi
0108bff2 ret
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
