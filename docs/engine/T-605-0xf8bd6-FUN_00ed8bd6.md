# FUN_00ed8bd6 (0xf8bd6)

- Ticket: T-605
- RVA: `0xf8bd6` / VA: `0xed8bd6`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 116 bytes, decoded 116 bytes, 35 instructions
- Body SHA256: `801b6f04a1126f7b5c141132e7cfcdcbde3daeb8a721ccf17b557726460ed08b`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-605-0xf8bd6.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xf8bd6.txt`

<!-- procedure-contracts: 0xf8bd6 -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (30 total): 0x10af0 (FUN_00df0aca), 0x1d322 (FUN_00dfd2d8), 0xf74a9 (FUN_00ed745c), 0xf87d7 (FUN_00ed86bc), 0x13e56d (FUN_00f1e46d), 0x13e7c5 (FUN_00f1e46d), 0x13ee07 (FUN_00f1e46d), 0x13eefb (FUN_00f1e46d)
- Branch census: `{"calls_indirect": 1, "jumps_conditional": 1, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: movss:8, push:5, mulss:3, pop:3, mov:2, addss:2, cvtps2pd:1, movsd:1, call:1, fstp:1, ucomiss:1, lahf:1
- SSE/FPU mnemonics: addss, cvtps2pd, divss, movsd, movss, mulss, ucomiss
- Stack memory operands: 3
- Image immediates referenced: 0x11337d8, 0x11fd04c, 0xed8c36, 0x11fd7b0, 0xed8c42, 0x11fd27c

## Supported behavioral claims
A 35-instruction body over 116 retained bytes with 30 observed direct callers. Mnemonic profile: movss:8, push:5, mulss:3, pop:3, mov:2, addss:2, cvtps2pd:1, movsd:1, call:1, fstp:1, ucomiss:1, lahf:1. Branch census: {"calls_indirect": 1, "jumps_conditional": 1, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0x10af0 (FUN_00df0aca), 0x1d322 (FUN_00dfd2d8), 0xf74a9 (FUN_00ed745c), 0xf87d7 (FUN_00ed86bc), 0x13e56d (FUN_00f1e46d), 0x13e7c5 (FUN_00f1e46d). SSE/FPU mnemonics: addss, cvtps2pd, divss, movsd, movss, mulss, ucomiss. These are static observations from the retained linear decode of 0xf8bd6; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 35 instructions)
```asm
00ed8bd6 push ebp
00ed8bd7 mov ebp esp
00ed8bd9 push ecx
00ed8bda push esi
00ed8bdb mov esi ecx
00ed8bdd push ecx
00ed8bde push ecx
00ed8bdf movss xmm1 dword ptr [esi + 0x14]
00ed8be4 movss xmm2 dword ptr [esi + 0x10]
00ed8be9 movss xmm0 dword ptr [esi + 0x18]
00ed8bee mulss xmm2 xmm2
00ed8bf2 mulss xmm1 xmm1
00ed8bf6 mulss xmm0 xmm0
00ed8bfa addss xmm2 xmm1
00ed8bfe addss xmm2 xmm0
00ed8c02 cvtps2pd xmm0 xmm2
00ed8c05 movsd qword ptr [esp] xmm0
00ed8c0a call dword ptr [0x11337d8]
00ed8c10 fstp dword ptr [ebp - 4]
00ed8c13 movss xmm1 dword ptr [ebp - 4]
00ed8c18 ucomiss xmm1 dword ptr [0x11fd04c]
00ed8c1f pop ecx
00ed8c20 pop ecx
00ed8c21 movss dword ptr [esi + 0x5c] xmm1
00ed8c26 lahf
00ed8c27 test ah 0x44
00ed8c2a jp 0xed8c36
00ed8c2c movss xmm0 dword ptr [0x11fd7b0]
00ed8c34 jmp 0xed8c42
00ed8c36 movss xmm0 dword ptr [0x11fd27c]
00ed8c3e divss xmm0 xmm1
00ed8c42 movss dword ptr [esi + 0x60] xmm0
```

## Acceptance
The per-RVA result in [acceptance-t605.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t605.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-605` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
