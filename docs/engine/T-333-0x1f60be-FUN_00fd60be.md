# FUN_00fd60be (0x1f60be)

- Ticket: T-333
- RVA: `0x1f60be` / VA: `0xfd60be`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 46 bytes, decoded 46 bytes, 15 instructions
- Body SHA256: `459a37616b25ecc41a4fde2178a63707727f626a6713633f3e21d7d0a38c2ffe`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-333-0x1f60be.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1f60be.txt`

<!-- procedure-contracts: 0x1f60be -->

## Observed static contract
- Direct callees observed: 0xef52c (FUN_00ecf52c), 0xf3a43 (FUN_00ed3a43)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 2, "jumps_conditional": 3, "returns": 1}`
- Mnemonic profile: mov:3, test:3, je:3, call:2, push:1, and:1, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xfd60ea, 0xecf52c, 0xfd60ea, 0xfd60ea, 0xed3a43

## Supported behavioral claims
This body a 15-instruction body over 46 retained bytes with 0 observed direct callers. Mnemonic profile: mov:3, test:3, je:3, call:2, push:1, and:1, pop:1, ret:1. Branch census: {"calls_direct": 2, "jumps_conditional": 3, "returns": 1}. Resolved callees (sample): 0xef52c (FUN_00ecf52c), 0xf3a43 (FUN_00ed3a43). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1f60be; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 15 instructions)
```asm
00fd60be push esi
00fd60bf mov esi ecx
00fd60c1 mov ecx dword ptr [esi + 0x4c8]
00fd60c7 test ecx ecx
00fd60c9 je 0xfd60ea
00fd60cb call 0xecf52c
00fd60d0 test al al
00fd60d2 je 0xfd60ea
00fd60d4 mov ecx dword ptr [esi + 0x4c8]
00fd60da test ecx ecx
00fd60dc je 0xfd60ea
00fd60de call 0xed3a43
00fd60e3 and dword ptr [esi + 0x4c8] 0
00fd60ea pop esi
00fd60eb ret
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
