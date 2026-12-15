# FUN_00fcdc13 (0x1edc13)

- Ticket: T-335
- RVA: `0x1edc13` / VA: `0xfcdc13`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 606 bytes, decoded 606 bytes, 172 instructions
- Body SHA256: `7e977d63992090f54f42adaac5e5a256843214e3d0b7a8ce2a821cc5d7cc883f`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-335-0x1edc13.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1edc13.txt`

<!-- procedure-contracts: 0x1edc13 -->

## Observed static contract
- Direct callees observed: 0x2b8e10 (FUN_01098e10), 0xabb1 (FUN_00deabb1), 0xabb1 (FUN_00deabb1)
- Direct callers observed (1 total): 0x219211 (FUN_00ff9124)
- Branch census: `{"calls_direct": 3, "calls_indirect": 1, "jumps_conditional": 18, "jumps_direct": 9, "returns": 1}`
- Mnemonic profile: mov:26, movss:23, mulss:16, comiss:15, push:10, jmp:9, jbe:8, pop:7, movaps:6, xor:5, cmp:5, cmova:5
- SSE/FPU mnemonics: addss, comiss, cvtdq2ps, cvtps2pd, divss, movsd, movss, mulss, subss
- Stack memory operands: 12
- Image immediates referenced: 0x1098e10, 0x11337d8, 0x11fd27c, 0xfcdcac, 0xdeabb1, 0xdeabb1, 0xfcdda6, 0xfcdd5f

## Supported behavioral claims
This body a 172-instruction body over 606 retained bytes with 1 observed direct callers. Mnemonic profile: mov:26, movss:23, mulss:16, comiss:15, push:10, jmp:9, jbe:8, pop:7. Branch census: {"calls_direct": 3, "calls_indirect": 1, "jumps_conditional": 18, "jumps_direct": 9, "returns": 1}. Resolved callees (sample): 0x2b8e10 (FUN_01098e10), 0xabb1 (FUN_00deabb1), 0xabb1 (FUN_00deabb1). Direct callers (sample): 0x219211 (FUN_00ff9124). SSE/FPU mnemonics: addss, comiss, cvtdq2ps, cvtps2pd, divss, movsd, movss, mulss, subss. These are static observations from the retained linear decode of 0x1edc13; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 172 instructions)
```asm
00fcdc13 push ebp
00fcdc14 mov ebp esp
00fcdc16 push ecx
00fcdc17 push ecx
00fcdc18 mov eax dword ptr [0x13dc27c]
00fcdc1d sub eax dword ptr [0x13dc274]
00fcdc23 push ebx
00fcdc24 push esi
00fcdc25 mov esi dword ptr [ebp + 8]
00fcdc28 movd xmm0 eax
00fcdc2c cvtdq2ps xmm0 xmm0
00fcdc2f push edi
00fcdc30 mov edi ecx
00fcdc32 movss dword ptr [ebp - 4] xmm0
00fcdc37 call 0x1098e10
00fcdc3c push ecx
00fcdc3d push ecx
00fcdc3e movss xmm1 dword ptr [eax + 0x30]
00fcdc43 movss xmm2 dword ptr [eax + 0x34]
00fcdc48 subss xmm2 dword ptr [esi + 0xc4]
00fcdc50 subss xmm1 dword ptr [esi + 0xc0]
00fcdc58 movss xmm0 dword ptr [eax + 0x38]
00fcdc5d subss xmm0 dword ptr [esi + 0xc8]
00fcdc65 mulss xmm2 xmm2
00fcdc69 mulss xmm1 xmm1
00fcdc6d mulss xmm0 xmm0
00fcdc71 addss xmm2 xmm1
00fcdc75 addss xmm2 xmm0
00fcdc79 cvtps2pd xmm0 xmm2
00fcdc7c movsd qword ptr [esp] xmm0
00fcdc81 call dword ptr [0x11337d8]
00fcdc87 movss xmm0 dword ptr [0x11fd27c]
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
