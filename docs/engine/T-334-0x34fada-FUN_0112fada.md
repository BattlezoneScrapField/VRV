# FUN_0112fada (0x34fada)

- Ticket: T-334
- RVA: `0x34fada` / VA: `0x112fada`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 20 bytes, decoded 20 bytes, 6 instructions
- Body SHA256: `e9b727318e58c8d3997bf25baf01bbae0f521db3d14febc3c8e820094f35390b`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-334-0x34fada.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x34fada.txt`

<!-- procedure-contracts: 0x34fada -->

## Observed static contract
- Direct callees observed: 0x7366c (`eh_vector_destructor_iterator')
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "returns": 1}`
- Mnemonic profile: push:4, call:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xdeae1d, 0xe5366c

## Supported behavioral claims
This body a 6-instruction body over 20 retained bytes with 0 observed direct callers. Mnemonic profile: push:4, call:1, ret:1. Branch census: {"calls_direct": 1, "returns": 1}. Resolved callees (sample): 0x7366c (`eh_vector_destructor_iterator'). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x34fada; no runtime behavior is claimed.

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
0112fada push 0xdeae1d
0112fadf push 0x18
0112fae1 push 0xc
0112fae3 push 0x1573e78
0112fae8 call 0xe5366c
0112faed ret
```

## Acceptance
The per-RVA result in [acceptance-t334.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t334.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-334` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
