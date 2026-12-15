# FUN_00deabdd (0xabdd)

- Ticket: T-379
- RVA: `0xabdd` / VA: `0xdeabdd`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 7 bytes, decoded 7 bytes, 2 instructions
- Body SHA256: `3af55978a4c81d93e79f1e78ee9064f78da34f396e4820958b489494811f1132`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-379-0xabdd.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xabdd.txt`

<!-- procedure-contracts: 0xabdd -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (1 total): 0xda8e9 (SetBestGroup)
- Branch census: `{"returns": 1}`
- Mnemonic profile: mov:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: none

## Supported behavioral claims
This body a 2-instruction body over 7 retained bytes with 1 observed direct callers. Mnemonic profile: mov:1, ret:1. Branch census: {"returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0xda8e9 (SetBestGroup). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xabdd; no runtime behavior is claimed.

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
00deabdd mov eax dword ptr [ecx + 0x478]
00deabe3 ret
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
