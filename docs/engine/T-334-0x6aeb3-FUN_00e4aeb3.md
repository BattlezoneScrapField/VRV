# FUN_00e4aeb3 (0x6aeb3)

- Ticket: T-334
- RVA: `0x6aeb3` / VA: `0xe4aeb3`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 74 bytes, decoded 74 bytes, 31 instructions
- Body SHA256: `ce808427a83d0820be4c0d3edb4359b6253cb76331f7df03e230d4b9616cc9c1`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-334-0x6aeb3.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x6aeb3.txt`

<!-- procedure-contracts: 0x6aeb3 -->

## Observed static contract
- Direct callees observed: 0x6aeb3 (FUN_00e4aeb3), 0x6aeb3 (FUN_00e4aeb3), 0x72e8d (FUN_00e52e8d), 0x72e8d (FUN_00e52e8d)
- Direct callers observed (3 total): 0x6aea5 (FUN_00e4ae9b), 0x6aec6 (FUN_00e4aeb3), 0x6aed6 (FUN_00e4aeb3)
- Branch census: `{"calls_direct": 4, "jumps_conditional": 3, "returns": 1}`
- Mnemonic profile: push:9, pop:7, mov:4, call:4, cmp:3, je:3, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xe4aecb, 0xe4aeb3, 0xe4aedb, 0xe4aeb3, 0xe4aeed, 0xe52e8d, 0xe52e8d

## Supported behavioral claims
This body a 31-instruction body over 74 retained bytes with 3 observed direct callers. Mnemonic profile: push:9, pop:7, mov:4, call:4, cmp:3, je:3, ret:1. Branch census: {"calls_direct": 4, "jumps_conditional": 3, "returns": 1}. Resolved callees (sample): 0x6aeb3 (FUN_00e4aeb3), 0x6aeb3 (FUN_00e4aeb3), 0x72e8d (FUN_00e52e8d), 0x72e8d (FUN_00e52e8d). Direct callers (sample): 0x6aea5 (FUN_00e4ae9b), 0x6aec6 (FUN_00e4aeb3), 0x6aed6 (FUN_00e4aeb3). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x6aeb3; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 31 instructions)
```asm
00e4aeb3 push ebp
00e4aeb4 mov ebp esp
00e4aeb6 push esi
00e4aeb7 mov esi dword ptr [ebp + 8]
00e4aeba push edi
00e4aebb mov edi ecx
00e4aebd cmp dword ptr [esi + 8] 0
00e4aec1 je 0xe4aecb
00e4aec3 push dword ptr [esi + 8]
00e4aec6 call 0xe4aeb3
00e4aecb cmp dword ptr [esi + 0xc] 0
00e4aecf je 0xe4aedb
00e4aed1 push dword ptr [esi + 0xc]
00e4aed4 mov ecx edi
00e4aed6 call 0xe4aeb3
00e4aedb cmp dword ptr [esi + 4] 0
00e4aedf je 0xe4aeed
00e4aee1 push 0xc
00e4aee3 push dword ptr [esi + 4]
00e4aee6 call 0xe52e8d
00e4aeeb pop ecx
00e4aeec pop ecx
00e4aeed push 0x14
00e4aeef push esi
00e4aef0 call 0xe52e8d
00e4aef5 pop ecx
00e4aef6 pop ecx
00e4aef7 pop edi
00e4aef8 pop esi
00e4aef9 pop ebp
00e4aefa ret 4
```

## Acceptance
The per-RVA result in [acceptance-t334.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t334.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-334` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
