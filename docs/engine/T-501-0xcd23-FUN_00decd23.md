# FUN_00decd23 (0xcd23)

- Ticket: T-501
- RVA: `0xcd23` / VA: `0xdecd23`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 156 bytes, decoded 156 bytes, 32 instructions
- Body SHA256: `e4e961188f3b6f5c63f53c59d160f06dcdeb973edd77c0944a04e5d30153a1da`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-501-0xcd23.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xcd23.txt`

<!-- procedure-contracts: 0xcd23 -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (9 total): 0xa9509 (FUN_00e894c9), 0xac18e (FUN_00e8c123), 0xac2a5 (FUN_00e8c1f9), 0xc15d1 (FUN_00ea15a0), 0xdfcfe (FUN_00ebfccd), 0xe6c77 (FUN_00ec6bc0), 0xe928a (FUN_00ec91d0), 0xec08f (FUN_00ecc042)
- Branch census: `{"jumps_conditional": 1, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:5, shr:4, movss:3, and:2, movd:2, cvtdq2pd:2, addsd:2, cvtpd2ps:2, mulss:2, addss:2, push:1, test:1
- SSE/FPU mnemonics: addsd, addss, movss, mulss
- Stack memory operands: 0
- Image immediates referenced: 0xdecda3, 0x11ff0c0, 0x11ff0c0, 0xdecdb5, 0x11fd15c

## Supported behavioral claims
A 32-instruction body over 156 retained bytes with 9 observed direct callers. Mnemonic profile: mov:5, shr:4, movss:3, and:2, movd:2, cvtdq2pd:2, addsd:2, cvtpd2ps:2, mulss:2, addss:2, push:1, test:1. Branch census: {"jumps_conditional": 1, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0xa9509 (FUN_00e894c9), 0xac18e (FUN_00e8c123), 0xac2a5 (FUN_00e8c1f9), 0xc15d1 (FUN_00ea15a0), 0xdfcfe (FUN_00ebfccd), 0xe6c77 (FUN_00ec6bc0). SSE/FPU mnemonics: addsd, addss, movss, mulss. These are static observations from the retained linear decode of 0xcd23; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 32 instructions)
```asm
00decd23 push esi
00decd24 mov esi dword ptr [ecx + 0x14]
00decd27 test esi esi
00decd29 je 0xdecda3
00decd2b mov eax dword ptr [esi + 0x46c]
00decd31 mov edx dword ptr [esi + 0x478]
00decd37 shr eax 8
00decd3a and eax 3
00decd3d movd xmm0 eax
00decd41 cvtdq2pd xmm0 xmm0
00decd45 shr eax 0x1f
00decd48 addsd xmm0 qword ptr [eax*8 + 0x11ff0c0]
00decd51 cvtpd2ps xmm0 xmm0
00decd55 mulss xmm0 dword ptr [edx + 0x31a8]
00decd5d addss xmm0 dword ptr [edx + 0x31a4]
00decd65 movss dword ptr [ecx + 0xe8] xmm0
00decd6d mov eax dword ptr [esi + 0x46c]
00decd73 shr eax 8
00decd76 and eax 3
00decd79 movd xmm0 eax
00decd7d cvtdq2pd xmm0 xmm0
00decd81 shr eax 0x1f
00decd84 addsd xmm0 qword ptr [eax*8 + 0x11ff0c0]
00decd8d cvtpd2ps xmm0 xmm0
00decd91 mulss xmm0 dword ptr [edx + 0x31b0]
00decd99 addss xmm0 dword ptr [edx + 0x31ac]
00decda1 jmp 0xdecdb5
00decda3 movss xmm0 dword ptr [0x11fd15c]
00decdab mov dword ptr [ecx + 0xe8] 0x3dcccccd
00decdb5 movss dword ptr [ecx + 0xec] xmm0
00decdbd pop esi
00decdbe ret
```

## Acceptance
The per-RVA result in [acceptance-t501.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t501.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-501` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
