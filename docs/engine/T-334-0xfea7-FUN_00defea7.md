# FUN_00defea7 (0xfea7)

- Ticket: T-334
- RVA: `0xfea7` / VA: `0xdefea7`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 56 bytes, decoded 56 bytes, 22 instructions
- Body SHA256: `87ee23664c04f016613a1546e6a86172877866f01485c69a0af3ce9376aea19e`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-334-0xfea7.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xfea7.txt`

<!-- procedure-contracts: 0xfea7 -->

## Observed static contract
- Direct callees observed: 0xd07fb (FUN_00eb07fb), 0x32c88b (FUN_0110c88b), 0xabb0 (guard_check_icall)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: push:5, mov:4, pop:4, call:3, test:2, je:1, jne:1, jmp:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0xeb07fb, 0xdefed8, 0xdefecb, 0x110c88b, 0xdefed8, 0xdeabb0

## Supported behavioral claims
This body a 22-instruction body over 56 retained bytes with 0 observed direct callers. Mnemonic profile: push:5, mov:4, pop:4, call:3, test:2, je:1, jne:1, jmp:1. Branch census: {"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0xd07fb (FUN_00eb07fb), 0x32c88b (FUN_0110c88b), 0xabb0 (guard_check_icall). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xfea7; no runtime behavior is claimed.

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
00defea7 push ebp
00defea8 mov ebp esp
00defeaa push esi
00defeab mov esi ecx
00defead call 0xeb07fb
00defeb2 test byte ptr [ebp + 8] 1
00defeb6 je 0xdefed8
00defeb8 test byte ptr [ebp + 8] 4
00defebc jne 0xdefecb
00defebe push esi
00defebf mov ecx 0x14b3330
00defec4 call 0x110c88b
00defec9 jmp 0xdefed8
00defecb push 0x15c
00defed0 push esi
00defed1 call 0xdeabb0
00defed6 pop ecx
00defed7 pop ecx
00defed8 mov eax esi
00defeda pop esi
00defedb pop ebp
00defedc ret 4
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
