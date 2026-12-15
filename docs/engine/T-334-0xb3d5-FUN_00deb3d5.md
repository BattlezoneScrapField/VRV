# FUN_00deb3d5 (0xb3d5)

- Ticket: T-334
- RVA: `0xb3d5` / VA: `0xdeb3d5`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 53 bytes, decoded 53 bytes, 22 instructions
- Body SHA256: `73cbbbc2e5587a3c8b2dcb87a9f2051e4679cb98b7c3ff7217b60717ea44a382`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-334-0xb3d5.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xb3d5.txt`

<!-- procedure-contracts: 0xb3d5 -->

## Observed static contract
- Direct callees observed: 0xa10f3 (FUN_00e810f3), 0x32c88b (FUN_0110c88b), 0xabb0 (guard_check_icall)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: push:5, mov:4, pop:4, call:3, test:2, je:1, jne:1, jmp:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0xe810f3, 0xdeb403, 0xdeb3f9, 0x110c88b, 0xdeb403, 0xdeabb0

## Supported behavioral claims
This body a 22-instruction body over 53 retained bytes with 0 observed direct callers. Mnemonic profile: push:5, mov:4, pop:4, call:3, test:2, je:1, jne:1, jmp:1. Branch census: {"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0xa10f3 (FUN_00e810f3), 0x32c88b (FUN_0110c88b), 0xabb0 (guard_check_icall). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xb3d5; no runtime behavior is claimed.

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
00deb3d5 push ebp
00deb3d6 mov ebp esp
00deb3d8 push esi
00deb3d9 mov esi ecx
00deb3db call 0xe810f3
00deb3e0 test byte ptr [ebp + 8] 1
00deb3e4 je 0xdeb403
00deb3e6 test byte ptr [ebp + 8] 4
00deb3ea jne 0xdeb3f9
00deb3ec push esi
00deb3ed mov ecx 0x1496cd8
00deb3f2 call 0x110c88b
00deb3f7 jmp 0xdeb403
00deb3f9 push 0x18
00deb3fb push esi
00deb3fc call 0xdeabb0
00deb401 pop ecx
00deb402 pop ecx
00deb403 mov eax esi
00deb405 pop esi
00deb406 pop ebp
00deb407 ret 4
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
