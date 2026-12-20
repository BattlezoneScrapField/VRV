# BuildObject (0xd9aae)

- Ticket: T-605
- RVA: `0xd9aae` / VA: `0xeb9aae`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 536 bytes, decoded 536 bytes, 135 instructions
- Body SHA256: `ed83c7a51c76cc977c0d23a793fe87050fa4be2d71b26973e51c9f9a34b02ae3`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-605-0xd9aae.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd9aae.txt`

<!-- procedure-contracts: 0xd9aae -->

## Observed static contract
- Direct callees observed: 0xcc6b (FUN_00decc6b), 0x222262 (FUN_01002262), 0x217b9b (FUN_00ff7b9b), 0x15cc6c (FUN_00f3cc6c), 0x271b54 (FUN_01051b54), 0xa30ea (FUN_00e830ea), 0xda8b0 (SetBestGroup)
- Direct callers observed (1 total): 0xd4892 (BuildEmptyCraftNear)
- Branch census: `{"calls_direct": 7, "calls_indirect": 3, "jumps_conditional": 10, "returns": 1}`
- Mnemonic profile: movss:36, push:17, pop:13, call:10, mov:8, movsd:7, cvtps2pd:6, comiss:5, jbe:5, je:4, fstp:3, test:3
- SSE/FPU mnemonics: addss, comiss, cvtps2pd, movsd, movss, mulss, subss
- Stack memory operands: 43
- Image immediates referenced: 0x11337dc, 0x11fd27c, 0xeb9c3b, 0x11337dc, 0x11fd27c, 0xeb9c3b, 0x11337dc, 0x11fd27c

## Supported behavioral claims
A 135-instruction body over 536 retained bytes with 1 observed direct caller. Mnemonic profile: movss:36, push:17, pop:13, call:10, mov:8, movsd:7, cvtps2pd:6, comiss:5, jbe:5, je:4, fstp:3, test:3. Branch census: {"calls_direct": 7, "calls_indirect": 3, "jumps_conditional": 10, "returns": 1}. Resolved callees (sample): 0xcc6b (FUN_00decc6b), 0x222262 (FUN_01002262), 0x217b9b (FUN_00ff7b9b), 0x15cc6c (FUN_00f3cc6c), 0x271b54 (FUN_01051b54), 0xa30ea (FUN_00e830ea). Direct callers (sample): 0xd4892 (BuildEmptyCraftNear). SSE/FPU mnemonics: addss, comiss, cvtps2pd, movsd, movss, mulss, subss. These are static observations from the retained linear decode of 0xd9aae; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 135 instructions)
```asm
00eb9aae push ebp
00eb9aaf mov ebp esp
00eb9ab1 and esp 0xfffffff8
00eb9ab4 sub esp 0x20
00eb9ab7 push esi
00eb9ab8 push edi
00eb9ab9 mov edi dword ptr [ebp + 0x10]
00eb9abc xor esi esi
00eb9abe push ecx
00eb9abf push ecx
00eb9ac0 movss xmm0 dword ptr [edi + 4]
00eb9ac5 movss xmm1 dword ptr [edi]
00eb9ac9 movss xmm2 dword ptr [edi + 8]
00eb9ace movss dword ptr [esp + 0x14] xmm0
00eb9ad4 movss dword ptr [esp + 0x28] xmm0
00eb9ada movss dword ptr [esp + 0x10] xmm0
00eb9ae0 cvtps2pd xmm0 xmm1
00eb9ae3 movss dword ptr [esp + 0x20] xmm1
00eb9ae9 movss dword ptr [esp + 0x24] xmm1
00eb9aef movss dword ptr [esp + 0x1c] xmm2
00eb9af5 movss dword ptr [esp + 0x2c] xmm2
00eb9afb movsd qword ptr [esp] xmm0
00eb9b00 call dword ptr [0x11337dc]
00eb9b06 movss xmm0 dword ptr [0x11fd27c]
00eb9b0e fstp dword ptr [esp + 0x18]
00eb9b12 comiss xmm0 dword ptr [esp + 0x18]
00eb9b17 pop ecx
00eb9b18 pop ecx
00eb9b19 jbe 0xeb9c3b
00eb9b1f movss xmm0 dword ptr [edi + 4]
00eb9b24 movss xmm1 dword ptr [esp + 0xc]
00eb9b2a cvtps2pd xmm0 xmm0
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
