# FUN_00f7aedc (0x19aedc)

- Ticket: T-532
- RVA: `0x19aedc` / VA: `0xf7aedc`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 90 bytes, decoded 90 bytes, 30 instructions
- Body SHA256: `b19b4d3e8b62dc37121fe6a087805f345a6e27a20a7a139e10521261e0ecd0a1`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-532-0x19aedc.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x19aedc.txt`

<!-- procedure-contracts: 0x19aedc -->

## Observed static contract
- Direct callees observed: 0x1ca09 (FUN_00dfca09), 0x1ca09 (FUN_00dfca09), 0x1ca09 (FUN_00dfca09), 0x1ca09 (FUN_00dfca09)
- Direct callers observed (3 total): 0x19ae94 (unnamed), 0x1a9467 (FUN_00f89251), 0x1a9734 (FUN_00f896fc)
- Branch census: `{"calls_direct": 4, "jumps_conditional": 4, "returns": 1}`
- Mnemonic profile: push:9, mov:5, test:4, je:4, call:4, add:2, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xf7aef2, 0xf79d44, 0xdfca09, 0xf7af35, 0xf79729, 0xdfca09, 0xf7af34, 0xdfca09

## Supported behavioral claims
A 30-instruction body over 90 retained bytes with 3 observed direct callers. Mnemonic profile: push:9, mov:5, test:4, je:4, call:4, add:2, pop:1, ret:1. Branch census: {"calls_direct": 4, "jumps_conditional": 4, "returns": 1}. Resolved callees (sample): 0x1ca09 (FUN_00dfca09), 0x1ca09 (FUN_00dfca09), 0x1ca09 (FUN_00dfca09), 0x1ca09 (FUN_00dfca09). Direct callers (sample): 0x19ae94 (unnamed), 0x1a9467 (FUN_00f89251), 0x1a9734 (FUN_00f896fc). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x19aedc; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 30 instructions)
```asm
00f7aedc mov ecx dword ptr [0x126d8ac]
00f7aee2 test ecx ecx
00f7aee4 je 0xf7aef2
00f7aee6 push 4
00f7aee8 push 0xf79d44
00f7aeed call 0xdfca09
00f7aef2 mov ecx dword ptr [0x126d89c]
00f7aef8 test ecx ecx
00f7aefa je 0xf7af35
00f7aefc push esi
00f7aefd push 2
00f7aeff mov esi 0xf79729
00f7af04 push esi
00f7af05 call 0xdfca09
00f7af0a mov ecx dword ptr [0x126d89c]
00f7af10 test ecx ecx
00f7af12 je 0xf7af34
00f7af14 push 2
00f7af16 push esi
00f7af17 add ecx 0x28
00f7af1a call 0xdfca09
00f7af1f mov ecx dword ptr [0x126d89c]
00f7af25 test ecx ecx
00f7af27 je 0xf7af34
00f7af29 push 2
00f7af2b push esi
00f7af2c add ecx 0x50
00f7af2f call 0xdfca09
00f7af34 pop esi
00f7af35 ret
```

## Acceptance
The per-RVA result in [acceptance-t532.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t532.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-532` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
