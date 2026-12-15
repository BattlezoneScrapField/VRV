# FUN_00deea8f (0xea8f)

- Ticket: T-334
- RVA: `0xea8f` / VA: `0xdeea8f`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 53 bytes, decoded 53 bytes, 22 instructions
- Body SHA256: `733c9ecb4a63c9f9b46fd31c99c8c990849dec82af45c2c9d2e2529f573e55a3`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-334-0xea8f.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xea8f.txt`

<!-- procedure-contracts: 0xea8f -->

## Observed static contract
- Direct callees observed: 0xbd86c (FUN_00e9d86c), 0x32c88b (FUN_0110c88b), 0xabb0 (guard_check_icall)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: push:5, mov:4, pop:4, call:3, test:2, je:1, jne:1, jmp:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0xe9d86c, 0xdeeabd, 0xdeeab3, 0x110c88b, 0xdeeabd, 0xdeabb0

## Supported behavioral claims
This body a 22-instruction body over 53 retained bytes with 0 observed direct callers. Mnemonic profile: push:5, mov:4, pop:4, call:3, test:2, je:1, jne:1, jmp:1. Branch census: {"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0xbd86c (FUN_00e9d86c), 0x32c88b (FUN_0110c88b), 0xabb0 (guard_check_icall). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xea8f; no runtime behavior is claimed.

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
00deea8f push ebp
00deea90 mov ebp esp
00deea92 push esi
00deea93 mov esi ecx
00deea95 call 0xe9d86c
00deea9a test byte ptr [ebp + 8] 1
00deea9e je 0xdeeabd
00deeaa0 test byte ptr [ebp + 8] 4
00deeaa4 jne 0xdeeab3
00deeaa6 push esi
00deeaa7 mov ecx 0x14a88f8
00deeaac call 0x110c88b
00deeab1 jmp 0xdeeabd
00deeab3 push 0x60
00deeab5 push esi
00deeab6 call 0xdeabb0
00deeabb pop ecx
00deeabc pop ecx
00deeabd mov eax esi
00deeabf pop esi
00deeac0 pop ebp
00deeac1 ret 4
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
