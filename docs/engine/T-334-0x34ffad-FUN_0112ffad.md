# FUN_0112ffad (0x34ffad)

- Ticket: T-334
- RVA: `0x34ffad` / VA: `0x112ffad`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 20 bytes, decoded 20 bytes, 6 instructions
- Body SHA256: `3ae330efe271fec8e1698d0c706fc361ac5f3700d2905624c4ce1af66f11abc5`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-334-0x34ffad.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x34ffad.txt`

<!-- procedure-contracts: 0x34ffad -->

## Observed static contract
- Direct callees observed: 0x7366c (`eh_vector_destructor_iterator')
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "returns": 1}`
- Mnemonic profile: push:4, call:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xdeb2f6, 0xe5366c

## Supported behavioral claims
This body a 6-instruction body over 20 retained bytes with 0 observed direct callers. Mnemonic profile: push:4, call:1, ret:1. Branch census: {"calls_direct": 1, "returns": 1}. Resolved callees (sample): 0x7366c (`eh_vector_destructor_iterator'). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x34ffad; no runtime behavior is claimed.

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
0112ffad push 0xdeb2f6
0112ffb2 push 8
0112ffb4 push 0x10
0112ffb6 push 0x1606de0
0112ffbb call 0xe5366c
0112ffc0 ret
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
