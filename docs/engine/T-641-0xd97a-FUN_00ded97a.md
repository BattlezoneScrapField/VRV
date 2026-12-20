# FUN_00ded97a (0xd97a)

- Ticket: T-641
- RVA: `0xd97a` / VA: `0xded97a`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 6 bytes, decoded 6 bytes, 2 instructions
- Body SHA256: `883fb8f230c2fabd35eae28bd6add3e07be8a6eeeac35e0d75ed0be42753cad4`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-641-0xd97a.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd97a.txt`

<!-- procedure-contracts: 0xd97a -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (3 total): 0xd992 (FUN_00ded980), 0x18cf9 (FUN_00df8ce7), 0x744a4 (unnamed)
- Branch census: `{"returns": 1}`
- Mnemonic profile: mov:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: none

## Supported behavioral claims
A 2-instruction body over 6 retained bytes with 3 observed direct callers. Mnemonic profile: mov:1, ret:1. Branch census: {"returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0xd992 (FUN_00ded980), 0x18cf9 (FUN_00df8ce7), 0x744a4 (unnamed). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd97a; no runtime behavior is claimed.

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
00ded97a mov eax 0xb6d8ba0
00ded97f ret
```

## Acceptance
The per-RVA result in [acceptance-t641.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t641.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-641` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
