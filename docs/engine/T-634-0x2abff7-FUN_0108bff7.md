# FUN_0108bff7 (0x2abff7)

- Ticket: T-634
- RVA: `0x2abff7` / VA: `0x108bff7`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 32 bytes, decoded 32 bytes, 10 instructions
- Body SHA256: `21149de1fabe3e81e71523a16803a51c4658bd8c1754ed36579da96f93de5aeb`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-634-0x2abff7.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x2abff7.txt`

<!-- procedure-contracts: 0x2abff7 -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (2 total): 0x4a796 (FUN_00e2a793), 0x4a7bb (FUN_00e2a7b2)
- Branch census: `{"calls_indirect": 1, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: mov:3, push:2, cmp:1, je:1, call:1, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0x11cbd0c, 0x108c00f, 0x113367c, 0x11cbd00

## Supported behavioral claims
A 10-instruction body over 32 retained bytes with 2 observed direct callers. Mnemonic profile: mov:3, push:2, cmp:1, je:1, call:1, pop:1, ret:1. Branch census: {"calls_indirect": 1, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0x4a796 (FUN_00e2a793), 0x4a7bb (FUN_00e2a7b2). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x2abff7; no runtime behavior is claimed.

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
0108bff7 push esi
0108bff8 mov esi ecx
0108bffa cmp dword ptr [esi + 0x24] -1
0108bffe mov dword ptr [esi] 0x11cbd0c
0108c004 je 0x108c00f
0108c006 push dword ptr [esi + 0x24]
0108c009 call dword ptr [0x113367c]
0108c00f mov dword ptr [esi] 0x11cbd00
0108c015 pop esi
0108c016 ret
```

## Acceptance
The per-RVA result in [acceptance-t634.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t634.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-634` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
