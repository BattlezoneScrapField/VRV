# FUN_00deea22 (0xea22)

- Ticket: T-334
- RVA: `0xea22` / VA: `0xdeea22`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 56 bytes, decoded 56 bytes, 22 instructions
- Body SHA256: `9487b92fcd2dbe26ec0b2afe5bab8b8855590f6202c4a8d884a6cb83ca570d61`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-334-0xea22.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xea22.txt`

<!-- procedure-contracts: 0xea22 -->

## Observed static contract
- Direct callees observed: 0xbd34e (FUN_00e9d34e), 0x32c88b (FUN_0110c88b), 0xabb0 (guard_check_icall)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: push:5, mov:4, pop:4, call:3, test:2, je:1, jne:1, jmp:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0xe9d34e, 0xdeea53, 0xdeea46, 0x110c88b, 0xdeea53, 0xdeabb0

## Supported behavioral claims
This body a 22-instruction body over 56 retained bytes with 0 observed direct callers. Mnemonic profile: push:5, mov:4, pop:4, call:3, test:2, je:1, jne:1, jmp:1. Branch census: {"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0xbd34e (FUN_00e9d34e), 0x32c88b (FUN_0110c88b), 0xabb0 (guard_check_icall). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xea22; no runtime behavior is claimed.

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
00deea22 push ebp
00deea23 mov ebp esp
00deea25 push esi
00deea26 mov esi ecx
00deea28 call 0xe9d34e
00deea2d test byte ptr [ebp + 8] 1
00deea31 je 0xdeea53
00deea33 test byte ptr [ebp + 8] 4
00deea37 jne 0xdeea46
00deea39 push esi
00deea3a mov ecx 0x14a8950
00deea3f call 0x110c88b
00deea44 jmp 0xdeea53
00deea46 push 0x188
00deea4b push esi
00deea4c call 0xdeabb0
00deea51 pop ecx
00deea52 pop ecx
00deea53 mov eax esi
00deea55 pop esi
00deea56 pop ebp
00deea57 ret 4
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
