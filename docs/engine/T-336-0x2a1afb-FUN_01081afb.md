# FUN_01081afb (0x2a1afb)

- Ticket: T-336
- RVA: `0x2a1afb` / VA: `0x1081afb`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 25 bytes, decoded 25 bytes, 12 instructions
- Body SHA256: `425d96fc0c95b8a2fe1ebf11df9ec6fed76ebd409596424c8825c62a3d41d4f5`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-336-0x2a1afb.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x2a1afb.txt`

<!-- procedure-contracts: 0x2a1afb -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (7 total): 0x29a813 (FUN_0107a794), 0x29a8a4 (FUN_0107a81e), 0x29c22d (FUN_0107c0d4), 0x29c27c (FUN_0107c23a), 0x29c2ae (FUN_0107c23a), 0x2a1be2 (FUN_01081ba5), 0x2a1c61 (FUN_01081beb)
- Branch census: `{"calls_indirect": 1, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: mov:3, push:2, xor:1, test:1, je:1, call:1, and:1, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0x1081b12, 0x1133144

## Supported behavioral claims
This body a 12-instruction body over 25 retained bytes with 7 observed direct callers. Mnemonic profile: mov:3, push:2, xor:1, test:1, je:1, call:1, and:1, pop:1. Branch census: {"calls_indirect": 1, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0x29a813 (FUN_0107a794), 0x29a8a4 (FUN_0107a81e), 0x29c22d (FUN_0107c0d4), 0x29c27c (FUN_0107c23a), 0x29c2ae (FUN_0107c23a), 0x2a1be2 (FUN_01081ba5). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x2a1afb; no runtime behavior is claimed.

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
01081afb push esi
01081afc mov esi ecx
01081afe xor al al
01081b00 mov ecx dword ptr [esi]
01081b02 test ecx ecx
01081b04 je 0x1081b12
01081b06 push ecx
01081b07 call dword ptr [0x1133144]
01081b0d and dword ptr [esi] 0
01081b10 mov al 1
01081b12 pop esi
01081b13 ret
```

## Acceptance
The per-RVA result in [acceptance-t336.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t336.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-336` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
