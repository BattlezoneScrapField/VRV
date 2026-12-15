# FUN_00e38fbe (0x58fbe)

- Ticket: T-283
- RVA: `0x58fbe` / VA: `0xe38fbe`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 44 bytes, decoded 44 bytes, 18 instructions
- Body SHA256: `9d27a18e55beff34041064488a61af5a9fa958c6cc4a0249ddababe145666361`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-283-0x58fbe.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x58fbe.txt`

<!-- procedure-contracts: 0x58fbe -->

## Observed static contract
- Direct callees observed: 0x72e8d (FUN_00e52e8d)
- Direct callers observed (2 total): 0x315701 (FUN_010f5653), 0x3157b3 (FUN_010f5653)
- Branch census: `{"calls_direct": 1, "jumps_conditional": 1, "returns": 2}`
- Mnemonic profile: mov:5, push:3, pop:3, ret:2, test:1, je:1, call:1, dec:1, xor:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xe38fe7, 0xe52e8d

## Supported behavioral claims
This body a 18-instruction body over 44 retained bytes with 2 observed direct callers. Mnemonic profile: mov:5, push:3, pop:3, ret:2, test:1, je:1, call:1, dec:1. Branch census: {"calls_direct": 1, "jumps_conditional": 1, "returns": 2}. Resolved callees (sample): 0x72e8d (FUN_00e52e8d). Direct callers (sample): 0x315701 (FUN_010f5653), 0x3157b3 (FUN_010f5653). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x58fbe; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 18 instructions)
```asm
00e38fbe mov ecx dword ptr [0xb641858]
00e38fc4 test ecx ecx
00e38fc6 je 0xe38fe7
00e38fc8 mov eax dword ptr [ecx + 4]
00e38fcb push esi
00e38fcc push 8
00e38fce mov dword ptr [0xb641858] eax
00e38fd3 mov esi dword ptr [ecx]
00e38fd5 push ecx
00e38fd6 call 0xe52e8d
00e38fdb dec dword ptr [0xb64185c]
00e38fe1 mov eax esi
00e38fe3 pop ecx
00e38fe4 pop ecx
00e38fe5 pop esi
00e38fe6 ret
00e38fe7 xor eax eax
00e38fe9 ret
```

## Acceptance
The per-RVA result in [acceptance-t283.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t283.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-283` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
