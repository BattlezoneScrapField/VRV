# FUN_00fb0e8c (0x1d0e8c)

- Ticket: T-643
- RVA: `0x1d0e8c` / VA: `0xfb0e8c`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 20 bytes, decoded 20 bytes, 7 instructions
- Body SHA256: `295e0962234eabf0bd28ab02081a445f3ceff13f2857b3a9b220c6c03b73afb1`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-643-0x1d0e8c.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1d0e8c.txt`

<!-- procedure-contracts: 0x1d0e8c -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (2 total): 0x216ea0 (FUN_00ff697c), 0x21758d (unnamed)
- Branch census: `{"calls_indirect": 1, "returns": 1}`
- Mnemonic profile: push:4, call:1, add:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0x1133958

## Supported behavioral claims
A 7-instruction body over 20 retained bytes with 2 observed direct callers. Mnemonic profile: push:4, call:1, add:1, ret:1. Branch census: {"calls_indirect": 1, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0x216ea0 (FUN_00ff697c), 0x21758d (unnamed). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1d0e8c; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 7 instructions)
```asm
00fb0e8c push -1
00fb0e8e push ecx
00fb0e8f push 0x20
00fb0e91 push 0x12a23e0
00fb0e96 call dword ptr [0x1133958]
00fb0e9c add esp 0x10
00fb0e9f ret
```

## Acceptance
The per-RVA result in [acceptance-t643.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t643.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-643` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
