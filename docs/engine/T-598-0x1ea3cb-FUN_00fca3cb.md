# FUN_00fca3cb (0x1ea3cb)

- Ticket: T-598
- RVA: `0x1ea3cb` / VA: `0xfca3cb`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 33 bytes, decoded 33 bytes, 8 instructions
- Body SHA256: `0cf0f3099857e7405dfdf7d9b0a76ec8a9d1233dca532d1e7915af620a5444ae`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-598-0x1ea3cb.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1ea3cb.txt`

<!-- procedure-contracts: 0x1ea3cb -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (3 total): 0x1c7849 (unnamed), 0x1cf0de (FUN_00faee6a), 0x1ea581 (FUN_00fca4b8)
- Branch census: `{"calls_indirect": 1, "jumps_direct": 1}`
- Mnemonic profile: push:4, call:1, mov:1, add:1, jmp:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0x1133958, 0xfc5ca7

## Supported behavioral claims
A 8-instruction body over 33 retained bytes with 3 observed direct callers. Mnemonic profile: push:4, call:1, mov:1, add:1, jmp:1. Branch census: {"calls_indirect": 1, "jumps_direct": 1}. Resolved callees (sample): none. Direct callers (sample): 0x1c7849 (unnamed), 0x1cf0de (FUN_00faee6a), 0x1ea581 (FUN_00fca4b8). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1ea3cb; no runtime behavior is claimed.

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
00fca3cb push -1
00fca3cd push ecx
00fca3ce push 0x82
00fca3d3 push 0x12a2218
00fca3d8 call dword ptr [0x1133958]
00fca3de mov ecx dword ptr [0x12a21a0]
00fca3e4 add esp 0x10
00fca3e7 jmp 0xfc5ca7
```

## Acceptance
The per-RVA result in [acceptance-t598.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t598.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-598` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
