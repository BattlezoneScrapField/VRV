# FUN_00deecb0 (0xecb0)

- Ticket: T-334
- RVA: `0xecb0` / VA: `0xdeecb0`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 53 bytes, decoded 53 bytes, 22 instructions
- Body SHA256: `3f627f7aee5c8df08fed6a14c84b3fc83c18bda0ccb9af93b8bda3a0c6a068e6`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-334-0xecb0.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xecb0.txt`

<!-- procedure-contracts: 0xecb0 -->

## Observed static contract
- Direct callees observed: 0xbfe79 (FUN_00e9fe79), 0x32c88b (FUN_0110c88b), 0xabb0 (guard_check_icall)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: push:5, mov:4, pop:4, call:3, test:2, je:1, jne:1, jmp:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0xe9fe79, 0xdeecde, 0xdeecd4, 0x110c88b, 0xdeecde, 0xdeabb0

## Supported behavioral claims
This body a 22-instruction body over 53 retained bytes with 0 observed direct callers. Mnemonic profile: push:5, mov:4, pop:4, call:3, test:2, je:1, jne:1, jmp:1. Branch census: {"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0xbfe79 (FUN_00e9fe79), 0x32c88b (FUN_0110c88b), 0xabb0 (guard_check_icall). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xecb0; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 22 instructions)
```asm
00deecb0 push ebp
00deecb1 mov ebp esp
00deecb3 push esi
00deecb4 mov esi ecx
00deecb6 call 0xe9fe79
00deecbb test byte ptr [ebp + 8] 1
00deecbf je 0xdeecde
00deecc1 test byte ptr [ebp + 8] 4
00deecc5 jne 0xdeecd4
00deecc7 push esi
00deecc8 mov ecx 0x14ad208
00deeccd call 0x110c88b
00deecd2 jmp 0xdeecde
00deecd4 push 0x60
00deecd6 push esi
00deecd7 call 0xdeabb0
00deecdc pop ecx
00deecdd pop ecx
00deecde mov eax esi
00deece0 pop esi
00deece1 pop ebp
00deece2 ret 4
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
