# FUN_00ecfe52 (0xefe52)

- Ticket: T-543
- RVA: `0xefe52` / VA: `0xecfe52`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 67 bytes, decoded 67 bytes, 15 instructions
- Body SHA256: `aeeea0fb82c0e12b5127430b4f4b82176f8ac5a23bb58a53bad3bafa15d39f54`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-543-0xefe52.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xefe52.txt`

<!-- procedure-contracts: 0xefe52 -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (4 total): 0xef621 (FUN_00ecf612), 0xf13b3 (FUN_00ed1305), 0xf357d (FUN_00ed3426), 0x119665 (FUN_00ef95e1)
- Branch census: `{"jumps_conditional": 1, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: movaps:3, movss:3, andps:2, minss:1, subss:1, comiss:1, jbe:1, or:1, jmp:1, ret:1
- SSE/FPU mnemonics: comiss, minss, movss, subss
- Stack memory operands: 0
- Image immediates referenced: 0x11ff150, 0x11fd760, 0x11ff150, 0x11fd5c0, 0xecfe8c, 0xecfe91

## Supported behavioral claims
A 15-instruction body over 67 retained bytes with 4 observed direct callers. Mnemonic profile: movaps:3, movss:3, andps:2, minss:1, subss:1, comiss:1, jbe:1, or:1, jmp:1, ret:1. Branch census: {"jumps_conditional": 1, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0xef621 (FUN_00ecf612), 0xf13b3 (FUN_00ed1305), 0xf357d (FUN_00ed3426), 0x119665 (FUN_00ef95e1). SSE/FPU mnemonics: comiss, minss, movss, subss. These are static observations from the retained linear decode of 0xefe52; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 15 instructions)
```asm
00ecfe52 movaps xmm2 xmm1
00ecfe55 andps xmm2 xmmword ptr [0x11ff150]
00ecfe5c minss xmm2 dword ptr [0x11fd760]
00ecfe64 movaps xmm0 xmm2
00ecfe67 subss xmm0 dword ptr [ecx + 0x64]
00ecfe6c andps xmm0 xmmword ptr [0x11ff150]
00ecfe73 comiss xmm0 dword ptr [0x11fd5c0]
00ecfe7a jbe 0xecfe8c
00ecfe7c or dword ptr [ecx + 0x58] 0x20
00ecfe80 movss dword ptr [ecx + 0x60] xmm2
00ecfe85 movss dword ptr [ecx + 0x64] xmm2
00ecfe8a jmp 0xecfe91
00ecfe8c movss xmm2 dword ptr [ecx + 0x60]
00ecfe91 movaps xmm0 xmm2
00ecfe94 ret
```

## Acceptance
The per-RVA result in [acceptance-t543.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t543.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-543` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
