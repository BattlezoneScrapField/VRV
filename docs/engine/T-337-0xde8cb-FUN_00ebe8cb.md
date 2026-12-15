# FUN_00ebe8cb (0xde8cb)

- Ticket: T-337
- RVA: `0xde8cb` / VA: `0xebe8cb`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 47 bytes, decoded 47 bytes, 17 instructions
- Body SHA256: `e1bb374bcb944608edce3d232dcc0d8cff1eec1d3791127159f8efa0f1c50d23`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-337-0xde8cb.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xde8cb.txt`

<!-- procedure-contracts: 0xde8cb -->

## Observed static contract
- Direct callees observed: 0xa14d2 (FUN_00e814d2)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "returns": 1}`
- Mnemonic profile: mov:6, push:4, pop:3, and:2, call:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xe814d2

## Supported behavioral claims
This body a 17-instruction body over 47 retained bytes with 0 observed direct callers. Mnemonic profile: mov:6, push:4, pop:3, and:2, call:1, ret:1. Branch census: {"calls_direct": 1, "returns": 1}. Resolved callees (sample): 0xa14d2 (FUN_00e814d2). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xde8cb; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 17 instructions)
```asm
00ebe8cb push ebp
00ebe8cc mov ebp esp
00ebe8ce push esi
00ebe8cf mov esi dword ptr [ebp + 8]
00ebe8d2 push edi
00ebe8d3 push esi
00ebe8d4 mov edi ecx
00ebe8d6 call 0xe814d2
00ebe8db and dword ptr [edi + 0x1c] 0
00ebe8df and dword ptr [edi + 0x38] 0
00ebe8e3 mov dword ptr [edi + 0x24] esi
00ebe8e6 mov dword ptr [edi + 0x20] 1
00ebe8ed mov dword ptr [edi + 0x3c] 0x40a00000
00ebe8f4 pop edi
00ebe8f5 pop esi
00ebe8f6 pop ebp
00ebe8f7 ret 4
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
