# FUN_0108c6bb (0x2ac6bb)

- Ticket: T-337
- RVA: `0x2ac6bb` / VA: `0x108c6bb`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 24 bytes, decoded 24 bytes, 7 instructions
- Body SHA256: `0577ebd6eea0aef3bb32afef08f1a8aa3fda360f11e6d7d8a8964adba84fb645`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-337-0x2ac6bb.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x2ac6bb.txt`

<!-- procedure-contracts: 0x2ac6bb -->

## Observed static contract
- Direct callees observed: 0x2abc35 (FUN_0108bc35)
- Direct callers observed (3 total): 0x29783e (FUN_0107779e), 0x2ab22a (unnamed), 0x2abced (FUN_0108bc76)
- Branch census: `{"calls_direct": 1, "returns": 1}`
- Mnemonic profile: mov:3, push:1, call:1, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0x108c0a8, 0x108bc35

## Supported behavioral claims
This body a 7-instruction body over 24 retained bytes with 3 observed direct callers. Mnemonic profile: mov:3, push:1, call:1, pop:1, ret:1. Branch census: {"calls_direct": 1, "returns": 1}. Resolved callees (sample): 0x2abc35 (FUN_0108bc35). Direct callers (sample): 0x29783e (FUN_0107779e), 0x2ab22a (unnamed), 0x2abced (FUN_0108bc76). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x2ac6bb; no runtime behavior is claimed.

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
0108c6bb push dword ptr [esp + 4]
0108c6bf mov byte ptr [ecx + 0x5c] 0
0108c6c3 mov edx ecx
0108c6c5 mov ecx 0x108c0a8
0108c6ca call 0x108bc35
0108c6cf pop ecx
0108c6d0 ret 4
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
