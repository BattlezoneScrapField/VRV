# FUN_00ead41f (0xcd41f)

- Ticket: T-337
- RVA: `0xcd41f` / VA: `0xead41f`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 29 bytes, decoded 29 bytes, 10 instructions
- Body SHA256: `f5a8509fbe98c5a4db96cb8c245cdc09365ba57345d77963569fae87791120ce`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-337-0xcd41f.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xcd41f.txt`

<!-- procedure-contracts: 0xcd41f -->

## Observed static contract
- Direct callees observed: 0x219bd7 (FUN_00ff9bd7), 0x219bd7 (FUN_00ff9bd7)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 2, "returns": 1}`
- Mnemonic profile: mov:5, call:2, push:1, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xff9bd7, 0xff9bd7

## Supported behavioral claims
This body a 10-instruction body over 29 retained bytes with 0 observed direct callers. Mnemonic profile: mov:5, call:2, push:1, pop:1, ret:1. Branch census: {"calls_direct": 2, "returns": 1}. Resolved callees (sample): 0x219bd7 (FUN_00ff9bd7), 0x219bd7 (FUN_00ff9bd7). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xcd41f; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 10 instructions)
```asm
00ead41f push esi
00ead420 mov esi ecx
00ead422 mov ecx dword ptr [esi + 0x28]
00ead425 call 0xff9bd7
00ead42a mov ecx dword ptr [esi + 0x2c]
00ead42d mov dword ptr [esi + 0x28] eax
00ead430 call 0xff9bd7
00ead435 mov dword ptr [esi + 0x2c] eax
00ead438 pop esi
00ead439 ret 4
```

## Acceptance
The per-RVA result in [acceptance-t337.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t337.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-337` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
