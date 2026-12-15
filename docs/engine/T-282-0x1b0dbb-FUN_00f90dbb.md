# FUN_00f90dbb (0x1b0dbb)

- Ticket: T-282
- RVA: `0x1b0dbb` / VA: `0xf90dbb`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 253 bytes, decoded 253 bytes, 61 instructions
- Body SHA256: `75e014a6ce6c1e2d43095c53aa3f54b99c346ca779fd7235bad34e88405aad0c`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-282-0x1b0dbb.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1b0dbb.txt`

<!-- procedure-contracts: 0x1b0dbb -->

## Observed static contract
- Direct callees observed: 0x314806 (FUN_010f4806), 0x314830 (FUN_010f4830), 0x280429 (FUN_01060429), 0x2803bc (FUN_010603bc), 0x72e4c (__security_check_cookie)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 5, "jumps_conditional": 3, "returns": 1}`
- Mnemonic profile: movss:18, mov:9, movaps:8, call:5, push:4, xor:2, movd:2, cvtdq2ps:2, comiss:2, jbe:2, and:1, sub:1
- SSE/FPU mnemonics: comiss, cvtdq2ps, movss
- Stack memory operands: 18
- Image immediates referenced: 0x123c034, 0xf90ea9, 0x10f4806, 0x10f4830, 0x1256ca8, 0x1256cac, 0xf90e38, 0xf90e52

## Supported behavioral claims
This body a 61-instruction body over 253 retained bytes with 0 observed direct callers. Mnemonic profile: movss:18, mov:9, movaps:8, call:5, push:4, xor:2, movd:2, cvtdq2ps:2. Branch census: {"calls_direct": 5, "jumps_conditional": 3, "returns": 1}. Resolved callees (sample): 0x314806 (FUN_010f4806), 0x314830 (FUN_010f4830), 0x280429 (FUN_01060429), 0x2803bc (FUN_010603bc), 0x72e4c (__security_check_cookie). Direct callers (sample): none observed. SSE/FPU mnemonics: comiss, cvtdq2ps, movss. These are static observations from the retained linear decode of 0x1b0dbb; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 61 instructions)
```asm
00f90dbb push ebp
00f90dbc mov ebp esp
00f90dbe and esp 0xfffffff8
00f90dc1 sub esp 0x18
00f90dc4 mov eax dword ptr [0x123c034]
00f90dc9 xor eax esp
00f90dcb mov dword ptr [esp + 0x14] eax
00f90dcf cmp byte ptr [0x1290e15] 0
00f90dd6 je 0xf90ea9
00f90ddc call 0x10f4806
00f90de1 mov ecx eax
00f90de3 call 0x10f4830
00f90de8 movss xmm4 dword ptr [0x1256ca8]
00f90df0 movss xmm1 dword ptr [0x1256cac]
00f90df8 movd xmm2 ecx
00f90dfc movd xmm3 eax
00f90e00 cvtdq2ps xmm3 xmm3
00f90e03 cvtdq2ps xmm2 xmm2
00f90e06 comiss xmm4 xmm3
00f90e09 movss dword ptr [esp + 0x10] xmm4
00f90e0f movss dword ptr [esp + 0xc] xmm1
00f90e15 movss dword ptr [esp + 8] xmm3
00f90e1b movss dword ptr [esp + 4] xmm2
00f90e21 jbe 0xf90e38
00f90e23 movaps xmm0 xmm4
00f90e26 movaps xmm4 xmm3
00f90e29 movaps xmm3 xmm0
00f90e2c movss dword ptr [esp + 0x10] xmm4
00f90e32 movss dword ptr [esp + 8] xmm3
00f90e38 comiss xmm1 xmm2
00f90e3b jbe 0xf90e52
00f90e3d movaps xmm0 xmm1
```

## Acceptance
The per-RVA result in [acceptance-t282.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t282.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-282` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
