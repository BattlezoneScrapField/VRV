# FUN_00defd36 (0xfd36)

- Ticket: T-333
- RVA: `0xfd36` / VA: `0xdefd36`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 56 bytes, decoded 56 bytes, 22 instructions
- Body SHA256: `8ffe80e91cca22d96e9ef39e50d6141c00801fc19c733e71e8748be9434d13e3`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-333-0xfd36.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xfd36.txt`

<!-- procedure-contracts: 0xfd36 -->

## Observed static contract
- Direct callees observed: 0xcfee3 (FUN_00eafee3), 0x32c88b (FUN_0110c88b), 0xabb0 (guard_check_icall)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: push:5, mov:4, pop:4, call:3, test:2, je:1, jne:1, jmp:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0xeafee3, 0xdefd67, 0xdefd5a, 0x110c88b, 0xdefd67, 0xdeabb0

## Supported behavioral claims
This body a 22-instruction body over 56 retained bytes with 0 observed direct callers. Mnemonic profile: push:5, mov:4, pop:4, call:3, test:2, je:1, jne:1, jmp:1. Branch census: {"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0xcfee3 (FUN_00eafee3), 0x32c88b (FUN_0110c88b), 0xabb0 (guard_check_icall). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xfd36; no runtime behavior is claimed.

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
00defd36 push ebp
00defd37 mov ebp esp
00defd39 push esi
00defd3a mov esi ecx
00defd3c call 0xeafee3
00defd41 test byte ptr [ebp + 8] 1
00defd45 je 0xdefd67
00defd47 test byte ptr [ebp + 8] 4
00defd4b jne 0xdefd5a
00defd4d push esi
00defd4e mov ecx 0x14b31c8
00defd53 call 0x110c88b
00defd58 jmp 0xdefd67
00defd5a push 0x158
00defd5f push esi
00defd60 call 0xdeabb0
00defd65 pop ecx
00defd66 pop ecx
00defd67 mov eax esi
00defd69 pop esi
00defd6a pop ebp
00defd6b ret 4
```

## Acceptance
The per-RVA result in [acceptance-t333.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t333.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-333` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
