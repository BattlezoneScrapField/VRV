# FUN_00f2eef8 (0x14eef8)

- Ticket: T-336
- RVA: `0x14eef8` / VA: `0xf2eef8`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 21 bytes, decoded 21 bytes, 8 instructions
- Body SHA256: `61abfaa3e1324ac0ec51bfc59d3fd9050c7aace3552f042fdedba2818fa1e667`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-336-0x14eef8.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x14eef8.txt`

<!-- procedure-contracts: 0x14eef8 -->

## Observed static contract
- Direct callees observed: 0x1ca09 (FUN_00dfca09)
- Direct callers observed (8 total): 0x197102 (FUN_00f76f4b), 0x19f820 (FUN_00f7f340), 0x1a167a (FUN_00f8145e), 0x1a4420 (FUN_00f840e7), 0x1b2361 (unnamed), 0x1b2d9f (FUN_00f92c91), 0x1b9c47 (unnamed), 0x1bbb37 (FUN_00f9b99a)
- Branch census: `{"calls_direct": 1, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: mov:2, push:2, test:1, je:1, call:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xf2ef0c, 0xdfca09

## Supported behavioral claims
This body a 8-instruction body over 21 retained bytes with 8 observed direct callers. Mnemonic profile: mov:2, push:2, test:1, je:1, call:1, ret:1. Branch census: {"calls_direct": 1, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0x1ca09 (FUN_00dfca09). Direct callers (sample): 0x197102 (FUN_00f76f4b), 0x19f820 (FUN_00f7f340), 0x1a167a (FUN_00f8145e), 0x1a4420 (FUN_00f840e7), 0x1b2361 (unnamed), 0x1b2d9f (FUN_00f92c91). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x14eef8; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 8 instructions)
```asm
00f2eef8 mov eax ecx
00f2eefa mov ecx dword ptr [0x126d894]
00f2ef00 test ecx ecx
00f2ef02 je 0xf2ef0c
00f2ef04 push 0
00f2ef06 push eax
00f2ef07 call 0xdfca09
00f2ef0c ret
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
