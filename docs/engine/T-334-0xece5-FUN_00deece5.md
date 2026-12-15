# FUN_00deece5 (0xece5)

- Ticket: T-334
- RVA: `0xece5` / VA: `0xdeece5`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 53 bytes, decoded 53 bytes, 22 instructions
- Body SHA256: `887597441a023fcd6c6f3b9a23d46c050ab02126aa1c36f0508078acdcd42a35`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-334-0xece5.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xece5.txt`

<!-- procedure-contracts: 0xece5 -->

## Observed static contract
- Direct callees observed: 0xbfe79 (FUN_00e9fe79), 0x32c88b (FUN_0110c88b), 0xabb0 (guard_check_icall)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: push:5, mov:4, pop:4, call:3, test:2, je:1, jne:1, jmp:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0xe9fe79, 0xdeed13, 0xdeed09, 0x110c88b, 0xdeed13, 0xdeabb0

## Supported behavioral claims
This body a 22-instruction body over 53 retained bytes with 0 observed direct callers. Mnemonic profile: push:5, mov:4, pop:4, call:3, test:2, je:1, jne:1, jmp:1. Branch census: {"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0xbfe79 (FUN_00e9fe79), 0x32c88b (FUN_0110c88b), 0xabb0 (guard_check_icall). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xece5; no runtime behavior is claimed.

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
00deece5 push ebp
00deece6 mov ebp esp
00deece8 push esi
00deece9 mov esi ecx
00deeceb call 0xe9fe79
00deecf0 test byte ptr [ebp + 8] 1
00deecf4 je 0xdeed13
00deecf6 test byte ptr [ebp + 8] 4
00deecfa jne 0xdeed09
00deecfc push esi
00deecfd mov ecx 0x14ad260
00deed02 call 0x110c88b
00deed07 jmp 0xdeed13
00deed09 push 0x60
00deed0b push esi
00deed0c call 0xdeabb0
00deed11 pop ecx
00deed12 pop ecx
00deed13 mov eax esi
00deed15 pop esi
00deed16 pop ebp
00deed17 ret 4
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
