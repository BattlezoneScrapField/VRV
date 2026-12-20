# Retreat (0xd6ed0)

- Ticket: T-605
- RVA: `0xd6ed0` / VA: `0xeb6ed0`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 21 bytes, decoded 21 bytes, 9 instructions
- Body SHA256: `95cc1fd17ab4a2bb78187add95dd4426845f567053ad02a79fd5c4088a0ceaad`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-605-0xd6ed0.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd6ed0.txt`

<!-- procedure-contracts: 0xd6ed0 -->

## Observed static contract
- Direct callees observed: 0xd71a1 (SetIndependence)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "jumps_direct": 1}`
- Mnemonic profile: push:3, pop:3, mov:1, call:1, jmp:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xeb71a1, 0xeb70da

## Supported behavioral claims
A 9-instruction body over 21 retained bytes with 0 observed direct callers. Mnemonic profile: push:3, pop:3, mov:1, call:1, jmp:1. Branch census: {"calls_direct": 1, "jumps_direct": 1}. Resolved callees (sample): 0xd71a1 (SetIndependence). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd6ed0; no runtime behavior is claimed.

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
00eb6ed0 push ebp
00eb6ed1 mov ebp esp
00eb6ed3 push 0
00eb6ed5 push dword ptr [ebp + 8]
00eb6ed8 call 0xeb71a1
00eb6edd pop ecx
00eb6ede pop ecx
00eb6edf pop ebp
00eb6ee0 jmp 0xeb70da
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
