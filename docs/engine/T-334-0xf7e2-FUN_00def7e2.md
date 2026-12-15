# FUN_00def7e2 (0xf7e2)

- Ticket: T-334
- RVA: `0xf7e2` / VA: `0xdef7e2`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 53 bytes, decoded 53 bytes, 22 instructions
- Body SHA256: `0f2f40c94161c32c8d9cec5e7d96e9926a8bcbd278b831d24b84a52c6357ee6a`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-334-0xf7e2.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xf7e2.txt`

<!-- procedure-contracts: 0xf7e2 -->

## Observed static contract
- Direct callees observed: 0xca0d4 (FUN_00eaa0d4), 0x32c88b (FUN_0110c88b), 0xabb0 (guard_check_icall)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: push:5, mov:4, pop:4, call:3, test:2, je:1, jne:1, jmp:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0xeaa0d4, 0xdef810, 0xdef806, 0x110c88b, 0xdef810, 0xdeabb0

## Supported behavioral claims
This body a 22-instruction body over 53 retained bytes with 0 observed direct callers. Mnemonic profile: push:5, mov:4, pop:4, call:3, test:2, je:1, jne:1, jmp:1. Branch census: {"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0xca0d4 (FUN_00eaa0d4), 0x32c88b (FUN_0110c88b), 0xabb0 (guard_check_icall). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xf7e2; no runtime behavior is claimed.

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
00def7e2 push ebp
00def7e3 mov ebp esp
00def7e5 push esi
00def7e6 mov esi ecx
00def7e8 call 0xeaa0d4
00def7ed test byte ptr [ebp + 8] 1
00def7f1 je 0xdef810
00def7f3 test byte ptr [ebp + 8] 4
00def7f7 jne 0xdef806
00def7f9 push esi
00def7fa mov ecx 0x14adb40
00def7ff call 0x110c88b
00def804 jmp 0xdef810
00def806 push 0x7c
00def808 push esi
00def809 call 0xdeabb0
00def80e pop ecx
00def80f pop ecx
00def810 mov eax esi
00def812 pop esi
00def813 pop ebp
00def814 ret 4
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
