# FUN_00dfdbe0 (0x1dbe0)

- Ticket: T-544
- RVA: `0x1dbe0` / VA: `0xdfdbe0`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 155 bytes, decoded 155 bytes, 41 instructions
- Body SHA256: `83aebb4fdf08e522a4a4f916d8d4de58207fe57800efd6a3847d35bae1621704`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-544-0x1dbe0.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1dbe0.txt`

<!-- procedure-contracts: 0x1dbe0 -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (3 total): 0x1653b1 (FUN_00f452c8), 0x22e5cb (FUN_0100e522), 0x25e03c (FUN_0103deea)
- Branch census: `{"calls_indirect": 2, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: movss:9, push:6, pop:5, mov:2, mulss:2, movsd:2, call:2, fstp:2, sub:1, movaps:1, cvtss2sd:1, ucomiss:1
- SSE/FPU mnemonics: addss, cvtps2pd, movsd, movss, mulss, ucomiss
- Stack memory operands: 8
- Image immediates referenced: 0x11fd1d4, 0x11337c4, 0x11fd824, 0xdfdc3b, 0x11fd1d4, 0x11fd0a8, 0x11337c4

## Supported behavioral claims
A 41-instruction body over 155 retained bytes with 3 observed direct callers. Mnemonic profile: movss:9, push:6, pop:5, mov:2, mulss:2, movsd:2, call:2, fstp:2, sub:1, movaps:1, cvtss2sd:1, ucomiss:1. Branch census: {"calls_indirect": 2, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0x1653b1 (FUN_00f452c8), 0x22e5cb (FUN_0100e522), 0x25e03c (FUN_0103deea). SSE/FPU mnemonics: addss, cvtps2pd, movsd, movss, mulss, ucomiss. These are static observations from the retained linear decode of 0x1dbe0; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 41 instructions)
```asm
00dfdbe0 push ebp
00dfdbe1 mov ebp esp
00dfdbe3 sub esp 0xc
00dfdbe6 movaps xmm0 xmm1
00dfdbe9 movss dword ptr [ebp - 0xc] xmm3
00dfdbee mulss xmm0 dword ptr [0x11fd1d4]
00dfdbf6 push esi
00dfdbf7 mov esi ecx
00dfdbf9 movss dword ptr [ebp - 4] xmm2
00dfdbfe push ecx
00dfdbff cvtss2sd xmm0 xmm0
00dfdc03 push ecx
00dfdc04 movss dword ptr [ebp - 8] xmm1
00dfdc09 movss dword ptr [esi + 0x1c8] xmm1
00dfdc11 movsd qword ptr [esp] xmm0
00dfdc16 call dword ptr [0x11337c4]
00dfdc1c movss xmm0 dword ptr [ebp - 4]
00dfdc21 ucomiss xmm0 dword ptr [0x11fd824]
00dfdc28 pop ecx
00dfdc29 pop ecx
00dfdc2a fstp dword ptr [esi + 0x1cc]
00dfdc30 lahf
00dfdc31 test ah 0x44
00dfdc34 jp 0xdfdc3b
00dfdc36 movss xmm0 dword ptr [ebp - 8]
00dfdc3b movss dword ptr [esi + 0x1d0] xmm0
00dfdc43 mulss xmm0 dword ptr [0x11fd1d4]
00dfdc4b push ecx
00dfdc4c push ecx
00dfdc4d addss xmm0 dword ptr [0x11fd0a8]
00dfdc55 cvtps2pd xmm0 xmm0
00dfdc58 movsd qword ptr [esp] xmm0
```

## Acceptance
The per-RVA result in [acceptance-t544.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t544.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-544` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
