# FUN_00fe8efc (0x208efc)

- Ticket: T-337
- RVA: `0x208efc` / VA: `0xfe8efc`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 23 bytes, decoded 23 bytes, 7 instructions
- Body SHA256: `1379ee8ed1598f25800c6be3fdbf29cd3652a5f0d6704d11b13aebc8fa175ad4`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-337-0x208efc.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x208efc.txt`

<!-- procedure-contracts: 0x208efc -->

## Observed static contract
- Direct callees observed: 0x208bc0 (FUN_00fe8bc0)
- Direct callers observed (1 total): 0x2089fc (FUN_00fe89b6)
- Branch census: `{"calls_direct": 1, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: push:1, cmp:1, je:1, mov:1, call:1, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xfe8f11, 0xfe8bc0

## Supported behavioral claims
This body a 7-instruction body over 23 retained bytes with 1 observed direct callers. Mnemonic profile: push:1, cmp:1, je:1, mov:1, call:1, pop:1, ret:1. Branch census: {"calls_direct": 1, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0x208bc0 (FUN_00fe8bc0). Direct callers (sample): 0x2089fc (FUN_00fe89b6). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x208efc; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 7 instructions)
```asm
00fe8efc push ecx
00fe8efd cmp byte ptr [0xb6746aa] 0
00fe8f04 je 0xfe8f11
00fe8f06 mov ecx dword ptr [0x12a2408]
00fe8f0c call 0xfe8bc0
00fe8f11 pop ecx
00fe8f12 ret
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
