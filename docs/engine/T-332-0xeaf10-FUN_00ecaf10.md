# FUN_00ecaf10 (0xeaf10)

- Ticket: T-332
- RVA: `0xeaf10` / VA: `0xecaf10`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 14 bytes, decoded 14 bytes, 4 instructions
- Body SHA256: `74cc4be7caaae55f5106d58c68b0c83b7e5f7bcf0e8a6334e783ea705cd355e6`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-332-0xeaf10.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xeaf10.txt`

<!-- procedure-contracts: 0xeaf10 -->

## Observed static contract
- Direct callees observed: 0xed3dd (FUN_00ecd3dd)
- Direct callers observed (1 total): 0xeaf4d (FUN_00ecaf24)
- Branch census: `{"calls_direct": 1, "returns": 1}`
- Mnemonic profile: mov:2, call:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xecd3dd, 0x118fbc4

## Supported behavioral claims
This body a 4-instruction body over 14 retained bytes with 1 observed direct callers. Mnemonic profile: mov:2, call:1, ret:1. Branch census: {"calls_direct": 1, "returns": 1}. Resolved callees (sample): 0xed3dd (FUN_00ecd3dd). Direct callers (sample): 0xeaf4d (FUN_00ecaf24). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xeaf10; no runtime behavior is claimed.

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
00ecaf10 call 0xecd3dd
00ecaf15 mov dword ptr [ecx] 0x118fbc4
00ecaf1b mov eax ecx
00ecaf1d ret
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
