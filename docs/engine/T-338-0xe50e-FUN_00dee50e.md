# FUN_00dee50e (0xe50e)

- Ticket: T-338
- RVA: `0xe50e` / VA: `0xdee50e`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 56 bytes, decoded 56 bytes, 22 instructions
- Body SHA256: `e0e8ef57e38174e3e3debf9e7b03bebcf3848ec16a42114f3dd89d8f46b5ddd7`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-338-0xe50e.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xe50e.txt`

<!-- procedure-contracts: 0xe50e -->

## Observed static contract
- Direct callees observed: 0xb6e78 (FUN_00e96e78), 0x32c88b (FUN_0110c88b), 0xabb0 (guard_check_icall)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: push:5, mov:4, pop:4, call:3, test:2, je:1, jne:1, jmp:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0xe96e78, 0xdee53f, 0xdee532, 0x110c88b, 0xdee53f, 0xdeabb0

## Supported behavioral claims
This body a 22-instruction body over 56 retained bytes with 0 observed direct callers. Mnemonic profile: push:5, mov:4, pop:4, call:3, test:2, je:1, jne:1, jmp:1. Branch census: {"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0xb6e78 (FUN_00e96e78), 0x32c88b (FUN_0110c88b), 0xabb0 (guard_check_icall). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xe50e; no runtime behavior is claimed.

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
00dee50e push ebp
00dee50f mov ebp esp
00dee511 push esi
00dee512 mov esi ecx
00dee514 call 0xe96e78
00dee519 test byte ptr [ebp + 8] 1
00dee51d je 0xdee53f
00dee51f test byte ptr [ebp + 8] 4
00dee523 jne 0xdee532
00dee525 push esi
00dee526 mov ecx 0x14a3d80
00dee52b call 0x110c88b
00dee530 jmp 0xdee53f
00dee532 push 0x18c
00dee537 push esi
00dee538 call 0xdeabb0
00dee53d pop ecx
00dee53e pop ecx
00dee53f mov eax esi
00dee541 pop esi
00dee542 pop ebp
00dee543 ret 4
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
