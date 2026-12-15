# FUN_00ed86bc (0xf86bc)

- Ticket: T-274
- RVA: `0xf86bc` / VA: `0xed86bc`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 434 bytes, decoded 434 bytes, 105 instructions
- Body SHA256: `cdc7c062f8a0540ceebd01dfc2e76c2261afabcec339d18e85167091c5068593`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-274-0xf86bc.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xf86bc.txt`

<!-- procedure-contracts: 0xf86bc -->

## Observed static contract
- Direct callees observed: 0x21e55e (FUN_00ffe55e), 0x336630 (FUN_01116630), 0xf8bd6 (FUN_00ed8bd6), 0xf8906 (FUN_00ed8906), 0x72e4c (__security_check_cookie)
- Direct callers observed (11 total): 0x12c5b6 (FUN_00f0c2d4), 0x13522a (FUN_00f151b2), 0x13ee22 (FUN_00f1e46d), 0x147477 (FUN_00f27206), 0x14797d (FUN_00f27714), 0x1750ab (FUN_00f5498a), 0x18d40a (FUN_00f6d00c), 0x245614 (FUN_01024f35)
- Branch census: `{"calls_direct": 5, "returns": 1}`
- Mnemonic profile: movss:30, mulss:12, mov:9, addss:9, movups:8, push:5, call:5, and:4, lea:3, xorps:3, maxss:3, minss:3
- SSE/FPU mnemonics: addss, maxss, minss, movss, mulss
- Stack memory operands: 11
- Image immediates referenced: 0x123c034, 0x11ff180, 0xffe55e, 0x1116630, 0xed8bd6, 0x11fd898, 0x11fd7a8, 0xed8906

## Supported behavioral claims
This body a 105-instruction body over 434 retained bytes with 11 observed direct callers. Mnemonic profile: movss:30, mulss:12, mov:9, addss:9, movups:8, push:5, call:5, and:4. Branch census: {"calls_direct": 5, "returns": 1}. Resolved callees (sample): 0x21e55e (FUN_00ffe55e), 0x336630 (FUN_01116630), 0xf8bd6 (FUN_00ed8bd6), 0xf8906 (FUN_00ed8906), 0x72e4c (__security_check_cookie). Direct callers (sample): 0x12c5b6 (FUN_00f0c2d4), 0x13522a (FUN_00f151b2), 0x13ee22 (FUN_00f1e46d), 0x147477 (FUN_00f27206), 0x14797d (FUN_00f27714), 0x1750ab (FUN_00f5498a). SSE/FPU mnemonics: addss, maxss, minss, movss, mulss. These are static observations from the retained linear decode of 0xf86bc; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 105 instructions)
```asm
00ed86bc push ebp
00ed86bd mov ebp esp
00ed86bf and esp 0xfffffff0
00ed86c2 sub esp 0x98
00ed86c8 mov eax dword ptr [0x123c034]
00ed86cd xor eax esp
00ed86cf mov dword ptr [esp + 0x94] eax
00ed86d6 movaps xmm4 xmm2
00ed86d9 push esi
00ed86da push edi
00ed86db mov edi edx
00ed86dd movss dword ptr [esp + 0xc] xmm4
00ed86e3 mov esi ecx
00ed86e5 sub esp 0xc
00ed86e8 lea ecx [esp + 0x5c]
00ed86ec movss xmm1 dword ptr [edi + 0x14]
00ed86f1 movss xmm2 dword ptr [edi + 0x18]
00ed86f6 movss xmm0 dword ptr [edi + 0x10]
00ed86fb and dword ptr [esp + 8] 0
00ed8700 and dword ptr [esp + 4] 0
00ed8705 and dword ptr [esp] 0
00ed8709 mulss xmm1 xmm4
00ed870d mulss xmm2 xmm4
00ed8711 addss xmm1 dword ptr [esi + 0x34]
00ed8716 mulss xmm0 xmm4
00ed871a addss xmm2 dword ptr [esi + 0x38]
00ed871f addss xmm0 dword ptr [esi + 0x30]
00ed8724 movss dword ptr [esi + 0x34] xmm1
00ed8729 movss dword ptr [esi + 0x38] xmm2
00ed872e movss dword ptr [esi + 0x30] xmm0
00ed8733 movss xmm3 dword ptr [edi + 0x24]
00ed8738 movss xmm2 dword ptr [edi + 0x20]
```

## Acceptance
The per-RVA result in [acceptance-t274.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t274.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-274` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
