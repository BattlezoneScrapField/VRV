# FUN_00dee0d9 (0xe0d9)

- Ticket: T-333
- RVA: `0xe0d9` / VA: `0xdee0d9`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 56 bytes, decoded 56 bytes, 22 instructions
- Body SHA256: `f721f3f164852919b6516405de155b34612fc505c9cdb951b931d55f45faf7a3`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-333-0xe0d9.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xe0d9.txt`

<!-- procedure-contracts: 0xe0d9 -->

## Observed static contract
- Direct callees observed: 0xb317e (FUN_00e9317e), 0x32c88b (FUN_0110c88b), 0xabb0 (guard_check_icall)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: push:5, mov:4, pop:4, call:3, test:2, je:1, jne:1, jmp:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0xe9317e, 0xdee10a, 0xdee0fd, 0x110c88b, 0xdee10a, 0xdeabb0

## Supported behavioral claims
This body a 22-instruction body over 56 retained bytes with 0 observed direct callers. Mnemonic profile: push:5, mov:4, pop:4, call:3, test:2, je:1, jne:1, jmp:1. Branch census: {"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0xb317e (FUN_00e9317e), 0x32c88b (FUN_0110c88b), 0xabb0 (guard_check_icall). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xe0d9; no runtime behavior is claimed.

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
00dee0d9 push ebp
00dee0da mov ebp esp
00dee0dc push esi
00dee0dd mov esi ecx
00dee0df call 0xe9317e
00dee0e4 test byte ptr [ebp + 8] 1
00dee0e8 je 0xdee10a
00dee0ea test byte ptr [ebp + 8] 4
00dee0ee jne 0xdee0fd
00dee0f0 push esi
00dee0f1 mov ecx 0x149f508
00dee0f6 call 0x110c88b
00dee0fb jmp 0xdee10a
00dee0fd push 0x17c
00dee102 push esi
00dee103 call 0xdeabb0
00dee108 pop ecx
00dee109 pop ecx
00dee10a mov eax esi
00dee10c pop esi
00dee10d pop ebp
00dee10e ret 4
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
