# FUN_00e1cbb0 (0x3cbb0)

- Ticket: T-338
- RVA: `0x3cbb0` / VA: `0xe1cbb0`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 30 bytes, decoded 30 bytes, 11 instructions
- Body SHA256: `4828b3e6a6732950cf651589d71264d69da66ff43308884afcd870960fff509c`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-338-0x3cbb0.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x3cbb0.txt`

<!-- procedure-contracts: 0x3cbb0 -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (1 total): 0x3cbe4 (FUN_00e1cbce)
- Branch census: `{"jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: mov:4, push:1, test:1, js:1, imul:1, add:1, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xe1cbca

## Supported behavioral claims
This body a 11-instruction body over 30 retained bytes with 1 observed direct callers. Mnemonic profile: mov:4, push:1, test:1, js:1, imul:1, add:1, pop:1, ret:1. Branch census: {"jumps_conditional": 1, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0x3cbe4 (FUN_00e1cbce). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x3cbb0; no runtime behavior is claimed.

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
00e1cbb0 push ebp
00e1cbb1 mov ebp esp
00e1cbb3 mov edx dword ptr [ebp + 8]
00e1cbb6 test edx edx
00e1cbb8 js 0xe1cbca
00e1cbba imul eax edx 0x14
00e1cbbd mov dword ptr [ecx + 4] edx
00e1cbc0 add eax 0x16bb854
00e1cbc5 mov dword ptr [0x12f8cd0] eax
00e1cbca pop ebp
00e1cbcb ret 4
```

## Acceptance
The per-RVA result in [acceptance-t338.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t338.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-338` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
