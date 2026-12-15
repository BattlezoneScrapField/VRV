# FUN_00decc36 (0xcc36)

- Ticket: T-334
- RVA: `0xcc36` / VA: `0xdecc36`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 53 bytes, decoded 53 bytes, 22 instructions
- Body SHA256: `0ced1f5bbcdff75f3ce62987c393af77f8447b3f4b24f4a7abcf638e37c10443`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-334-0xcc36.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xcc36.txt`

<!-- procedure-contracts: 0xcc36 -->

## Observed static contract
- Direct callees observed: 0xa8d90 (FUN_00e88d90), 0x32c88b (FUN_0110c88b), 0xabb0 (guard_check_icall)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: push:5, mov:4, pop:4, call:3, test:2, je:1, jne:1, jmp:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0xe88d90, 0xdecc64, 0xdecc5a, 0x110c88b, 0xdecc64, 0xdeabb0

## Supported behavioral claims
This body a 22-instruction body over 53 retained bytes with 0 observed direct callers. Mnemonic profile: push:5, mov:4, pop:4, call:3, test:2, je:1, jne:1, jmp:1. Branch census: {"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0xa8d90 (FUN_00e88d90), 0x32c88b (FUN_0110c88b), 0xabb0 (guard_check_icall). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xcc36; no runtime behavior is claimed.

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
00decc36 push ebp
00decc37 mov ebp esp
00decc39 push esi
00decc3a mov esi ecx
00decc3c call 0xe88d90
00decc41 test byte ptr [ebp + 8] 1
00decc45 je 0xdecc64
00decc47 test byte ptr [ebp + 8] 4
00decc4b jne 0xdecc5a
00decc4d push esi
00decc4e mov ecx 0x1497cd0
00decc53 call 0x110c88b
00decc58 jmp 0xdecc64
00decc5a push 0x60
00decc5c push esi
00decc5d call 0xdeabb0
00decc62 pop ecx
00decc63 pop ecx
00decc64 mov eax esi
00decc66 pop esi
00decc67 pop ebp
00decc68 ret 4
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
