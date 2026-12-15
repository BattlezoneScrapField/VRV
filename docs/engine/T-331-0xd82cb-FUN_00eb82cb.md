# FUN_00eb82cb (0xd82cb)

- Ticket: T-331
- RVA: `0xd82cb` / VA: `0xeb82cb`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 113 bytes, decoded 113 bytes, 40 instructions
- Body SHA256: `2a0df6821f69393b746c9fc03c8fc5a65e6a5b66033b750d900c4564511ef243`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-331-0xd82cb.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd82cb.txt`

<!-- procedure-contracts: 0xd82cb -->

## Observed static contract
- Direct callees observed: 0xb37d (FUN_00deb37d), 0xb37d (FUN_00deb37d), 0xabb1 (FUN_00deabb1), 0xabb1 (FUN_00deabb1)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 4, "calls_indirect": 1, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:8, push:5, call:5, pop:5, test:2, je:2, movss:2, subss:2, mulss:2, lea:1, addss:1, cvtps2pd:1
- SSE/FPU mnemonics: addss, cvtps2pd, movsd, movss, mulss, subss
- Stack memory operands: 3
- Image immediates referenced: 0xdeb37d, 0xdeb37d, 0xeb8333, 0xeb8333, 0xdeabb1, 0xdeabb1, 0x11337d8, 0xeb8339

## Supported behavioral claims
This body a 40-instruction body over 113 retained bytes with 0 observed direct callers. Mnemonic profile: mov:8, push:5, call:5, pop:5, test:2, je:2, movss:2, subss:2. Branch census: {"calls_direct": 4, "calls_indirect": 1, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0xb37d (FUN_00deb37d), 0xb37d (FUN_00deb37d), 0xabb1 (FUN_00deabb1), 0xabb1 (FUN_00deabb1). Direct callers (sample): none observed. SSE/FPU mnemonics: addss, cvtps2pd, movsd, movss, mulss, subss. These are static observations from the retained linear decode of 0xd82cb; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 40 instructions)
```asm
00eb82cb push ebp
00eb82cc mov ebp esp
00eb82ce mov ecx dword ptr [ebp + 8]
00eb82d1 push edi
00eb82d2 mov ecx dword ptr [ecx]
00eb82d4 call 0xdeb37d
00eb82d9 mov ecx dword ptr [ebp + 0xc]
00eb82dc mov edi eax
00eb82de mov ecx dword ptr [ecx]
00eb82e0 call 0xdeb37d
00eb82e5 test edi edi
00eb82e7 je 0xeb8333
00eb82e9 test eax eax
00eb82eb je 0xeb8333
00eb82ed push esi
00eb82ee mov ecx eax
00eb82f0 call 0xdeabb1
00eb82f5 mov ecx edi
00eb82f7 lea esi [eax + 0x30]
00eb82fa call 0xdeabb1
00eb82ff push ecx
00eb8300 push ecx
00eb8301 movss xmm0 dword ptr [eax + 0x38]
00eb8306 movss xmm1 dword ptr [eax + 0x30]
00eb830b subss xmm0 dword ptr [esi + 8]
00eb8310 subss xmm1 dword ptr [esi]
00eb8314 mulss xmm0 xmm0
00eb8318 mulss xmm1 xmm1
00eb831c addss xmm0 xmm1
00eb8320 cvtps2pd xmm0 xmm0
00eb8323 movsd qword ptr [esp] xmm0
00eb8328 call dword ptr [0x11337d8]
```

## Acceptance
The per-RVA result in [acceptance-t331.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t331.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-331` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
