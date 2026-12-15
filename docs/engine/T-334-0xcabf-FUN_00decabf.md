# FUN_00decabf (0xcabf)

- Ticket: T-334
- RVA: `0xcabf` / VA: `0xdecabf`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 56 bytes, decoded 56 bytes, 22 instructions
- Body SHA256: `210313489d78a3dbd532c61e1a566b13608f7ba3a564575d2634136b8b6b04b8`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-334-0xcabf.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xcabf.txt`

<!-- procedure-contracts: 0xcabf -->

## Observed static contract
- Direct callees observed: 0xa7d0c (FUN_00e87d0c), 0x32c88b (FUN_0110c88b), 0xabb0 (guard_check_icall)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: push:5, mov:4, pop:4, call:3, test:2, je:1, jne:1, jmp:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0xe87d0c, 0xdecaf0, 0xdecae3, 0x110c88b, 0xdecaf0, 0xdeabb0

## Supported behavioral claims
This body a 22-instruction body over 56 retained bytes with 0 observed direct callers. Mnemonic profile: push:5, mov:4, pop:4, call:3, test:2, je:1, jne:1, jmp:1. Branch census: {"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0xa7d0c (FUN_00e87d0c), 0x32c88b (FUN_0110c88b), 0xabb0 (guard_check_icall). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xcabf; no runtime behavior is claimed.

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
00decabf push ebp
00decac0 mov ebp esp
00decac2 push esi
00decac3 mov esi ecx
00decac5 call 0xe87d0c
00decaca test byte ptr [ebp + 8] 1
00decace je 0xdecaf0
00decad0 test byte ptr [ebp + 8] 4
00decad4 jne 0xdecae3
00decad6 push esi
00decad7 mov ecx 0x1497c68
00decadc call 0x110c88b
00decae1 jmp 0xdecaf0
00decae3 push 0x174
00decae8 push esi
00decae9 call 0xdeabb0
00decaee pop ecx
00decaef pop ecx
00decaf0 mov eax esi
00decaf2 pop esi
00decaf3 pop ebp
00decaf4 ret 4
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
