# FUN_00efde4d (0x11de4d)

- Ticket: T-502
- RVA: `0x11de4d` / VA: `0xefde4d`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 73 bytes, decoded 73 bytes, 19 instructions
- Body SHA256: `43f7d18a92d3af221e4f51e1bfc5ce91c35a6639f102d50677e5cba06cfe5f78`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-502-0x11de4d.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x11de4d.txt`

<!-- procedure-contracts: 0x11de4d -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (10 total): 0xd2aa0 (SetLastCurrentPosition), 0xd4d54 (SetRandomHeadingAngle), 0xd661e (SetPosition), 0xd851c (SetVectorPosition), 0xd85a1 (SetPosition), 0x13ca8b (FUN_00f1c847), 0x13cf50 (FUN_00f1cdbb), 0x15505b (FUN_00f34fd3)
- Branch census: `{"jumps_conditional": 5, "returns": 1}`
- Mnemonic profile: cmp:4, mov:4, jne:2, jl:1, jg:1, test:1, movss:1, comiss:1, ja:1, inc:1, cmovg:1, ret:1
- SSE/FPU mnemonics: comiss, movss
- Stack memory operands: 0
- Image immediates referenced: 0x123d730, 0xefde95, 0x123d734, 0xefde95, 0x123d744, 0xefde95, 0xefde7d, 0x11fd5b8

## Supported behavioral claims
A 19-instruction body over 73 retained bytes with 10 observed direct callers. Mnemonic profile: cmp:4, mov:4, jne:2, jl:1, jg:1, test:1, movss:1, comiss:1, ja:1, inc:1, cmovg:1, ret:1. Branch census: {"jumps_conditional": 5, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0xd2aa0 (SetLastCurrentPosition), 0xd4d54 (SetRandomHeadingAngle), 0xd661e (SetPosition), 0xd851c (SetVectorPosition), 0xd85a1 (SetPosition), 0x13ca8b (FUN_00f1c847). SSE/FPU mnemonics: comiss, movss. These are static observations from the retained linear decode of 0x11de4d; no runtime behavior is claimed.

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
00efde4d cmp dword ptr [0x123d730] 0
00efde54 jne 0xefde95
00efde56 cmp dword ptr [0x123d734] 3
00efde5d jl 0xefde95
00efde5f cmp dword ptr [0x123d744] 0
00efde66 jg 0xefde95
00efde68 test cl cl
00efde6a jne 0xefde7d
00efde6c movss xmm0 dword ptr [0x11fd5b8]
00efde74 comiss xmm0 dword ptr [0x1245da4]
00efde7b ja 0xefde95
00efde7d mov eax dword ptr [0x12a8e18]
00efde82 mov ecx dword ptr [eax + 0x64]
00efde85 mov eax dword ptr [0x126d988]
00efde8a inc ecx
00efde8b cmp eax ecx
00efde8d cmovg eax ecx
00efde90 mov dword ptr [0x126d988] eax
00efde95 ret
```

## Acceptance
The per-RVA result in [acceptance-t502.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t502.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-502` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
