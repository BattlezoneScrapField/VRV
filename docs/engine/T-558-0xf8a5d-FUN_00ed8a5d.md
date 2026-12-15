# FUN_00ed8a5d (0xf8a5d)

- Ticket: T-558
- RVA: `0xf8a5d` / VA: `0xed8a5d`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 84 bytes, decoded 84 bytes, 19 instructions
- Body SHA256: `d649de1908d339373afe836d3b1288d51b3653a86ea2a2d1ee791bb9fae9e441`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-558-0xf8a5d.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xf8a5d.txt`

<!-- procedure-contracts: 0xf8a5d -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (3 total): 0x15258e (FUN_00f31e54), 0x16dab1 (FUN_00f4d992), 0x1f15b0 (FUN_00fd10e7)
- Branch census: `{"jumps_conditional": 1, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: movss:6, movaps:4, mulss:3, divss:2, comiss:1, jbe:1, jmp:1, ret:1
- SSE/FPU mnemonics: comiss, divss, movss, mulss
- Stack memory operands: 0
- Image immediates referenced: 0x11fd0a0, 0x11fd1cc, 0xed8a9b, 0x11fd27c, 0xed8aa6, 0x11fd7b0

## Supported behavioral claims
A 19-instruction body over 84 retained bytes with 3 observed direct callers. Mnemonic profile: movss:6, movaps:4, mulss:3, divss:2, comiss:1, jbe:1, jmp:1, ret:1. Branch census: {"jumps_conditional": 1, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0x15258e (FUN_00f31e54), 0x16dab1 (FUN_00f4d992), 0x1f15b0 (FUN_00fd10e7). SSE/FPU mnemonics: comiss, divss, movss, mulss. These are static observations from the retained linear decode of 0xf8a5d; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 19 instructions)
```asm
00ed8a5d movaps xmm3 xmm2
00ed8a60 movaps xmm4 xmm1
00ed8a63 comiss xmm4 dword ptr [0x11fd0a0]
00ed8a6a mulss xmm3 dword ptr [0x11fd1cc]
00ed8a72 movss dword ptr [ecx + 0x4c] xmm4
00ed8a77 mulss xmm3 xmm2
00ed8a7b mulss xmm3 xmm4
00ed8a7f movss dword ptr [ecx + 0x54] xmm3
00ed8a84 jbe 0xed8a9b
00ed8a86 movss xmm1 dword ptr [0x11fd27c]
00ed8a8e movaps xmm0 xmm1
00ed8a91 divss xmm0 xmm3
00ed8a95 divss xmm1 xmm4
00ed8a99 jmp 0xed8aa6
00ed8a9b movss xmm0 dword ptr [0x11fd7b0]
00ed8aa3 movaps xmm1 xmm0
00ed8aa6 movss dword ptr [ecx + 0x50] xmm1
00ed8aab movss dword ptr [ecx + 0x58] xmm0
00ed8ab0 ret
```

## Acceptance
The per-RVA result in [acceptance-t558.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t558.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-558` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
