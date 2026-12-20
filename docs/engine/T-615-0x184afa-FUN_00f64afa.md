# FUN_00f64afa (0x184afa)

- Ticket: T-615
- RVA: `0x184afa` / VA: `0xf64afa`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 385 bytes, decoded 385 bytes, 85 instructions
- Body SHA256: `3aba00d90b7bb23d78c46da72bb8e674b69a6387fb97c3479ea68d605a84cf6d`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-615-0x184afa.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x184afa.txt`

<!-- procedure-contracts: 0x184afa -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (1 total): 0x185c3f (FUN_00f65b5e)
- Branch census: `{"calls_indirect": 2, "jumps_conditional": 7, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: movss:18, mulss:12, addss:8, push:7, comiss:6, ja:6, and:6, pop:5, mov:3, cvtps2pd:2, movsd:2, call:2
- SSE/FPU mnemonics: addss, comiss, cvtps2pd, movsd, movss, mulss
- Stack memory operands: 6
- Image immediates referenced: 0x11337dc, 0x11fd14c, 0xf64c76, 0x11337dc, 0x11fd14c, 0xf64c76, 0xf64c76, 0x11fd1a0

## Supported behavioral claims
A 85-instruction body over 385 retained bytes with 1 observed direct caller. Mnemonic profile: movss:18, mulss:12, addss:8, push:7, comiss:6, ja:6, and:6, pop:5, mov:3, cvtps2pd:2, movsd:2, call:2. Branch census: {"calls_indirect": 2, "jumps_conditional": 7, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0x185c3f (FUN_00f65b5e). SSE/FPU mnemonics: addss, comiss, cvtps2pd, movsd, movss, mulss. These are static observations from the retained linear decode of 0x184afa; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 85 instructions)
```asm
00f64afa push ebp
00f64afb mov ebp esp
00f64afd push ecx
00f64afe push esi
00f64aff mov esi ecx
00f64b01 push ecx
00f64b02 push ecx
00f64b03 movss xmm0 dword ptr [esi + 0x71c]
00f64b0b cvtps2pd xmm0 xmm0
00f64b0e movsd qword ptr [esp] xmm0
00f64b13 call dword ptr [0x11337dc]
00f64b19 fstp dword ptr [ebp - 4]
00f64b1c movss xmm0 dword ptr [ebp - 4]
00f64b21 comiss xmm0 dword ptr [0x11fd14c]
00f64b28 pop ecx
00f64b29 pop ecx
00f64b2a ja 0xf64c76
00f64b30 movss xmm0 dword ptr [esi + 0x718]
00f64b38 cvtps2pd xmm0 xmm0
00f64b3b push ecx
00f64b3c push ecx
00f64b3d movsd qword ptr [esp] xmm0
00f64b42 call dword ptr [0x11337dc]
00f64b48 movss xmm3 dword ptr [0x11fd14c]
00f64b50 fstp dword ptr [ebp - 4]
00f64b53 movss xmm0 dword ptr [ebp - 4]
00f64b58 comiss xmm0 xmm3
00f64b5b pop ecx
00f64b5c pop ecx
00f64b5d ja 0xf64c76
00f64b63 cmp byte ptr [esi + 0x654] 0
00f64b6a jne 0xf64c76
```

## Acceptance
The per-RVA result in [acceptance-t615.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t615.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-615` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
