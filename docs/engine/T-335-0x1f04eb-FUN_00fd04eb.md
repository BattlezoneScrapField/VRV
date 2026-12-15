# FUN_00fd04eb (0x1f04eb)

- Ticket: T-335
- RVA: `0x1f04eb` / VA: `0xfd04eb`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 279 bytes, decoded 279 bytes, 56 instructions
- Body SHA256: `731cd755977fb9fba48bc5d6bcb740f4bdf43ed316439679ea5a76311d366711`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-335-0x1f04eb.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1f04eb.txt`

<!-- procedure-contracts: 0x1f04eb -->

## Observed static contract
- Direct callees observed: 0xabb1 (FUN_00deabb1)
- Direct callers observed (9 total): 0x131827 (FUN_00f115c1), 0x14a301 (FUN_00f2a2a9), 0x14edd0 (FUN_00f2ed2e), 0x152ba6 (FUN_00f3270f), 0x16885c (FUN_00f487f7), 0x18a96b (FUN_00f6a773), 0x1f0309 (FUN_00fd013f), 0x1f10b2 (FUN_00fd1094)
- Branch census: `{"calls_direct": 1, "jumps_conditional": 3, "jumps_direct": 3, "returns": 1}`
- Mnemonic profile: movss:20, addss:12, subss:9, comiss:3, jbe:3, jmp:3, push:1, mov:1, call:1, xorps:1, pop:1, ret:1
- SSE/FPU mnemonics: addss, comiss, movss, subss
- Stack memory operands: 0
- Image immediates referenced: 0xdeabb1, 0xfd054d, 0xfd0568, 0xfd0597, 0xfd05ae, 0xfd05dd, 0xfd05f8

## Supported behavioral claims
This body a 56-instruction body over 279 retained bytes with 9 observed direct callers. Mnemonic profile: movss:20, addss:12, subss:9, comiss:3, jbe:3, jmp:3, push:1, mov:1. Branch census: {"calls_direct": 1, "jumps_conditional": 3, "jumps_direct": 3, "returns": 1}. Resolved callees (sample): 0xabb1 (FUN_00deabb1). Direct callers (sample): 0x131827 (FUN_00f115c1), 0x14a301 (FUN_00f2a2a9), 0x14edd0 (FUN_00f2ed2e), 0x152ba6 (FUN_00f3270f), 0x16885c (FUN_00f487f7), 0x18a96b (FUN_00f6a773). SSE/FPU mnemonics: addss, comiss, movss, subss. These are static observations from the retained linear decode of 0x1f04eb; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 56 instructions)
```asm
00fd04eb push esi
00fd04ec mov esi ecx
00fd04ee call 0xdeabb1
00fd04f3 movss xmm3 dword ptr [esi + 0x130]
00fd04fb xorps xmm4 xmm4
00fd04fe subss xmm3 dword ptr [esi + 0x13c]
00fd0506 movss xmm0 dword ptr [esi + 0x134]
00fd050e movss xmm2 dword ptr [esi + 0x138]
00fd0516 subss xmm0 dword ptr [esi + 0x140]
00fd051e subss xmm2 dword ptr [esi + 0x144]
00fd0526 comiss xmm4 xmm3
00fd0529 movss xmm1 dword ptr [eax + 0x30]
00fd052e jbe 0xfd054d
00fd0530 addss xmm1 xmm3
00fd0534 subss xmm1 dword ptr [eax + 0x4c]
00fd0539 movss dword ptr [esi + 0x2f0] xmm1
00fd0541 movss xmm1 dword ptr [eax + 0x4c]
00fd0546 addss xmm1 dword ptr [eax + 0x30]
00fd054b jmp 0xfd0568
00fd054d subss xmm1 dword ptr [eax + 0x4c]
00fd0552 movss dword ptr [esi + 0x2f0] xmm1
00fd055a movss xmm1 dword ptr [eax + 0x30]
00fd055f addss xmm1 xmm3
00fd0563 addss xmm1 dword ptr [eax + 0x4c]
00fd0568 comiss xmm4 xmm0
00fd056b movss dword ptr [esi + 0x2fc] xmm1
00fd0573 movss xmm1 dword ptr [eax + 0x34]
00fd0578 jbe 0xfd0597
00fd057a addss xmm1 xmm0
00fd057e subss xmm1 dword ptr [eax + 0x4c]
00fd0583 movss dword ptr [esi + 0x2f4] xmm1
00fd058b movss xmm0 dword ptr [eax + 0x4c]
```

## Acceptance
The per-RVA result in [acceptance-t335.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t335.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-335` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
