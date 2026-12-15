# FUN_00deff45 (0xff45)

- Ticket: T-334
- RVA: `0xff45` / VA: `0xdeff45`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 53 bytes, decoded 53 bytes, 22 instructions
- Body SHA256: `601ee9582f81726fd7696d248690e81936eae4fe97586643b3a5710fe3f77ad8`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-334-0xff45.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xff45.txt`

<!-- procedure-contracts: 0xff45 -->

## Observed static contract
- Direct callees observed: 0xd1e11 (~ExternalContextBase), 0x32c88b (FUN_0110c88b), 0xabb0 (guard_check_icall)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: push:5, mov:4, pop:4, call:3, test:2, je:1, jne:1, jmp:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0xeb1e11, 0xdeff73, 0xdeff69, 0x110c88b, 0xdeff73, 0xdeabb0

## Supported behavioral claims
This body a 22-instruction body over 53 retained bytes with 0 observed direct callers. Mnemonic profile: push:5, mov:4, pop:4, call:3, test:2, je:1, jne:1, jmp:1. Branch census: {"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0xd1e11 (~ExternalContextBase), 0x32c88b (FUN_0110c88b), 0xabb0 (guard_check_icall). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xff45; no runtime behavior is claimed.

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
00deff45 push ebp
00deff46 mov ebp esp
00deff48 push esi
00deff49 mov esi ecx
00deff4b call 0xeb1e11
00deff50 test byte ptr [ebp + 8] 1
00deff54 je 0xdeff73
00deff56 test byte ptr [ebp + 8] 4
00deff5a jne 0xdeff69
00deff5c push esi
00deff5d mov ecx 0x14b3390
00deff62 call 0x110c88b
00deff67 jmp 0xdeff73
00deff69 push 0x64
00deff6b push esi
00deff6c call 0xdeabb0
00deff71 pop ecx
00deff72 pop ecx
00deff73 mov eax esi
00deff75 pop esi
00deff76 pop ebp
00deff77 ret 4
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
