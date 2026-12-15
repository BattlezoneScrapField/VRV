# FUN_00f51dba (0x171dba)

- Ticket: T-414
- RVA: `0x171dba` / VA: `0xf51dba`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 396 bytes, decoded 396 bytes, 104 instructions
- Body SHA256: `e06e7395008cad425929d414be5233abe9d9d3c0096d353e45fabea3ab225eed`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-414-0x171dba.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x171dba.txt`

<!-- procedure-contracts: 0x171dba -->

## Observed static contract
- Direct callees observed: 0x222cc5 (FUN_01002cc5)
- Direct callers observed (1 total): 0x172062 (FUN_00f51f49)
- Branch census: `{"calls_direct": 1, "calls_indirect": 1, "jumps_conditional": 9, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: movss:19, mulss:14, subss:9, comiss:9, movaps:8, addss:8, push:6, mov:4, jbe:4, ja:3, pop:3, xor:2
- SSE/FPU mnemonics: addss, comiss, cvtps2pd, movsd, movss, mulss, subss
- Stack memory operands: 16
- Image immediates referenced: 0xf51e3b, 0xf51e3b, 0xf51e3b, 0xf51f41, 0xf51f3f, 0xf51f3f, 0x11fd090, 0xf51f3f

## Supported behavioral claims
This body a 104-instruction body over 396 retained bytes with 1 observed direct callers. Mnemonic profile: movss:19, mulss:14, subss:9, comiss:9, movaps:8, addss:8, push:6, mov:4, jbe:4, ja:3, pop:3, xor:2. Branch census: {"calls_direct": 1, "calls_indirect": 1, "jumps_conditional": 9, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x222cc5 (FUN_01002cc5). Direct callers (sample): 0x172062 (FUN_00f51f49). SSE/FPU mnemonics: addss, comiss, cvtps2pd, movsd, movss, mulss, subss. These are static observations from the retained linear decode of 0x171dba; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 104 instructions)
```asm
00f51dba push ebp
00f51dbb mov ebp esp
00f51dbd push ecx
00f51dbe push ecx
00f51dbf mov eax dword ptr [ebp + 8]
00f51dc2 movaps xmm1 xmm3
00f51dc5 movss xmm4 dword ptr [ebp + 0x10]
00f51dca push esi
00f51dcb mov esi dword ptr [ebp + 0xc]
00f51dce movss xmm6 dword ptr [eax + 0xc4]
00f51dd6 movss xmm5 dword ptr [eax + 0xc0]
00f51dde movss xmm2 dword ptr [eax + 0xc8]
00f51de6 movss xmm0 dword ptr [esi + 4]
00f51deb subss xmm0 xmm1
00f51def movss dword ptr [ebp - 8] xmm1
00f51df4 movss dword ptr [ebp - 4] xmm6
00f51df9 comiss xmm6 xmm0
00f51dfc jbe 0xf51e3b
00f51dfe movss xmm0 dword ptr [esi + 4]
00f51e03 addss xmm0 xmm1
00f51e07 comiss xmm0 xmm6
00f51e0a jbe 0xf51e3b
00f51e0c movaps xmm0 xmm5
00f51e0f movaps xmm1 xmm2
00f51e12 subss xmm0 dword ptr [esi]
00f51e16 subss xmm1 dword ptr [esi + 8]
00f51e1b mulss xmm0 xmm0
00f51e1f mulss xmm1 xmm1
00f51e23 addss xmm1 xmm0
00f51e27 movaps xmm0 xmm4
00f51e2a mulss xmm0 xmm4
00f51e2e comiss xmm0 xmm1
```

## Acceptance
The per-RVA result in [acceptance-t414.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t414.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-414` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
