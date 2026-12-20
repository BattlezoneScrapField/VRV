# Retreat (0xd6ebb)

- Ticket: T-605
- RVA: `0xd6ebb` / VA: `0xeb6ebb`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 21 bytes, decoded 21 bytes, 9 instructions
- Body SHA256: `bc383f2c4a62e37c80e2863c36bd60c0d98f7478b93693a4840510333325bf2a`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-605-0xd6ebb.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd6ebb.txt`

<!-- procedure-contracts: 0xd6ebb -->

## Observed static contract
- Direct callees observed: 0xd71a1 (SetIndependence)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "jumps_direct": 1}`
- Mnemonic profile: push:3, pop:3, mov:1, call:1, jmp:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xeb71a1, 0xeb7042

## Supported behavioral claims
A 9-instruction body over 21 retained bytes with 0 observed direct callers. Mnemonic profile: push:3, pop:3, mov:1, call:1, jmp:1. Branch census: {"calls_direct": 1, "jumps_direct": 1}. Resolved callees (sample): 0xd71a1 (SetIndependence). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd6ebb; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 9 instructions)
```asm
00eb6ebb push ebp
00eb6ebc mov ebp esp
00eb6ebe push 0
00eb6ec0 push dword ptr [ebp + 8]
00eb6ec3 call 0xeb71a1
00eb6ec8 pop ecx
00eb6ec9 pop ecx
00eb6eca pop ebp
00eb6ecb jmp 0xeb7042
```

## Acceptance
The per-RVA result in [acceptance-t605.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t605.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-605` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
