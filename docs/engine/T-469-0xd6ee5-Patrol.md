# Patrol (0xd6ee5)

- Ticket: T-469
- RVA: `0xd6ee5` / VA: `0xeb6ee5`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 32 bytes, decoded 32 bytes, 11 instructions
- Body SHA256: `368cd67158c28aa52dea28c93e6fe6a2c7a27415fe81b4e4d6af3d2b5e423779`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-469-0xd6ee5.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd6ee5.txt`

<!-- procedure-contracts: 0xd6ee5 -->

## Observed static contract
- Direct callees observed: 0xd71a1 (SetIndependence), 0xd6c46 (SetPathType)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 2, "jumps_direct": 1}`
- Mnemonic profile: push:5, call:2, mov:1, add:1, pop:1, jmp:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0xeb71a1, 0xeb6c46, 0xeb70da

## Supported behavioral claims
A 11-instruction body over 32 retained bytes with 0 observed direct callers. Mnemonic profile: push:5, call:2, mov:1, add:1, pop:1, jmp:1. Branch census: {"calls_direct": 2, "jumps_direct": 1}. Resolved callees (sample): 0xd71a1 (SetIndependence), 0xd6c46 (SetPathType). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd6ee5; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 11 instructions)
```asm
00eb6ee5 push ebp
00eb6ee6 mov ebp esp
00eb6ee8 push 1
00eb6eea push dword ptr [ebp + 8]
00eb6eed call 0xeb71a1
00eb6ef2 push 2
00eb6ef4 push dword ptr [ebp + 0xc]
00eb6ef7 call 0xeb6c46
00eb6efc add esp 0x10
00eb6eff pop ebp
00eb6f00 jmp 0xeb70da
```

## Acceptance
The per-RVA result in [acceptance-t469.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t469.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-469` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
