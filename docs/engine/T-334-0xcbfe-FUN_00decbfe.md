# FUN_00decbfe (0xcbfe)

- Ticket: T-334
- RVA: `0xcbfe` / VA: `0xdecbfe`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 56 bytes, decoded 56 bytes, 22 instructions
- Body SHA256: `e8ceac5ab4aaca0b3590e38c9e31dfafe1e33c16ef5d047c1ea08ef766c3b7f1`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-334-0xcbfe.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xcbfe.txt`

<!-- procedure-contracts: 0xcbfe -->

## Observed static contract
- Direct callees observed: 0xa8b02 (FUN_00e88b02), 0x32c88b (FUN_0110c88b), 0xabb0 (guard_check_icall)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: push:5, mov:4, pop:4, call:3, test:2, je:1, jne:1, jmp:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0xe88b02, 0xdecc2f, 0xdecc22, 0x110c88b, 0xdecc2f, 0xdeabb0

## Supported behavioral claims
This body a 22-instruction body over 56 retained bytes with 0 observed direct callers. Mnemonic profile: push:5, mov:4, pop:4, call:3, test:2, je:1, jne:1, jmp:1. Branch census: {"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0xa8b02 (FUN_00e88b02), 0x32c88b (FUN_0110c88b), 0xabb0 (guard_check_icall). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xcbfe; no runtime behavior is claimed.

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
00decbfe push ebp
00decbff mov ebp esp
00decc01 push esi
00decc02 mov esi ecx
00decc04 call 0xe88b02
00decc09 test byte ptr [ebp + 8] 1
00decc0d je 0xdecc2f
00decc0f test byte ptr [ebp + 8] 4
00decc13 jne 0xdecc22
00decc15 push esi
00decc16 mov ecx 0x1497d28
00decc1b call 0x110c88b
00decc20 jmp 0xdecc2f
00decc22 push 0x158
00decc27 push esi
00decc28 call 0xdeabb0
00decc2d pop ecx
00decc2e pop ecx
00decc2f mov eax esi
00decc31 pop esi
00decc32 pop ebp
00decc33 ret 4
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
