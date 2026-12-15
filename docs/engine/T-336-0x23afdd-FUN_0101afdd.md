# FUN_0101afdd (0x23afdd)

- Ticket: T-336
- RVA: `0x23afdd` / VA: `0x101afdd`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 257 bytes, decoded 257 bytes, 62 instructions
- Body SHA256: `4a6a47efb4e7c94b2aaad1c3bddac7bcb1a2665a2236a1fa762186a55108e3ba`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-336-0x23afdd.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x23afdd.txt`

<!-- procedure-contracts: 0x23afdd -->

## Observed static contract
- Direct callees observed: 0x241b7e (FUN_01021b7e), 0x21e35d (FUN_00ffe35d), 0x72e4c (__security_check_cookie)
- Direct callers observed (2 total): 0x23db85 (FUN_0101db79), 0x240e94 (FUN_01020e85)
- Branch census: `{"calls_direct": 3, "calls_indirect": 1, "jumps_conditional": 1, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: movss:18, mov:11, push:7, call:4, lea:4, mulss:3, pop:3, and:2, xor:2, sub:1, ucomiss:1, lahf:1
- SSE/FPU mnemonics: divss, movss, mulss, ucomiss
- Stack memory operands: 9
- Image immediates referenced: 0x123c034, 0x1021b7e, 0x11fd04c, 0x101b064, 0x11fd7b0, 0x101b070, 0x11fd27c, 0xffe35d

## Supported behavioral claims
This body a 62-instruction body over 257 retained bytes with 2 observed direct callers. Mnemonic profile: movss:18, mov:11, push:7, call:4, lea:4, mulss:3, pop:3, and:2. Branch census: {"calls_direct": 3, "calls_indirect": 1, "jumps_conditional": 1, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x241b7e (FUN_01021b7e), 0x21e35d (FUN_00ffe35d), 0x72e4c (__security_check_cookie). Direct callers (sample): 0x23db85 (FUN_0101db79), 0x240e94 (FUN_01020e85). SSE/FPU mnemonics: divss, movss, mulss, ucomiss. These are static observations from the retained linear decode of 0x23afdd; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 62 instructions)
```asm
0101afdd push ebp
0101afde mov ebp esp
0101afe0 and esp 0xfffffff0
0101afe3 sub esp 0x5c
0101afe6 mov eax dword ptr [0x123c034]
0101afeb xor eax esp
0101afed mov dword ptr [esp + 0x58] eax
0101aff1 mov eax dword ptr [ebp + 8]
0101aff4 push esi
0101aff5 push dword ptr [ebp + 0xc]
0101aff8 mov esi ecx
0101affa push eax
0101affb call 0x1021b7e
0101b000 mov eax dword ptr [esi + 0x41c]
0101b006 lea ecx [esi + 0x320]
0101b00c movss xmm1 dword ptr [esi + 0x78]
0101b011 movss xmm3 dword ptr [esi + 0x70]
0101b016 movss xmm2 dword ptr [esi + 0x74]
0101b01b movss xmm0 dword ptr [eax + 0x620]
0101b023 mulss xmm1 xmm0
0101b027 mulss xmm3 xmm0
0101b02b mulss xmm2 xmm0
0101b02f movss dword ptr [ecx] xmm3
0101b033 movss dword ptr [ecx + 8] xmm1
0101b038 movss dword ptr [ecx + 4] xmm2
0101b03d movss xmm1 dword ptr [eax + 0x620]
0101b045 ucomiss xmm1 dword ptr [0x11fd04c]
0101b04c movss dword ptr [esi + 0x36c] xmm1
0101b054 lahf
0101b055 test ah 0x44
0101b058 jp 0x101b064
0101b05a movss xmm0 dword ptr [0x11fd7b0]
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
