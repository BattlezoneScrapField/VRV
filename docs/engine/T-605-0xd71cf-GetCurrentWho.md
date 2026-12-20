# GetCurrentWho (0xd71cf)

- Ticket: T-605
- RVA: `0xd71cf` / VA: `0xeb71cf`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 25 bytes, decoded 25 bytes, 11 instructions
- Body SHA256: `71cb2385a10b4e6961e78f25c3b5b877a11c8abcd1fad20163292ecaaae909fa`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-605-0xd71cf.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd71cf.txt`

<!-- procedure-contracts: 0xd71cf -->

## Observed static contract
- Direct callees observed: 0xb37d (FUN_00deb37d)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "jumps_conditional": 1, "returns": 2}`
- Mnemonic profile: mov:3, pop:2, ret:2, push:1, call:1, test:1, jne:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xdeb37d, 0xeb71e0

## Supported behavioral claims
A 11-instruction body over 25 retained bytes with 0 observed direct callers. Mnemonic profile: mov:3, pop:2, ret:2, push:1, call:1, test:1, jne:1. Branch census: {"calls_direct": 1, "jumps_conditional": 1, "returns": 2}. Resolved callees (sample): 0xb37d (FUN_00deb37d). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd71cf; no runtime behavior is claimed.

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
00eb71cf push ebp
00eb71d0 mov ebp esp
00eb71d2 mov ecx dword ptr [ebp + 8]
00eb71d5 call 0xdeb37d
00eb71da test eax eax
00eb71dc jne 0xeb71e0
00eb71de pop ebp
00eb71df ret
00eb71e0 mov eax dword ptr [eax + 0x444]
00eb71e6 pop ebp
00eb71e7 ret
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
