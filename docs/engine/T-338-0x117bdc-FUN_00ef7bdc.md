# FUN_00ef7bdc (0x117bdc)

- Ticket: T-338
- RVA: `0x117bdc` / VA: `0xef7bdc`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 111 bytes, decoded 111 bytes, 19 instructions
- Body SHA256: `e24525fb69003ab19402669a8ae5189892eda5edaf34b72c93ae740942fde623`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-338-0x117bdc.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x117bdc.txt`

<!-- procedure-contracts: 0x117bdc -->

## Observed static contract
- Direct callees observed: 0x26fd31 (FUN_0104fd31)
- Direct callers observed (1 total): 0x1a990b (FUN_00f896fc)
- Branch census: `{"calls_direct": 1, "jumps_conditional": 2, "returns": 1}`
- Mnemonic profile: movss:10, comiss:2, ja:2, minss:2, mov:1, call:1, ret:1
- SSE/FPU mnemonics: comiss, minss, movss
- Stack memory operands: 0
- Image immediates referenced: 0xef7bf5, 0xef7c20, 0x104fd31

## Supported behavioral claims
This body a 19-instruction body over 111 retained bytes with 1 observed direct callers. Mnemonic profile: movss:10, comiss:2, ja:2, minss:2, mov:1, call:1, ret:1. Branch census: {"calls_direct": 1, "jumps_conditional": 2, "returns": 1}. Resolved callees (sample): 0x26fd31 (FUN_0104fd31). Direct callers (sample): 0x1a990b (FUN_00f896fc). SSE/FPU mnemonics: comiss, minss, movss. These are static observations from the retained linear decode of 0x117bdc; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 19 instructions)
```asm
00ef7bdc movss xmm0 dword ptr [0x1263de4]
00ef7be4 comiss xmm0 dword ptr [ecx]
00ef7be7 ja 0xef7bf5
00ef7be9 movss xmm0 dword ptr [0x1263de0]
00ef7bf1 minss xmm0 dword ptr [ecx]
00ef7bf5 movss xmm2 dword ptr [0x1263ddc]
00ef7bfd movss dword ptr [0x14b84fc] xmm0
00ef7c05 movss dword ptr [0x14b8508] xmm0
00ef7c0d comiss xmm2 dword ptr [ecx + 4]
00ef7c11 ja 0xef7c20
00ef7c13 movss xmm2 dword ptr [0x1263dd8]
00ef7c1b minss xmm2 dword ptr [ecx + 4]
00ef7c20 mov ecx 0x14b8500
00ef7c25 movss dword ptr [0x14b8504] xmm2
00ef7c2d movss dword ptr [0x14b8510] xmm2
00ef7c35 call 0x104fd31
00ef7c3a movss xmm0 dword ptr [0x14b8500]
00ef7c42 movss dword ptr [0x14b850c] xmm0
00ef7c4a ret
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
