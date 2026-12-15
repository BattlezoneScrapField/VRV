# FUN_00deead0 (0xead0)

- Ticket: T-334
- RVA: `0xead0` / VA: `0xdeead0`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 56 bytes, decoded 56 bytes, 22 instructions
- Body SHA256: `f0ea30c277ee42a5c054b0a5603f1277a930fcea9d92a3c142f40c01be99a4ad`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-334-0xead0.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xead0.txt`

<!-- procedure-contracts: 0xead0 -->

## Observed static contract
- Direct callees observed: 0xbdcd8 (FUN_00e9dcd8), 0x32c88b (FUN_0110c88b), 0xabb0 (guard_check_icall)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: push:5, mov:4, pop:4, call:3, test:2, je:1, jne:1, jmp:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0xe9dcd8, 0xdeeb01, 0xdeeaf4, 0x110c88b, 0xdeeb01, 0xdeabb0

## Supported behavioral claims
This body a 22-instruction body over 56 retained bytes with 0 observed direct callers. Mnemonic profile: push:5, mov:4, pop:4, call:3, test:2, je:1, jne:1, jmp:1. Branch census: {"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0xbdcd8 (FUN_00e9dcd8), 0x32c88b (FUN_0110c88b), 0xabb0 (guard_check_icall). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xead0; no runtime behavior is claimed.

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
00deead0 push ebp
00deead1 mov ebp esp
00deead3 push esi
00deead4 mov esi ecx
00deead6 call 0xe9dcd8
00deeadb test byte ptr [ebp + 8] 1
00deeadf je 0xdeeb01
00deeae1 test byte ptr [ebp + 8] 4
00deeae5 jne 0xdeeaf4
00deeae7 push esi
00deeae8 mov ecx 0x14a8ab0
00deeaed call 0x110c88b
00deeaf2 jmp 0xdeeb01
00deeaf4 push 0x158
00deeaf9 push esi
00deeafa call 0xdeabb0
00deeaff pop ecx
00deeb00 pop ecx
00deeb01 mov eax esi
00deeb03 pop esi
00deeb04 pop ebp
00deeb05 ret 4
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
