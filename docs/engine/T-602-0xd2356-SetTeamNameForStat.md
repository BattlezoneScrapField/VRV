# SetTeamNameForStat (0xd2356)

- Ticket: T-602
- RVA: `0xd2356` / VA: `0xeb2356`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 15 bytes, decoded 15 bytes, 6 instructions
- Body SHA256: `709fb79e02adfe846d8a8eb133b469a1da126e616178d5101643d1a1e07cc74e`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-602-0xd2356.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd2356.txt`

<!-- procedure-contracts: 0xd2356 -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (0 total): none observed
- Branch census: `{"jumps_direct": 1}`
- Mnemonic profile: mov:3, push:1, pop:1, jmp:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0xefde96

## Supported behavioral claims
A 6-instruction body over 15 retained bytes with 0 observed direct callers. Mnemonic profile: mov:3, push:1, pop:1, jmp:1. Branch census: {"jumps_direct": 1}. Resolved callees (sample): none. Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd2356; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 6 instructions)
```asm
00eb2356 push ebp
00eb2357 mov ebp esp
00eb2359 mov edx dword ptr [ebp + 0xc]
00eb235c mov ecx dword ptr [ebp + 8]
00eb235f pop ebp
00eb2360 jmp 0xefde96
```

## Acceptance
The per-RVA result in [acceptance-t602.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t602.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-602` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
