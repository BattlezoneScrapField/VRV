# FUN_0108d3fd (0x2ad3fd)

- Ticket: T-337
- RVA: `0x2ad3fd` / VA: `0x108d3fd`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 16 bytes, decoded 16 bytes, 4 instructions
- Body SHA256: `543700e39a5511d6c3b3519a0aed9f30699a34a980b14ee77f07bcacfbb3b680`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-337-0x2ad3fd.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x2ad3fd.txt`

<!-- procedure-contracts: 0x2ad3fd -->

## Observed static contract
- Direct callees observed: 0x2ad462 (FUN_0108d462)
- Direct callers observed (1 total): 0x2aef85 (FUN_0108eb68)
- Branch census: `{"calls_direct": 1, "returns": 1}`
- Mnemonic profile: push:2, call:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0x108d462

## Supported behavioral claims
This body a 4-instruction body over 16 retained bytes with 1 observed direct callers. Mnemonic profile: push:2, call:1, ret:1. Branch census: {"calls_direct": 1, "returns": 1}. Resolved callees (sample): 0x2ad462 (FUN_0108d462). Direct callers (sample): 0x2aef85 (FUN_0108eb68). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x2ad3fd; no runtime behavior is claimed.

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
0108d3fd push 0
0108d3ff push dword ptr [ecx + 0x868]
0108d405 call 0x108d462
0108d40a ret 4
```

## Acceptance
The per-RVA result in [acceptance-t337.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t337.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-337` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
