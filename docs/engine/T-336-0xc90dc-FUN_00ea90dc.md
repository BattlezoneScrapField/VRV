# FUN_00ea90dc (0xc90dc)

- Ticket: T-336
- RVA: `0xc90dc` / VA: `0xea90dc`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 385 bytes, decoded 385 bytes, 72 instructions
- Body SHA256: `ff967f78f384faf8794dc2491de00e439deec650e51048a2c460cf6e7e00f40d`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-336-0xc90dc.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xc90dc.txt`

<!-- procedure-contracts: 0xc90dc -->

## Observed static contract
- Direct callees observed: 0x3372a0 (FUN_011172a0), 0x33727f (FUN_0111727f)
- Direct callers observed (3 total): 0xc8fe7 (FUN_00ea8f1a), 0xc90b1 (FUN_00ea9073), 0xc936f (FUN_00ea92ac)
- Branch census: `{"calls_direct": 2, "jumps_conditional": 4, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: movss:26, mulss:7, push:5, mov:5, subss:5, addss:5, movaps:3, cmp:2, comiss:2, jb:2, call:2, pop:2
- SSE/FPU mnemonics: addss, comiss, divss, movss, mulss, subss
- Stack memory operands: 4
- Image immediates referenced: 0x11fd554, 0xea9118, 0xea9118, 0x11172a0, 0x111727f, 0xea9223, 0x11fd1d4, 0x11fd554

## Supported behavioral claims
This body a 72-instruction body over 385 retained bytes with 3 observed direct callers. Mnemonic profile: movss:26, mulss:7, push:5, mov:5, subss:5, addss:5, movaps:3, cmp:2. Branch census: {"calls_direct": 2, "jumps_conditional": 4, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x3372a0 (FUN_011172a0), 0x33727f (FUN_0111727f). Direct callers (sample): 0xc8fe7 (FUN_00ea8f1a), 0xc90b1 (FUN_00ea9073), 0xc936f (FUN_00ea92ac). SSE/FPU mnemonics: addss, comiss, divss, movss, mulss, subss. These are static observations from the retained linear decode of 0xc90dc; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 72 instructions)
```asm
00ea90dc push ebp
00ea90dd mov ebp esp
00ea90df push ecx
00ea90e0 push ecx
00ea90e1 movss xmm1 dword ptr [0x11fd554]
00ea90e9 push esi
00ea90ea mov esi ecx
00ea90ec push edi
00ea90ed mov eax dword ptr [esi + 0x14]
00ea90f0 mov edi dword ptr [eax + 0x478]
00ea90f6 cmp byte ptr [edi + 0x4524] 0
00ea90fd jne 0xea9118
00ea90ff movss xmm0 dword ptr [esi + 0x164]
00ea9107 comiss xmm0 xmm1
00ea910a jb 0xea9118
00ea910c subss xmm0 xmm1
00ea9110 movss dword ptr [esi + 0x164] xmm0
00ea9118 movss xmm0 dword ptr [esi + 0x164]
00ea9120 movss dword ptr [ebp - 4] xmm0
00ea9125 call 0x11172a0
00ea912a movss dword ptr [ebp - 8] xmm0
00ea912f movss xmm0 dword ptr [ebp - 4]
00ea9134 call 0x111727f
00ea9139 movss xmm3 dword ptr [esi + 0x158]
00ea9141 movaps xmm2 xmm0
00ea9144 movss xmm0 dword ptr [esi + 0x16c]
00ea914c movaps xmm1 xmm3
00ea914f mulss xmm1 dword ptr [ebp - 8]
00ea9154 mulss xmm3 xmm2
00ea9158 addss xmm1 dword ptr [esi + 0x168]
00ea9160 addss xmm3 dword ptr [esi + 0x170]
00ea9168 movss dword ptr [esi + 0x178] xmm0
```

## Acceptance
The per-RVA result in [acceptance-t336.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t336.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-336` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
