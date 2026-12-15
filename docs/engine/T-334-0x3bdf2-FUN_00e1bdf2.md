# FUN_00e1bdf2 (0x3bdf2)

- Ticket: T-334
- RVA: `0x3bdf2` / VA: `0xe1bdf2`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 53 bytes, decoded 53 bytes, 22 instructions
- Body SHA256: `a36172c213757d6ed8ab709c879b81f53969ba13471ffc0e2bf0818fef20aa4a`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-334-0x3bdf2.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x3bdf2.txt`

<!-- procedure-contracts: 0x3bdf2 -->

## Observed static contract
- Direct callees observed: 0x230120 (FUN_01010120), 0x32c88b (FUN_0110c88b), 0xabb0 (guard_check_icall)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: push:5, mov:4, pop:4, call:3, test:2, je:1, jne:1, jmp:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0x1010120, 0xe1be20, 0xe1be16, 0x110c88b, 0xe1be20, 0xdeabb0

## Supported behavioral claims
This body a 22-instruction body over 53 retained bytes with 0 observed direct callers. Mnemonic profile: push:5, mov:4, pop:4, call:3, test:2, je:1, jne:1, jmp:1. Branch census: {"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x230120 (FUN_01010120), 0x32c88b (FUN_0110c88b), 0xabb0 (guard_check_icall). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x3bdf2; no runtime behavior is claimed.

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
00e1bdf2 push ebp
00e1bdf3 mov ebp esp
00e1bdf5 push esi
00e1bdf6 mov esi ecx
00e1bdf8 call 0x1010120
00e1bdfd test byte ptr [ebp + 8] 1
00e1be01 je 0xe1be20
00e1be03 test byte ptr [ebp + 8] 4
00e1be07 jne 0xe1be16
00e1be09 push esi
00e1be0a mov ecx 0x1861958
00e1be0f call 0x110c88b
00e1be14 jmp 0xe1be20
00e1be16 push 0x5c
00e1be18 push esi
00e1be19 call 0xdeabb0
00e1be1e pop ecx
00e1be1f pop ecx
00e1be20 mov eax esi
00e1be22 pop esi
00e1be23 pop ebp
00e1be24 ret 4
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
