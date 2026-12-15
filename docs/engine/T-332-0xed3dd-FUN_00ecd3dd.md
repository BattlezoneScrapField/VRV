# FUN_00ecd3dd (0xed3dd)

- Ticket: T-332
- RVA: `0xed3dd` / VA: `0xecd3dd`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 14 bytes, decoded 14 bytes, 4 instructions
- Body SHA256: `973a9a1458a2d978fff762af8d7be34213039693d23a57a32cafa8e20dc746d6`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-332-0xed3dd.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xed3dd.txt`

<!-- procedure-contracts: 0xed3dd -->

## Observed static contract
- Direct callees observed: 0xca5a1 (FUN_00eaa5a1)
- Direct callers observed (12 total): 0xeaec7 (FUN_00ecaec7), 0xeaf10 (FUN_00ecaf10), 0xeb633 (FUN_00ecb633), 0xeb67c (FUN_00ecb67c), 0xeb6c5 (FUN_00ecb6c5), 0xec119 (FUN_00ecc119), 0xec162 (FUN_00ecc162), 0xecc7c (FUN_00eccc4f)
- Branch census: `{"calls_direct": 1, "returns": 1}`
- Mnemonic profile: mov:2, call:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xeaa5a1, 0x11908fc

## Supported behavioral claims
This body a 4-instruction body over 14 retained bytes with 12 observed direct callers. Mnemonic profile: mov:2, call:1, ret:1. Branch census: {"calls_direct": 1, "returns": 1}. Resolved callees (sample): 0xca5a1 (FUN_00eaa5a1). Direct callers (sample): 0xeaec7 (FUN_00ecaec7), 0xeaf10 (FUN_00ecaf10), 0xeb633 (FUN_00ecb633), 0xeb67c (FUN_00ecb67c), 0xeb6c5 (FUN_00ecb6c5), 0xec119 (FUN_00ecc119). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xed3dd; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 4 instructions)
```asm
00ecd3dd call 0xeaa5a1
00ecd3e2 mov dword ptr [ecx] 0x11908fc
00ecd3e8 mov eax ecx
00ecd3ea ret
```

## Acceptance
The per-RVA result in [acceptance-t332.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t332.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-332` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
