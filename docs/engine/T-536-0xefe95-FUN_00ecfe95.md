# FUN_00ecfe95 (0xefe95)

- Ticket: T-536
- RVA: `0xefe95` / VA: `0xecfe95`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 230 bytes, decoded 230 bytes, 64 instructions
- Body SHA256: `fd6e14813f4197200d05be977b272fe7bdf174b9b5a369f5c0c45857fb41437a`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-536-0xefe95.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xefe95.txt`

<!-- procedure-contracts: 0xefe95 -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (3 total): 0xf13b8 (FUN_00ed1305), 0xf358c (FUN_00ed3426), 0x11966a (FUN_00ef95e1)
- Branch census: `{"calls_indirect": 2, "jumps_conditional": 3, "returns": 1}`
- Mnemonic profile: push:9, movss:9, mov:7, pop:7, subss:3, comiss:3, jbe:3, maxss:2, minss:2, movaps:2, or:2, cvtps2pd:2
- SSE/FPU mnemonics: addss, comiss, cvtps2pd, divss, maxss, minss, movsd, movss, subss
- Stack memory operands: 9
- Image immediates referenced: 0x11fd824, 0x11fd27c, 0x11ff150, 0x11fd0ec, 0xecff6e, 0x11337dc, 0x11fd15c, 0xecff6e

## Supported behavioral claims
A 64-instruction body over 230 retained bytes with 3 observed direct callers. Mnemonic profile: push:9, movss:9, mov:7, pop:7, subss:3, comiss:3, jbe:3, maxss:2, minss:2, movaps:2, or:2, cvtps2pd:2. Branch census: {"calls_indirect": 2, "jumps_conditional": 3, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0xf13b8 (FUN_00ed1305), 0xf358c (FUN_00ed3426), 0x11966a (FUN_00ef95e1). SSE/FPU mnemonics: addss, comiss, cvtps2pd, divss, maxss, minss, movsd, movss, subss. These are static observations from the retained linear decode of 0xefe95; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 64 instructions)
```asm
00ecfe95 push ebx
00ecfe96 mov ebx esp
00ecfe98 push ecx
00ecfe99 push ecx
00ecfe9a and esp 0xfffffff8
00ecfe9d add esp 4
00ecfea0 push ebp
00ecfea1 mov ebp dword ptr [ebx + 4]
00ecfea4 mov dword ptr [esp + 4] ebp
00ecfea8 mov ebp esp
00ecfeaa maxss xmm1 dword ptr [0x11fd824]
00ecfeb2 movss xmm2 dword ptr [0x11fd27c]
00ecfeba sub esp 0xc
00ecfebd minss xmm1 xmm2
00ecfec1 push esi
00ecfec2 mov esi ecx
00ecfec4 movaps xmm0 xmm1
00ecfec7 subss xmm0 dword ptr [esi + 0x68]
00ecfecc andps xmm0 xmmword ptr [0x11ff150]
00ecfed3 comiss xmm0 dword ptr [0x11fd0ec]
00ecfeda jbe 0xecff6e
00ecfee0 or dword ptr [esi + 0x58] 0x80
00ecfee7 movaps xmm0 xmm2
00ecfeea subss xmm0 xmm1
00ecfeee movss dword ptr [esi + 0x68] xmm1
00ecfef3 push ecx
00ecfef4 push ecx
00ecfef5 cvtps2pd xmm0 xmm0
00ecfef8 movsd qword ptr [esp] xmm0
00ecfefd call dword ptr [0x11337dc]
00ecff03 fstp dword ptr [ebp - 4]
00ecff06 movss xmm1 dword ptr [ebp - 4]
```

## Acceptance
The per-RVA result in [acceptance-t536.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t536.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-536` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
