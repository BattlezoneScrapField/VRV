# FUN_00fd81cb (0x1f81cb)

- Ticket: T-337
- RVA: `0x1f81cb` / VA: `0xfd81cb`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 50 bytes, decoded 50 bytes, 23 instructions
- Body SHA256: `cb0c10b81601fd8f3684410587c1bb257019289c451085d853b650a03869e4e1`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-337-0x1f81cb.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1f81cb.txt`

<!-- procedure-contracts: 0x1f81cb -->

## Observed static contract
- Direct callees observed: 0x2045d3 (FUN_00fe45d3)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "calls_indirect": 1, "returns": 1}`
- Mnemonic profile: push:8, mov:6, pop:4, call:2, lea:1, and:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0x119b1f8, 0xfe45d3

## Supported behavioral claims
This body a 23-instruction body over 50 retained bytes with 0 observed direct callers. Mnemonic profile: push:8, mov:6, pop:4, call:2, lea:1, and:1, ret:1. Branch census: {"calls_direct": 1, "calls_indirect": 1, "returns": 1}. Resolved callees (sample): 0x2045d3 (FUN_00fe45d3). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1f81cb; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 23 instructions)
```asm
00fd81cb push ebp
00fd81cc mov ebp esp
00fd81ce push ebx
00fd81cf push esi
00fd81d0 push edi
00fd81d1 mov edi dword ptr [ebp + 8]
00fd81d4 mov ebx ecx
00fd81d6 push 0x119b1f8
00fd81db push 4
00fd81dd mov ecx edi
00fd81df mov eax dword ptr [edi]
00fd81e1 lea esi [ebx + 0x4b4]
00fd81e7 push esi
00fd81e8 call dword ptr [eax + 0x5c]
00fd81eb and dword ptr [esi] 0
00fd81ee mov ecx ebx
00fd81f0 push edi
00fd81f1 call 0xfe45d3
00fd81f6 pop edi
00fd81f7 pop esi
00fd81f8 pop ebx
00fd81f9 pop ebp
00fd81fa ret 4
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
