# FUN_00fa9cb4 (0x1c9cb4)

- Ticket: T-331
- RVA: `0x1c9cb4` / VA: `0xfa9cb4`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 47 bytes, decoded 47 bytes, 21 instructions
- Body SHA256: `2d547c4787aa8ed57053d7b1dc9c11a6a972bab22db7aebd25faf6e9cc9af0d5`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-331-0x1c9cb4.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1c9cb4.txt`

<!-- procedure-contracts: 0x1c9cb4 -->

## Observed static contract
- Direct callees observed: 0x1e8c04 (FUN_00fc8c04), 0x6502c (FUN_00e4502c), 0x1e8d82 (FUN_00fc8d82), 0x1e8c31 (FUN_00fc8c31)
- Direct callers observed (1 total): 0x1c9960 (FUN_00fa8c86)
- Branch census: `{"calls_direct": 4, "jumps_conditional": 1, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: push:5, mov:4, call:4, pop:4, test:1, je:1, jmp:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xfc8c04, 0xe4502c, 0xfa9cda, 0xfc8d82, 0xfa9cdf, 0xfc8c31

## Supported behavioral claims
This body a 21-instruction body over 47 retained bytes with 1 observed direct callers. Mnemonic profile: push:5, mov:4, call:4, pop:4, test:1, je:1, jmp:1, ret:1. Branch census: {"calls_direct": 4, "jumps_conditional": 1, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x1e8c04 (FUN_00fc8c04), 0x6502c (FUN_00e4502c), 0x1e8d82 (FUN_00fc8d82), 0x1e8c31 (FUN_00fc8c31). Direct callers (sample): 0x1c9960 (FUN_00fa8c86). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1c9cb4; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 21 instructions)
```asm
00fa9cb4 push ecx
00fa9cb5 push esi
00fa9cb6 push edi
00fa9cb7 mov esi ecx
00fa9cb9 mov edi 0x160db68
00fa9cbe mov ecx edi
00fa9cc0 call 0xfc8c04
00fa9cc5 push esi
00fa9cc6 call 0xe4502c
00fa9ccb pop ecx
00fa9ccc mov ecx edi
00fa9cce test al al
00fa9cd0 je 0xfa9cda
00fa9cd2 push esi
00fa9cd3 call 0xfc8d82
00fa9cd8 jmp 0xfa9cdf
00fa9cda call 0xfc8c31
00fa9cdf pop edi
00fa9ce0 pop esi
00fa9ce1 pop ecx
00fa9ce2 ret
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
