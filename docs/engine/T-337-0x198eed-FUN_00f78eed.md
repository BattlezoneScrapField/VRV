# FUN_00f78eed (0x198eed)

- Ticket: T-337
- RVA: `0x198eed` / VA: `0xf78eed`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 533 bytes, decoded 533 bytes, 130 instructions
- Body SHA256: `392ca134db483b037dc620b63f83f811bf95fe82e4fa2127b2e01f99d694f480`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-337-0x198eed.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x198eed.txt`

<!-- procedure-contracts: 0x198eed -->

## Observed static contract
- Direct callees observed: 0x22783 (FUN_00e02783), 0x320679 (FUN_01100679), 0x280574 (FUN_01060574), 0x280574 (FUN_01060574), 0x280574 (FUN_01060574), 0x280574 (FUN_01060574)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 6, "returns": 1}`
- Mnemonic profile: mov:31, movss:20, movd:11, cvtdq2ps:11, push:8, call:6, movsd:6, lea:5, movaps:4, pop:4, sub:3, subss:3
- SSE/FPU mnemonics: addsd, cvtdq2ps, cvtps2pd, movsd, movss, mulss, subsd, subss
- Stack memory operands: 34
- Image immediates referenced: 0xe02783, 0x1246530, 0x1246538, 0x1246530, 0x1246538, 0x1100679, 0x1060574, 0x1060574

## Supported behavioral claims
This body a 130-instruction body over 533 retained bytes with 0 observed direct callers. Mnemonic profile: mov:31, movss:20, movd:11, cvtdq2ps:11, push:8, call:6, movsd:6, lea:5. Branch census: {"calls_direct": 6, "returns": 1}. Resolved callees (sample): 0x22783 (FUN_00e02783), 0x320679 (FUN_01100679), 0x280574 (FUN_01060574), 0x280574 (FUN_01060574), 0x280574 (FUN_01060574), 0x280574 (FUN_01060574). Direct callers (sample): none observed. SSE/FPU mnemonics: addsd, cvtdq2ps, cvtps2pd, movsd, movss, mulss, subsd, subss. These are static observations from the retained linear decode of 0x198eed; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 130 instructions)
```asm
00f78eed push ebp
00f78eee mov ebp esp
00f78ef0 and esp 0xfffffff8
00f78ef3 sub esp 0x34
00f78ef6 mov eax dword ptr [ebp + 0x10]
00f78ef9 movss xmm4 dword ptr [0x126ed50]
00f78f01 shr eax 0x18
00f78f04 movaps xmm1 xmm4
00f78f07 shr al 1
00f78f09 mov byte ptr [ebp + 0x13] al
00f78f0c mov eax dword ptr [ebp + 8]
00f78f0f push ebx
00f78f10 push esi
00f78f11 push edi
00f78f12 movss xmm0 dword ptr [eax]
00f78f16 subss xmm0 dword ptr [0x1605dd4]
00f78f1e movss xmm2 dword ptr [eax + 4]
00f78f23 movss xmm3 dword ptr [eax + 8]
00f78f28 lea eax [esp + 0x34]
00f78f2c subss xmm2 dword ptr [0x1605dd8]
00f78f34 subss xmm3 dword ptr [0x1605ddc]
00f78f3c mulss xmm1 xmm0
00f78f40 movaps xmm0 xmm4
00f78f43 push eax
00f78f44 lea eax [esp + 0x2c]
00f78f48 mulss xmm0 xmm2
00f78f4c push eax
00f78f4d mulss xmm4 xmm3
00f78f51 movss dword ptr [esp + 0x3c] xmm1
00f78f57 movss dword ptr [esp + 0x40] xmm0
00f78f5d movss dword ptr [esp + 0x44] xmm4
00f78f63 call 0xe02783
```

## Acceptance
The per-RVA result in [acceptance-t337.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t337.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-337` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
