# FUN_00decf28 (0xcf28)

- Ticket: T-334
- RVA: `0xcf28` / VA: `0xdecf28`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 56 bytes, decoded 56 bytes, 22 instructions
- Body SHA256: `202dd0ef85260fed2904bb4eeb753d5b8c3ec959df03a0628e7acc34e951fadd`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-334-0xcf28.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xcf28.txt`

<!-- procedure-contracts: 0xcf28 -->

## Observed static contract
- Direct callees observed: 0xa9f77 (FUN_00e89f77), 0x32c88b (FUN_0110c88b), 0xabb0 (guard_check_icall)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: push:5, mov:4, pop:4, call:3, test:2, je:1, jne:1, jmp:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0xe89f77, 0xdecf59, 0xdecf4c, 0x110c88b, 0xdecf59, 0xdeabb0

## Supported behavioral claims
This body a 22-instruction body over 56 retained bytes with 0 observed direct callers. Mnemonic profile: push:5, mov:4, pop:4, call:3, test:2, je:1, jne:1, jmp:1. Branch census: {"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0xa9f77 (FUN_00e89f77), 0x32c88b (FUN_0110c88b), 0xabb0 (guard_check_icall). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xcf28; no runtime behavior is claimed.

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
00decf28 push ebp
00decf29 mov ebp esp
00decf2b push esi
00decf2c mov esi ecx
00decf2e call 0xe89f77
00decf33 test byte ptr [ebp + 8] 1
00decf37 je 0xdecf59
00decf39 test byte ptr [ebp + 8] 4
00decf3d jne 0xdecf4c
00decf3f push esi
00decf40 mov ecx 0x1497f90
00decf45 call 0x110c88b
00decf4a jmp 0xdecf59
00decf4c push 0x158
00decf51 push esi
00decf52 call 0xdeabb0
00decf57 pop ecx
00decf58 pop ecx
00decf59 mov eax esi
00decf5b pop esi
00decf5c pop ebp
00decf5d ret 4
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
