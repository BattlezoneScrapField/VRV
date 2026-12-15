# CalcCliffs (0xd50b1)

- Ticket: T-338
- RVA: `0xd50b1` / VA: `0xeb50b1`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 302 bytes, decoded 302 bytes, 71 instructions
- Body SHA256: `b9f7a001f05bd783ed8aaa12fa4849cbf6d2c56f19ec5a24674bc082d59664a0`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-338-0xd50b1.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd50b1.txt`

<!-- procedure-contracts: 0xd50b1 -->

## Observed static contract
- Direct callees observed: 0xa0d22 (FUN_00e80d22), 0x272581 (FUN_01052581)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 2, "jumps_conditional": 3, "returns": 1}`
- Mnemonic profile: movsd:12, movss:8, movaps:8, mov:6, mulss:4, cvtps2pd:4, subsd:4, addsd:4, push:3, sub:2, call:2, test:2
- SSE/FPU mnemonics: addsd, cvtps2pd, maxss, minss, movsd, movss, mulss, subsd
- Stack memory operands: 9
- Image immediates referenced: 0xe80d22, 0xeb51dd, 0x11fd7b0, 0x11fd8a0, 0xeb511a, 0xeb50e7, 0x1246530, 0x1246538

## Supported behavioral claims
This body a 71-instruction body over 302 retained bytes with 0 observed direct callers. Mnemonic profile: movsd:12, movss:8, movaps:8, mov:6, mulss:4, cvtps2pd:4, subsd:4, addsd:4. Branch census: {"calls_direct": 2, "jumps_conditional": 3, "returns": 1}. Resolved callees (sample): 0xa0d22 (FUN_00e80d22), 0x272581 (FUN_01052581). Direct callers (sample): none observed. SSE/FPU mnemonics: addsd, cvtps2pd, maxss, minss, movsd, movss, mulss, subsd. These are static observations from the retained linear decode of 0xd50b1; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 71 instructions)
```asm
00eb50b1 push ebp
00eb50b2 mov ebp esp
00eb50b4 mov ecx dword ptr [ebp + 8]
00eb50b7 sub esp 0x20
00eb50ba call 0xe80d22
00eb50bf test eax eax
00eb50c1 je 0xeb51dd
00eb50c7 movss xmm2 dword ptr [0x11fd7b0]
00eb50cf movss xmm3 dword ptr [0x11fd8a0]
00eb50d7 movaps xmm4 xmm2
00eb50da mov ecx dword ptr [eax + 8]
00eb50dd movaps xmm5 xmm3
00eb50e0 test ecx ecx
00eb50e2 jle 0xeb511a
00eb50e4 mov eax dword ptr [eax + 0xc]
00eb50e7 movss xmm1 dword ptr [eax]
00eb50eb lea eax [eax + 8]
00eb50ee movaps xmm0 xmm1
00eb50f1 maxss xmm1 xmm3
00eb50f5 minss xmm0 xmm2
00eb50f9 movaps xmm3 xmm1
00eb50fc movss xmm1 dword ptr [eax - 4]
00eb5101 movaps xmm2 xmm0
00eb5104 movaps xmm0 xmm1
00eb5107 minss xmm0 xmm4
00eb510b maxss xmm1 xmm5
00eb510f movaps xmm4 xmm0
00eb5112 movaps xmm5 xmm1
00eb5115 sub ecx 1
00eb5118 jne 0xeb50e7
00eb511a movss xmm0 dword ptr [0x12facd8]
00eb5122 mulss xmm0 xmm2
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
