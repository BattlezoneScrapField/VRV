# FUN_010fcde2 (0x31cde2)

- Ticket: T-587
- RVA: `0x31cde2` / VA: `0x10fcde2`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 138 bytes, decoded 138 bytes, 34 instructions
- Body SHA256: `9694b15c50225b987888176daca5fc2822a4a74c6b9cf1068dad065418ca6fb2`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-587-0x31cde2.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x31cde2.txt`

<!-- procedure-contracts: 0x31cde2 -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (2 total): 0x31eb2d (FUN_010fea33), 0x31f07b (FUN_010fea33)
- Branch census: `{"jumps_conditional": 1, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: xorps:6, cvtsi2ss:6, movss:5, mulss:4, mov:3, divss:2, push:1, test:1, je:1, movaps:1, jmp:1, xor:1
- SSE/FPU mnemonics: divss, movss, mulss
- Stack memory operands: 4
- Image immediates referenced: 0x10fce66, 0x11fd27c, 0x10fce68

## Supported behavioral claims
A 34-instruction body over 138 retained bytes with 2 observed direct callers. Mnemonic profile: xorps:6, cvtsi2ss:6, movss:5, mulss:4, mov:3, divss:2, push:1, test:1, je:1, movaps:1, jmp:1, xor:1. Branch census: {"jumps_conditional": 1, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0x31eb2d (FUN_010fea33), 0x31f07b (FUN_010fea33). SSE/FPU mnemonics: divss, movss, mulss. These are static observations from the retained linear decode of 0x31cde2; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 34 instructions)
```asm
010fcde2 push ebp
010fcde3 mov ebp esp
010fcde5 mov eax dword ptr [ecx + 0x190]
010fcdeb test eax eax
010fcded je 0x10fce66
010fcdef movss xmm1 dword ptr [0x11fd27c]
010fcdf7 xorps xmm0 xmm0
010fcdfa cvtsi2ss xmm0 dword ptr [eax + 0x64]
010fcdff movaps xmm2 xmm1
010fce02 divss xmm2 xmm0
010fce06 xorps xmm0 xmm0
010fce09 cvtsi2ss xmm0 dword ptr [eax + 0x60]
010fce0e mov al 1
010fce10 divss xmm1 xmm0
010fce14 xorps xmm0 xmm0
010fce17 cvtsi2ss xmm0 dword ptr [ebp + 8]
010fce1c mulss xmm0 xmm1
010fce20 movss dword ptr [ecx + 0x194] xmm0
010fce28 xorps xmm0 xmm0
010fce2b cvtsi2ss xmm0 dword ptr [ebp + 0xc]
010fce30 mulss xmm0 xmm2
010fce34 movss dword ptr [ecx + 0x198] xmm0
010fce3c xorps xmm0 xmm0
010fce3f cvtsi2ss xmm0 dword ptr [ebp + 0x10]
010fce44 mulss xmm0 xmm1
010fce48 movss dword ptr [ecx + 0x19c] xmm0
010fce50 xorps xmm0 xmm0
010fce53 cvtsi2ss xmm0 dword ptr [ebp + 0x14]
010fce58 mulss xmm0 xmm2
010fce5c movss dword ptr [ecx + 0x1a0] xmm0
010fce64 jmp 0x10fce68
010fce66 xor al al
```

## Acceptance
The per-RVA result in [acceptance-t587.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t587.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-587` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
