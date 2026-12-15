# FUN_00deae43 (0xae43)

- Ticket: T-379
- RVA: `0xae43` / VA: `0xdeae43`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 13 bytes, decoded 13 bytes, 6 instructions
- Body SHA256: `1c54901569a66cf7cad773d532426d3d8d34ced1019931d753b33db4ec35caf6`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-379-0xae43.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xae43.txt`

<!-- procedure-contracts: 0xae43 -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (0 total): none observed
- Branch census: `{"returns": 1}`
- Mnemonic profile: mov:4, xor:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: none

## Supported behavioral claims
This body a 6-instruction body over 13 retained bytes with 0 observed direct callers. Mnemonic profile: mov:4, xor:1, ret:1. Branch census: {"returns": 1}. Resolved callees (sample): none. Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xae43; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 6 instructions)
```asm
00deae43 xor eax eax
00deae45 mov dword ptr [ecx] eax
00deae47 mov dword ptr [ecx + 4] eax
00deae4a mov dword ptr [ecx + 8] eax
00deae4d mov eax ecx
00deae4f ret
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
