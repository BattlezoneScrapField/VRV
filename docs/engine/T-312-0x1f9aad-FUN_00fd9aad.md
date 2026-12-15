# FUN_00fd9aad (0x1f9aad)

- Ticket: T-312
- RVA: `0x1f9aad` / VA: `0xfd9aad`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 899 bytes, decoded 899 bytes, 204 instructions
- Body SHA256: `beada07b662a7dd7d92854b224bc61031e733b2ea3a6c79a032aa60b812e0ec6`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-312-0x1f9aad.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1f9aad.txt`

<!-- procedure-contracts: 0x1f9aad -->

## Observed static contract
- Direct callees observed: 0x74530 (__alloca_probe), 0x141d23 (FUN_00f21d23), 0x21ea97 (FUN_00ffea97), 0xa614c (FUN_00e8614c), 0xabb1 (FUN_00deabb1), 0x271d6b (FUN_01051d6b), 0xa611e (FUN_00e8611e), 0x72e4c (__security_check_cookie)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 8, "jumps_conditional": 19, "jumps_direct": 4, "returns": 1}`
- Mnemonic profile: mulss:30, mov:28, movss:24, addss:13, push:10, lea:10, test:10, movaps:9, call:8, jne:8, xor:7, je:6
- SSE/FPU mnemonics: addss, comiss, divss, movss, mulss, subss
- Stack memory operands: 57
- Image immediates referenced: 0xe54530, 0x123c034, 0xf21d23, 0xffea97, 0x11fd1d4, 0xe8614c, 0xfd9dfd, 0xfd9dfd

## Supported behavioral claims
This body a 204-instruction body over 899 retained bytes with 0 observed direct callers. Mnemonic profile: mulss:30, mov:28, movss:24, addss:13, push:10, lea:10, test:10, movaps:9. Branch census: {"calls_direct": 8, "jumps_conditional": 19, "jumps_direct": 4, "returns": 1}. Resolved callees (sample): 0x74530 (__alloca_probe), 0x141d23 (FUN_00f21d23), 0x21ea97 (FUN_00ffea97), 0xa614c (FUN_00e8614c), 0xabb1 (FUN_00deabb1), 0x271d6b (FUN_01051d6b). Direct callers (sample): none observed. SSE/FPU mnemonics: addss, comiss, divss, movss, mulss, subss. These are static observations from the retained linear decode of 0x1f9aad; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 204 instructions)
```asm
00fd9aad push ebp
00fd9aae mov ebp esp
00fd9ab0 and esp 0xfffffff0
00fd9ab3 mov eax 0x40d8
00fd9ab8 call 0xe54530
00fd9abd mov eax dword ptr [0x123c034]
00fd9ac2 xor eax esp
00fd9ac4 mov dword ptr [esp + 0x40d4] eax
00fd9acb push esi
00fd9acc push edi
00fd9acd mov edi ecx
00fd9acf lea eax [esp + 0x90]
00fd9ad6 push eax
00fd9ad7 mov ecx dword ptr [edi + 0x430]
00fd9add mov esi dword ptr [edi + 0x4a0]
00fd9ae3 call 0xf21d23
00fd9ae8 lea edx [esp + 0x90]
00fd9aef lea ecx [esp + 0x40]
00fd9af3 call 0xffea97
00fd9af8 movss xmm4 dword ptr [esi + 0x730]
00fd9b00 lea ecx [esp + 0xd0]
00fd9b07 movss xmm2 dword ptr [esp + 0xb8]
00fd9b10 movaps xmm0 xmm4
00fd9b13 movss xmm1 dword ptr [esp + 0xb0]
00fd9b1c movaps xmm3 xmm4
00fd9b1f mulss xmm0 xmm4
00fd9b23 xor eax eax
00fd9b25 mov dword ptr [esp + 0x1c] eax
00fd9b29 mulss xmm2 xmm4
00fd9b2d mov dword ptr [esp + 0x40d0] eax
00fd9b34 movss dword ptr [esp + 0x30] xmm0
00fd9b3a xorps xmm0 xmm0
```

## Acceptance
The per-RVA result in [acceptance-t312.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t312.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-312` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
