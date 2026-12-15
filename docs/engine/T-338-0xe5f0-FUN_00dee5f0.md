# FUN_00dee5f0 (0xe5f0)

- Ticket: T-338
- RVA: `0xe5f0` / VA: `0xdee5f0`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 56 bytes, decoded 56 bytes, 22 instructions
- Body SHA256: `ec98e6e7caef35582a633df36767b5e9b9d4fd1da76ca6bdcd4fb74cf75df59c`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-338-0xe5f0.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xe5f0.txt`

<!-- procedure-contracts: 0xe5f0 -->

## Observed static contract
- Direct callees observed: 0xb7b7e (FUN_00e97b7e), 0x32c88b (FUN_0110c88b), 0xabb0 (guard_check_icall)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: push:5, mov:4, pop:4, call:3, test:2, je:1, jne:1, jmp:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0xe97b7e, 0xdee621, 0xdee614, 0x110c88b, 0xdee621, 0xdeabb0

## Supported behavioral claims
This body a 22-instruction body over 56 retained bytes with 0 observed direct callers. Mnemonic profile: push:5, mov:4, pop:4, call:3, test:2, je:1, jne:1, jmp:1. Branch census: {"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0xb7b7e (FUN_00e97b7e), 0x32c88b (FUN_0110c88b), 0xabb0 (guard_check_icall). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xe5f0; no runtime behavior is claimed.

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
00dee5f0 push ebp
00dee5f1 mov ebp esp
00dee5f3 push esi
00dee5f4 mov esi ecx
00dee5f6 call 0xe97b7e
00dee5fb test byte ptr [ebp + 8] 1
00dee5ff je 0xdee621
00dee601 test byte ptr [ebp + 8] 4
00dee605 jne 0xdee614
00dee607 push esi
00dee608 mov ecx 0x14a3d28
00dee60d call 0x110c88b
00dee612 jmp 0xdee621
00dee614 push 0x188
00dee619 push esi
00dee61a call 0xdeabb0
00dee61f pop ecx
00dee620 pop ecx
00dee621 mov eax esi
00dee623 pop esi
00dee624 pop ebp
00dee625 ret 4
```

## Acceptance
The per-RVA result in [acceptance-t338.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t338.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-338` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
