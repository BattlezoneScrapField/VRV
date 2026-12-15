# FUN_010f9dde (0x319dde)

- Ticket: T-336
- RVA: `0x319dde` / VA: `0x10f9dde`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 28 bytes, decoded 28 bytes, 11 instructions
- Body SHA256: `6b21bcb3bb949fb0ce88d1f38e9f26af914ccc7648d795623717490ee5d3d752`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-336-0x319dde.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x319dde.txt`

<!-- procedure-contracts: 0x319dde -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (7 total): 0x3190fa (FUN_010f9092), 0x31917f (FUN_010f9092), 0x3192b7 (FUN_010f9255), 0x319348 (FUN_010f9255), 0x31959d (FUN_010f9536), 0x319605 (FUN_010f9536), 0x31a979 (FUN_010fa976)
- Branch census: `{"calls_indirect": 1, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: mov:3, push:2, test:1, je:1, call:1, and:1, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0x10f9df8

## Supported behavioral claims
This body a 11-instruction body over 28 retained bytes with 7 observed direct callers. Mnemonic profile: mov:3, push:2, test:1, je:1, call:1, and:1, pop:1, ret:1. Branch census: {"calls_indirect": 1, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0x3190fa (FUN_010f9092), 0x31917f (FUN_010f9092), 0x3192b7 (FUN_010f9255), 0x319348 (FUN_010f9255), 0x31959d (FUN_010f9536), 0x319605 (FUN_010f9536). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x319dde; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 11 instructions)
```asm
010f9dde push esi
010f9ddf mov esi ecx
010f9de1 mov ecx dword ptr [esi + 0x2d20]
010f9de7 test ecx ecx
010f9de9 je 0x10f9df8
010f9deb mov eax dword ptr [ecx]
010f9ded push 1
010f9def call dword ptr [eax]
010f9df1 and dword ptr [esi + 0x2d20] 0
010f9df8 pop esi
010f9df9 ret
```

## Acceptance
The per-RVA result in [acceptance-t336.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t336.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-336` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
