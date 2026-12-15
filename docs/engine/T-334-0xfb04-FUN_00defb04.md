# FUN_00defb04 (0xfb04)

- Ticket: T-334
- RVA: `0xfb04` / VA: `0xdefb04`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 53 bytes, decoded 53 bytes, 22 instructions
- Body SHA256: `ca2ebb88eb898722c6cbfcea0f5bdd2e7cec5f05cae254a2b06a9b12769c41f3`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-334-0xfb04.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xfb04.txt`

<!-- procedure-contracts: 0xfb04 -->

## Observed static contract
- Direct callees observed: 0xcd1bc (~ExternalContextBase), 0x32c88b (FUN_0110c88b), 0xabb0 (guard_check_icall)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: push:5, mov:4, pop:4, call:3, test:2, je:1, jne:1, jmp:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0xead1bc, 0xdefb32, 0xdefb28, 0x110c88b, 0xdefb32, 0xdeabb0

## Supported behavioral claims
This body a 22-instruction body over 53 retained bytes with 0 observed direct callers. Mnemonic profile: push:5, mov:4, pop:4, call:3, test:2, je:1, jne:1, jmp:1. Branch census: {"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0xcd1bc (~ExternalContextBase), 0x32c88b (FUN_0110c88b), 0xabb0 (guard_check_icall). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xfb04; no runtime behavior is claimed.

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
00defb04 push ebp
00defb05 mov ebp esp
00defb07 push esi
00defb08 mov esi ecx
00defb0a call 0xead1bc
00defb0f test byte ptr [ebp + 8] 1
00defb13 je 0xdefb32
00defb15 test byte ptr [ebp + 8] 4
00defb19 jne 0xdefb28
00defb1b push esi
00defb1c mov ecx 0x14ae800
00defb21 call 0x110c88b
00defb26 jmp 0xdefb32
00defb28 push 0x54
00defb2a push esi
00defb2b call 0xdeabb0
00defb30 pop ecx
00defb31 pop ecx
00defb32 mov eax esi
00defb34 pop esi
00defb35 pop ebp
00defb36 ret 4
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
