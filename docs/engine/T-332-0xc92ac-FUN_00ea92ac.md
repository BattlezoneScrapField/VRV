# FUN_00ea92ac (0xc92ac)

- Ticket: T-332
- RVA: `0xc92ac` / VA: `0xea92ac`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 297 bytes, decoded 297 bytes, 58 instructions
- Body SHA256: `92468beefb80feacc7c703e70d8207f31f09841eb029a13ba532fde0f1dd5edc`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-332-0xc92ac.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xc92ac.txt`

<!-- procedure-contracts: 0xc92ac -->

## Observed static contract
- Direct callees observed: 0x739f5 (__EH_prolog3), 0xe6bc0 (FUN_00ec6bc0), 0xabb1 (FUN_00deabb1), 0xc90dc (FUN_00ea90dc), 0xe7a4c (FUN_00ec7a4c), 0x739be (__EH_epilog3)
- Direct callers observed (1 total): 0xc9582 (unnamed)
- Branch census: `{"calls_direct": 6, "jumps_conditional": 1, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:26, movss:8, call:6, mulss:4, push:3, and:3, cmp:1, je:1, divss:1, jmp:1, addss:1, cvttss2si:1
- SSE/FPU mnemonics: addss, cvttss2si, divss, movss, mulss
- Stack memory operands: 3
- Image immediates referenced: 0x111e1fa, 0xe539f5, 0xec6bc0, 0x118a884, 0xea9331, 0x11fd100, 0xea9341, 0x11fd100

## Supported behavioral claims
This body a 58-instruction body over 297 retained bytes with 1 observed direct callers. Mnemonic profile: mov:26, movss:8, call:6, mulss:4, push:3, and:3, cmp:1, je:1. Branch census: {"calls_direct": 6, "jumps_conditional": 1, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x739f5 (__EH_prolog3), 0xe6bc0 (FUN_00ec6bc0), 0xabb1 (FUN_00deabb1), 0xc90dc (FUN_00ea90dc), 0xe7a4c (FUN_00ec7a4c), 0x739be (__EH_epilog3). Direct callers (sample): 0xc9582 (unnamed). SSE/FPU mnemonics: addss, cvttss2si, divss, movss, mulss. These are static observations from the retained linear decode of 0xc92ac; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 58 instructions)
```asm
00ea92ac push 4
00ea92ae mov eax 0x111e1fa
00ea92b3 call 0xe539f5
00ea92b8 mov esi ecx
00ea92ba mov dword ptr [ebp - 0x10] esi
00ea92bd mov ebx dword ptr [ebp + 8]
00ea92c0 push 0
00ea92c2 push ebx
00ea92c3 call 0xec6bc0
00ea92c8 and dword ptr [ebp - 4] 0
00ea92cc mov dword ptr [esi] 0x118a884
00ea92d2 mov edi dword ptr [ebx + 0x478]
00ea92d8 movss xmm2 dword ptr [edi + 0x451c]
00ea92e0 movss dword ptr [esi + 0x158] xmm2
00ea92e8 movss xmm1 dword ptr [edi + 0x4520]
00ea92f0 and dword ptr [esi + 0x160] 0
00ea92f7 and dword ptr [esi + 0x164] 0
00ea92fe movss dword ptr [esi + 0x15c] xmm1
00ea9306 cmp byte ptr [edi + 0x4524] 0
00ea930d je 0xea9331
00ea930f movss xmm0 dword ptr [edi + 0x4514]
00ea9317 mulss xmm0 dword ptr [0x11fd100]
00ea931f divss xmm0 xmm2
00ea9323 mulss xmm0 xmm1
00ea9327 movss dword ptr [esi + 0x15c] xmm0
00ea932f jmp 0xea9341
00ea9331 mulss xmm1 dword ptr [0x11fd100]
00ea9339 movss dword ptr [esi + 0x15c] xmm1
00ea9341 mov ecx ebx
00ea9343 mov dword ptr [esi + 0x11c] 1
00ea934d call 0xdeabb1
00ea9352 mov ecx dword ptr [eax + 0x30]
```

## Acceptance
The per-RVA result in [acceptance-t332.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t332.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-332` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
