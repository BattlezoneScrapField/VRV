# FUN_00fdbea5 (0x1fbea5)

- Ticket: T-333
- RVA: `0x1fbea5` / VA: `0xfdbea5`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 46 bytes, decoded 46 bytes, 15 instructions
- Body SHA256: `83ff358ee81c063c4bdd6d180614f3181cd064000dd4326aeb8cc34c40867280`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-333-0x1fbea5.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1fbea5.txt`

<!-- procedure-contracts: 0x1fbea5 -->

## Observed static contract
- Direct callees observed: 0xef52c (FUN_00ecf52c), 0xf3a43 (FUN_00ed3a43)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 2, "jumps_conditional": 3, "returns": 1}`
- Mnemonic profile: mov:3, test:3, je:3, call:2, push:1, and:1, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xfdbed1, 0xecf52c, 0xfdbed1, 0xfdbed1, 0xed3a43

## Supported behavioral claims
This body a 15-instruction body over 46 retained bytes with 0 observed direct callers. Mnemonic profile: mov:3, test:3, je:3, call:2, push:1, and:1, pop:1, ret:1. Branch census: {"calls_direct": 2, "jumps_conditional": 3, "returns": 1}. Resolved callees (sample): 0xef52c (FUN_00ecf52c), 0xf3a43 (FUN_00ed3a43). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1fbea5; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 15 instructions)
```asm
00fdbea5 push esi
00fdbea6 mov esi ecx
00fdbea8 mov ecx dword ptr [esi + 0x4c8]
00fdbeae test ecx ecx
00fdbeb0 je 0xfdbed1
00fdbeb2 call 0xecf52c
00fdbeb7 test al al
00fdbeb9 je 0xfdbed1
00fdbebb mov ecx dword ptr [esi + 0x4c8]
00fdbec1 test ecx ecx
00fdbec3 je 0xfdbed1
00fdbec5 call 0xed3a43
00fdbeca and dword ptr [esi + 0x4c8] 0
00fdbed1 pop esi
00fdbed2 ret
```

## Acceptance
The per-RVA result in [acceptance-t333.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t333.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-333` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
