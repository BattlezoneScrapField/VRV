# FUN_00fa9ce3 (0x1c9ce3)

- Ticket: T-331
- RVA: `0x1c9ce3` / VA: `0xfa9ce3`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 98 bytes, decoded 98 bytes, 46 instructions
- Body SHA256: `73fba1a17ce222d8c65b4f187ad4484a331822efced1afca38bd022c2e4865db`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-331-0x1c9ce3.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1c9ce3.txt`

<!-- procedure-contracts: 0x1c9ce3 -->

## Observed static contract
- Direct callees observed: 0x1e8c04 (FUN_00fc8c04), 0x6502c (FUN_00e4502c), 0x1e8d82 (FUN_00fc8d82)
- Direct callers observed (1 total): 0x1c9932 (FUN_00fa8c86)
- Branch census: `{"calls_direct": 3, "calls_indirect": 3, "jumps_conditional": 4, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: pop:13, push:11, mov:6, call:6, test:4, je:3, jne:1, jmp:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xfc8c04, 0x1133908, 0x11b05a4, 0xfa9d39, 0x11b05b4, 0xfa9d39, 0x11b05c4, 0xfa9d39

## Supported behavioral claims
This body a 46-instruction body over 98 retained bytes with 1 observed direct callers. Mnemonic profile: pop:13, push:11, mov:6, call:6, test:4, je:3, jne:1, jmp:1. Branch census: {"calls_direct": 3, "calls_indirect": 3, "jumps_conditional": 4, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x1e8c04 (FUN_00fc8c04), 0x6502c (FUN_00e4502c), 0x1e8d82 (FUN_00fc8d82). Direct callers (sample): 0x1c9932 (FUN_00fa8c86). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1c9ce3; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 46 instructions)
```asm
00fa9ce3 push ebx
00fa9ce4 push esi
00fa9ce5 mov esi ecx
00fa9ce7 mov ebx 0x160c7ec
00fa9cec push edi
00fa9ced mov ecx ebx
00fa9cef call 0xfc8c04
00fa9cf4 mov edi dword ptr [0x1133908]
00fa9cfa push 0x11b05a4
00fa9cff push esi
00fa9d00 call edi
00fa9d02 pop ecx
00fa9d03 pop ecx
00fa9d04 test eax eax
00fa9d06 je 0xfa9d39
00fa9d08 push 0x11b05b4
00fa9d0d push esi
00fa9d0e call edi
00fa9d10 pop ecx
00fa9d11 pop ecx
00fa9d12 test eax eax
00fa9d14 je 0xfa9d39
00fa9d16 push 0x11b05c4
00fa9d1b push esi
00fa9d1c call edi
00fa9d1e pop ecx
00fa9d1f pop ecx
00fa9d20 test eax eax
00fa9d22 je 0xfa9d39
00fa9d24 push esi
00fa9d25 call 0xe4502c
00fa9d2a pop ecx
```

## Acceptance
The per-RVA result in [acceptance-t331.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t331.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-331` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
