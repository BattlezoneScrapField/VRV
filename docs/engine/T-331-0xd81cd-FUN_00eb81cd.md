# FUN_00eb81cd (0xd81cd)

- Ticket: T-331
- RVA: `0xd81cd` / VA: `0xeb81cd`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 148 bytes, decoded 148 bytes, 51 instructions
- Body SHA256: `452df87bcf3a4fccd7a487c06e114b2d7c2b7a549f9e06c660c95b5b5de53f8d`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-331-0xd81cd.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd81cd.txt`

<!-- procedure-contracts: 0xd81cd -->

## Observed static contract
- Direct callees observed: 0xb37d (FUN_00deb37d), 0xa0d22 (FUN_00e80d22), 0xabb1 (FUN_00deabb1)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 3, "calls_indirect": 1, "jumps_conditional": 3, "jumps_direct": 2, "returns": 1}`
- Mnemonic profile: mov:10, push:6, movss:6, call:4, test:3, pop:3, je:2, jmp:2, subss:2, mulss:2, jns:1, xor:1
- SSE/FPU mnemonics: addss, cvtps2pd, movsd, movss, mulss, subss
- Stack memory operands: 8
- Image immediates referenced: 0xdeb37d, 0xeb8258, 0xe80d22, 0xeb8258, 0xeb81fc, 0xeb8205, 0xdeabb1, 0x11337d8

## Supported behavioral claims
This body a 51-instruction body over 148 retained bytes with 0 observed direct callers. Mnemonic profile: mov:10, push:6, movss:6, call:4, test:3, pop:3, je:2, jmp:2. Branch census: {"calls_direct": 3, "calls_indirect": 1, "jumps_conditional": 3, "jumps_direct": 2, "returns": 1}. Resolved callees (sample): 0xb37d (FUN_00deb37d), 0xa0d22 (FUN_00e80d22), 0xabb1 (FUN_00deabb1). Direct callers (sample): none observed. SSE/FPU mnemonics: addss, cvtps2pd, movsd, movss, mulss, subss. These are static observations from the retained linear decode of 0xd81cd; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 51 instructions)
```asm
00eb81cd push ebp
00eb81ce mov ebp esp
00eb81d0 push ecx
00eb81d1 push ecx
00eb81d2 mov ecx dword ptr [ebp + 8]
00eb81d5 push esi
00eb81d6 mov ecx dword ptr [ecx]
00eb81d8 call 0xdeb37d
00eb81dd mov esi eax
00eb81df test esi esi
00eb81e1 je 0xeb8258
00eb81e3 mov ecx dword ptr [ebp + 0xc]
00eb81e6 call 0xe80d22
00eb81eb mov edx eax
00eb81ed test edx edx
00eb81ef je 0xeb8258
00eb81f1 mov ecx dword ptr [ebp + 0x10]
00eb81f4 test ecx ecx
00eb81f6 jns 0xeb81fc
00eb81f8 xor ecx ecx
00eb81fa jmp 0xeb8205
00eb81fc mov eax dword ptr [edx + 8]
00eb81ff dec eax
00eb8200 cmp ecx eax
00eb8202 cmovg ecx eax
00eb8205 mov eax dword ptr [edx + 0xc]
00eb8208 movss xmm0 dword ptr [eax + ecx*8]
00eb820d movss dword ptr [ebp - 4] xmm0
00eb8212 movss xmm0 dword ptr [eax + ecx*8 + 4]
00eb8218 mov ecx esi
00eb821a movss dword ptr [ebp - 8] xmm0
00eb821f call 0xdeabb1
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
