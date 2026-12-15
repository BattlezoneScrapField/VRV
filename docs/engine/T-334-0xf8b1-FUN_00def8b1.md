# FUN_00def8b1 (0xf8b1)

- Ticket: T-334
- RVA: `0xf8b1` / VA: `0xdef8b1`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 56 bytes, decoded 56 bytes, 22 instructions
- Body SHA256: `7d0935dabde4ba154de5710dc687653826efa9584266d6ef52d53185d651fd07`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-334-0xf8b1.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xf8b1.txt`

<!-- procedure-contracts: 0xf8b1 -->

## Observed static contract
- Direct callees observed: 0xcb647 (FUN_00eab647), 0x32c88b (FUN_0110c88b), 0xabb0 (guard_check_icall)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: push:5, mov:4, pop:4, call:3, test:2, je:1, jne:1, jmp:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0xeab647, 0xdef8e2, 0xdef8d5, 0x110c88b, 0xdef8e2, 0xdeabb0

## Supported behavioral claims
This body a 22-instruction body over 56 retained bytes with 0 observed direct callers. Mnemonic profile: push:5, mov:4, pop:4, call:3, test:2, je:1, jne:1, jmp:1. Branch census: {"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0xcb647 (FUN_00eab647), 0x32c88b (FUN_0110c88b), 0xabb0 (guard_check_icall). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xf8b1; no runtime behavior is claimed.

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
00def8b1 push ebp
00def8b2 mov ebp esp
00def8b4 push esi
00def8b5 mov esi ecx
00def8b7 call 0xeab647
00def8bc test byte ptr [ebp + 8] 1
00def8c0 je 0xdef8e2
00def8c2 test byte ptr [ebp + 8] 4
00def8c6 jne 0xdef8d5
00def8c8 push esi
00def8c9 mov ecx 0x14adcf8
00def8ce call 0x110c88b
00def8d3 jmp 0xdef8e2
00def8d5 push 0x158
00def8da push esi
00def8db call 0xdeabb0
00def8e0 pop ecx
00def8e1 pop ecx
00def8e2 mov eax esi
00def8e4 pop esi
00def8e5 pop ebp
00def8e6 ret 4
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
