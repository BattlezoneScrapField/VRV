# FUN_00e1bf4d (0x3bf4d)

- Ticket: T-333
- RVA: `0x3bf4d` / VA: `0xe1bf4d`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 62 bytes, decoded 62 bytes, 23 instructions
- Body SHA256: `bc70fb85603c8fe30a2ced59cb7489bc65b4471a0f9c55549594e9971a980ff7`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-333-0x3bf4d.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x3bf4d.txt`

<!-- procedure-contracts: 0x3bf4d -->

## Observed static contract
- Direct callees observed: 0x22f148 (FUN_0100f148), 0x32c88b (FUN_0110c88b), 0xabb0 (guard_check_icall)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: push:5, mov:5, pop:4, call:3, test:2, je:1, jne:1, jmp:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0x11bf598, 0x100f148, 0xe1bf84, 0xe1bf77, 0x110c88b, 0xe1bf84, 0xdeabb0

## Supported behavioral claims
This body a 23-instruction body over 62 retained bytes with 0 observed direct callers. Mnemonic profile: push:5, mov:5, pop:4, call:3, test:2, je:1, jne:1, jmp:1. Branch census: {"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x22f148 (FUN_0100f148), 0x32c88b (FUN_0110c88b), 0xabb0 (guard_check_icall). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x3bf4d; no runtime behavior is claimed.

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
00e1bf4d push ebp
00e1bf4e mov ebp esp
00e1bf50 push esi
00e1bf51 mov esi ecx
00e1bf53 mov dword ptr [esi] 0x11bf598
00e1bf59 call 0x100f148
00e1bf5e test byte ptr [ebp + 8] 1
00e1bf62 je 0xe1bf84
00e1bf64 test byte ptr [ebp + 8] 4
00e1bf68 jne 0xe1bf77
00e1bf6a push esi
00e1bf6b mov ecx 0x1862018
00e1bf70 call 0x110c88b
00e1bf75 jmp 0xe1bf84
00e1bf77 push 0x5e0
00e1bf7c push esi
00e1bf7d call 0xdeabb0
00e1bf82 pop ecx
00e1bf83 pop ecx
00e1bf84 mov eax esi
00e1bf86 pop esi
00e1bf87 pop ebp
00e1bf88 ret 4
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
