# FUN_00deca70 (0xca70)

- Ticket: T-568
- RVA: `0xca70` / VA: `0xdeca70`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 3 bytes, decoded 3 bytes, 2 instructions
- Body SHA256: `e18aacce29affcdddaa5f641ac1ec12552e0fe9d066e6408941b1792818b8619`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-568-0xca70.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xca70.txt`

<!-- procedure-contracts: 0xca70 -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (6 total): 0x731e8 (___scrt_initialize_crt), 0x731f5 (___scrt_initialize_crt), 0x73200 (___scrt_initialize_crt), 0x73377 (___scrt_uninitialize_crt), 0x7337f (___scrt_uninitialize_crt), 0x737f9 (unnamed)
- Branch census: `{"returns": 1}`
- Mnemonic profile: mov:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: none

## Supported behavioral claims
A 2-instruction body over 3 retained bytes with 6 observed direct callers. Mnemonic profile: mov:1, ret:1. Branch census: {"returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0x731e8 (___scrt_initialize_crt), 0x731f5 (___scrt_initialize_crt), 0x73200 (___scrt_initialize_crt), 0x73377 (___scrt_uninitialize_crt), 0x7337f (___scrt_uninitialize_crt), 0x737f9 (unnamed). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xca70; no runtime behavior is claimed.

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
00deca70 mov al 1
00deca72 ret
```

## Acceptance
The per-RVA result in [acceptance-t568.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t568.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-568` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
