# FUN_00fdba32 (0x1fba32)

- Ticket: T-333
- RVA: `0x1fba32` / VA: `0xfdba32`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 46 bytes, decoded 46 bytes, 15 instructions
- Body SHA256: `98904722812a5b7b9c93ff538942994e085a0e2496cb68006df5b9fabb5668cd`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-333-0x1fba32.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1fba32.txt`

<!-- procedure-contracts: 0x1fba32 -->

## Observed static contract
- Direct callees observed: 0xef52c (FUN_00ecf52c), 0xf3a43 (FUN_00ed3a43)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 2, "jumps_conditional": 3, "returns": 1}`
- Mnemonic profile: mov:3, test:3, je:3, call:2, push:1, and:1, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xfdba5e, 0xecf52c, 0xfdba5e, 0xfdba5e, 0xed3a43

## Supported behavioral claims
This body a 15-instruction body over 46 retained bytes with 0 observed direct callers. Mnemonic profile: mov:3, test:3, je:3, call:2, push:1, and:1, pop:1, ret:1. Branch census: {"calls_direct": 2, "jumps_conditional": 3, "returns": 1}. Resolved callees (sample): 0xef52c (FUN_00ecf52c), 0xf3a43 (FUN_00ed3a43). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1fba32; no runtime behavior is claimed.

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
00fdba32 push esi
00fdba33 mov esi ecx
00fdba35 mov ecx dword ptr [esi + 0x4c4]
00fdba3b test ecx ecx
00fdba3d je 0xfdba5e
00fdba3f call 0xecf52c
00fdba44 test al al
00fdba46 je 0xfdba5e
00fdba48 mov ecx dword ptr [esi + 0x4c4]
00fdba4e test ecx ecx
00fdba50 je 0xfdba5e
00fdba52 call 0xed3a43
00fdba57 and dword ptr [esi + 0x4c4] 0
00fdba5e pop esi
00fdba5f ret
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
