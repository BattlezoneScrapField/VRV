# FUN_00ead5e0 (0xcd5e0)

- Ticket: T-502
- RVA: `0xcd5e0` / VA: `0xead5e0`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 58 bytes, decoded 58 bytes, 18 instructions
- Body SHA256: `b41933125d0e1c7560c25e786f98d8335186703f048da037577887e38c5461c6`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-502-0xcd5e0.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xcd5e0.txt`

<!-- procedure-contracts: 0xcd5e0 -->

## Observed static contract
- Direct callees observed: 0x1827c4 (FUN_00f627c4), 0x1b31f5 (FUN_00f931f5)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 2, "jumps_conditional": 1, "jumps_direct": 1}`
- Mnemonic profile: mov:6, push:4, call:2, pop:2, test:1, je:1, and:1, jmp:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xf627c4, 0xead612, 0xf931f5, 0xf32c47

## Supported behavioral claims
A 18-instruction body over 58 retained bytes with 0 observed direct callers. Mnemonic profile: mov:6, push:4, call:2, pop:2, test:1, je:1, and:1, jmp:1. Branch census: {"calls_direct": 2, "jumps_conditional": 1, "jumps_direct": 1}. Resolved callees (sample): 0x1827c4 (FUN_00f627c4), 0x1b31f5 (FUN_00f931f5). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xcd5e0; no runtime behavior is claimed.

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
00ead5e0 push esi
00ead5e1 mov esi ecx
00ead5e3 mov eax dword ptr [esi + 0x478]
00ead5e9 mov ecx dword ptr [esi + 0x49c]
00ead5ef push dword ptr [eax + 0x45f0]
00ead5f5 push esi
00ead5f6 call 0xf627c4
00ead5fb test al al
00ead5fd je 0xead612
00ead5ff mov ecx dword ptr [esi + 0x2e8]
00ead605 mov edx esi
00ead607 push 2
00ead609 and ecx 0xf
00ead60c call 0xf931f5
00ead611 pop ecx
00ead612 mov ecx esi
00ead614 pop esi
00ead615 jmp 0xf32c47
```

## Acceptance
The per-RVA result in [acceptance-t502.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t502.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-502` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
