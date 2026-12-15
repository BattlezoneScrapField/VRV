# FUN_00eac0f8 (0xcc0f8)

- Ticket: T-330
- RVA: `0xcc0f8` / VA: `0xeac0f8`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 555 bytes, decoded 555 bytes, 121 instructions
- Body SHA256: `b85c994d14ccf92724ccebc012e40f40134ae58ef6ab9ed7abb8474fbf45897a`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-330-0xcc0f8.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xcc0f8.txt`

<!-- procedure-contracts: 0xcc0f8 -->

## Observed static contract
- Direct callees observed: 0x237f17 (FUN_01017f17), 0x21e7a7 (FUN_00ffe7a7), 0x21e6c0 (FUN_00ffe6c0), 0x336630 (FUN_01116630), 0x21e6c0 (FUN_00ffe6c0), 0x336630 (FUN_01116630), 0x242dea (FUN_01022dea), 0x336630 (FUN_01116630)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 10, "jumps_conditional": 3, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:23, movaps:13, lea:13, movups:12, push:11, call:10, movss:9, add:6, and:4, pop:3, sub:2, xor:2
- SSE/FPU mnemonics: comiss, cvtdq2ps, divss, movss, mulss
- Stack memory operands: 38
- Image immediates referenced: 0x123c034, 0x1017f17, 0x11fd554, 0xffe7a7, 0xffe6c0, 0x1116630, 0xeac2d4, 0xffe6c0

## Supported behavioral claims
This body a 121-instruction body over 555 retained bytes with 0 observed direct callers. Mnemonic profile: mov:23, movaps:13, lea:13, movups:12, push:11, call:10, movss:9, add:6. Branch census: {"calls_direct": 10, "jumps_conditional": 3, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x237f17 (FUN_01017f17), 0x21e7a7 (FUN_00ffe7a7), 0x21e6c0 (FUN_00ffe6c0), 0x336630 (FUN_01116630), 0x21e6c0 (FUN_00ffe6c0), 0x336630 (FUN_01116630). Direct callers (sample): none observed. SSE/FPU mnemonics: comiss, cvtdq2ps, divss, movss, mulss. These are static observations from the retained linear decode of 0xcc0f8; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 121 instructions)
```asm
00eac0f8 push ebp
00eac0f9 mov ebp esp
00eac0fb and esp 0xfffffff0
00eac0fe sub esp 0x168
00eac104 mov eax dword ptr [0x123c034]
00eac109 xor eax esp
00eac10b mov dword ptr [esp + 0x164] eax
00eac112 mov eax dword ptr [ebp + 0xc]
00eac115 push esi
00eac116 mov esi dword ptr [ebp + 8]
00eac119 push edi
00eac11a push eax
00eac11b mov edi ecx
00eac11d mov dword ptr [esp + 0x1c] eax
00eac121 push esi
00eac122 mov dword ptr [esp + 0x18] edi
00eac126 call 0x1017f17
00eac12b mov edi dword ptr [edi + 0x400]
00eac131 movups xmm0 xmmword ptr [esi]
00eac134 movss xmm1 dword ptr [0x11fd554]
00eac13c mov eax dword ptr [edi + 0xa40]
00eac142 mov ecx dword ptr [edi + 0xa5c]
00eac148 movaps xmmword ptr [esp + 0x60] xmm0
00eac14d movups xmm0 xmmword ptr [esi + 0x10]
00eac151 movaps xmmword ptr [esp + 0x70] xmm0
00eac156 movups xmm0 xmmword ptr [esi + 0x20]
00eac15a movaps xmmword ptr [esp + 0x80] xmm0
00eac162 movups xmm0 xmmword ptr [esi + 0x30]
00eac166 movaps xmmword ptr [esp + 0x90] xmm0
00eac16e movd xmm0 eax
00eac172 cvtdq2ps xmm0 xmm0
00eac175 mov dword ptr [esp + 0x1c] ecx
```

## Acceptance
The per-RVA result in [acceptance-t330.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t330.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-330` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
