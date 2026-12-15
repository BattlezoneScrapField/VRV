# FUN_00defc46 (0xfc46)

- Ticket: T-333
- RVA: `0xfc46` / VA: `0xdefc46`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 53 bytes, decoded 53 bytes, 22 instructions
- Body SHA256: `c3500333c33adea4f0f37b711ef2ca3ae9bcd170ca0e8aa31c0c02213f1ce6f4`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-333-0xfc46.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xfc46.txt`

<!-- procedure-contracts: 0xfc46 -->

## Observed static contract
- Direct callees observed: 0xce4c2 (~ExternalContextBase), 0x32c88b (FUN_0110c88b), 0xabb0 (guard_check_icall)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: push:5, mov:4, pop:4, call:3, test:2, je:1, jne:1, jmp:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0xeae4c2, 0xdefc74, 0xdefc6a, 0x110c88b, 0xdefc74, 0xdeabb0

## Supported behavioral claims
This body a 22-instruction body over 53 retained bytes with 0 observed direct callers. Mnemonic profile: push:5, mov:4, pop:4, call:3, test:2, je:1, jne:1, jmp:1. Branch census: {"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0xce4c2 (~ExternalContextBase), 0x32c88b (FUN_0110c88b), 0xabb0 (guard_check_icall). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xfc46; no runtime behavior is claimed.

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
00defc46 push ebp
00defc47 mov ebp esp
00defc49 push esi
00defc4a mov esi ecx
00defc4c call 0xeae4c2
00defc51 test byte ptr [ebp + 8] 1
00defc55 je 0xdefc74
00defc57 test byte ptr [ebp + 8] 4
00defc5b jne 0xdefc6a
00defc5d push esi
00defc5e mov ecx 0x14b2f60
00defc63 call 0x110c88b
00defc68 jmp 0xdefc74
00defc6a push 0x54
00defc6c push esi
00defc6d call 0xdeabb0
00defc72 pop ecx
00defc73 pop ecx
00defc74 mov eax esi
00defc76 pop esi
00defc77 pop ebp
00defc78 ret 4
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
