# FUN_00deec50 (0xec50)

- Ticket: T-334
- RVA: `0xec50` / VA: `0xdeec50`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 62 bytes, decoded 62 bytes, 23 instructions
- Body SHA256: `61928b2002507fe2e8d0955180fd617a32afbb32388e254c61f88ef058041de9`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-334-0xec50.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xec50.txt`

<!-- procedure-contracts: 0xec50 -->

## Observed static contract
- Direct callees observed: 0xc37e5 (FUN_00ea37e5), 0x32c88b (FUN_0110c88b), 0xabb0 (guard_check_icall)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: push:5, mov:5, pop:4, call:3, test:2, je:1, jne:1, jmp:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0x11899a4, 0xea37e5, 0xdeec87, 0xdeec7a, 0x110c88b, 0xdeec87, 0xdeabb0

## Supported behavioral claims
This body a 23-instruction body over 62 retained bytes with 0 observed direct callers. Mnemonic profile: push:5, mov:5, pop:4, call:3, test:2, je:1, jne:1, jmp:1. Branch census: {"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0xc37e5 (FUN_00ea37e5), 0x32c88b (FUN_0110c88b), 0xabb0 (guard_check_icall). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xec50; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 23 instructions)
```asm
00deec50 push ebp
00deec51 mov ebp esp
00deec53 push esi
00deec54 mov esi ecx
00deec56 mov dword ptr [esi] 0x11899a4
00deec5c call 0xea37e5
00deec61 test byte ptr [ebp + 8] 1
00deec65 je 0xdeec87
00deec67 test byte ptr [ebp + 8] 4
00deec6b jne 0xdeec7a
00deec6d push esi
00deec6e mov ecx 0x14ad2b8
00deec73 call 0x110c88b
00deec78 jmp 0xdeec87
00deec7a push 0x174
00deec7f push esi
00deec80 call 0xdeabb0
00deec85 pop ecx
00deec86 pop ecx
00deec87 mov eax esi
00deec89 pop esi
00deec8a pop ebp
00deec8b ret 4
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
