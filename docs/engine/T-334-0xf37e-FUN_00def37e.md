# FUN_00def37e (0xf37e)

- Ticket: T-334
- RVA: `0xf37e` / VA: `0xdef37e`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 56 bytes, decoded 56 bytes, 22 instructions
- Body SHA256: `40bb212c92cc3f1884db1c40e40ae43af8b211c892845d50d520eaf45b047582`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-334-0xf37e.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xf37e.txt`

<!-- procedure-contracts: 0xf37e -->

## Observed static contract
- Direct callees observed: 0xc2a28 (FUN_00ea2a28), 0x32c88b (FUN_0110c88b), 0xabb0 (guard_check_icall)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: push:5, mov:4, pop:4, call:3, test:2, je:1, jne:1, jmp:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0xea2a28, 0xdef3af, 0xdef3a2, 0x110c88b, 0xdef3af, 0xdeabb0

## Supported behavioral claims
This body a 22-instruction body over 56 retained bytes with 0 observed direct callers. Mnemonic profile: push:5, mov:4, pop:4, call:3, test:2, je:1, jne:1, jmp:1. Branch census: {"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0xc2a28 (FUN_00ea2a28), 0x32c88b (FUN_0110c88b), 0xabb0 (guard_check_icall). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xf37e; no runtime behavior is claimed.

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
00def37e push ebp
00def37f mov ebp esp
00def381 push esi
00def382 mov esi ecx
00def384 call 0xea2a28
00def389 test byte ptr [ebp + 8] 1
00def38d je 0xdef3af
00def38f test byte ptr [ebp + 8] 4
00def393 jne 0xdef3a2
00def395 push esi
00def396 mov ecx 0x14ad6b8
00def39b call 0x110c88b
00def3a0 jmp 0xdef3af
00def3a2 push 0x158
00def3a7 push esi
00def3a8 call 0xdeabb0
00def3ad pop ecx
00def3ae pop ecx
00def3af mov eax esi
00def3b1 pop esi
00def3b2 pop ebp
00def3b3 ret 4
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
