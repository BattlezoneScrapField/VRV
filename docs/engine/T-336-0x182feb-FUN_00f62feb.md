# FUN_00f62feb (0x182feb)

- Ticket: T-336
- RVA: `0x182feb` / VA: `0xf62feb`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 354 bytes, decoded 354 bytes, 76 instructions
- Body SHA256: `c80452ddce3e5985dfe34fdae4a60c0ff2f30d0513c116a09cde6f002fcea9f2`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-336-0x182feb.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x182feb.txt`

<!-- procedure-contracts: 0x182feb -->

## Observed static contract
- Direct callees observed: 0xabb1 (FUN_00deabb1), 0x271b54 (FUN_01051b54), 0x21e35d (FUN_00ffe35d), 0x140282 (FUN_00f20282)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 4, "jumps_conditional": 2, "returns": 1}`
- Mnemonic profile: movss:25, and:8, movups:8, push:6, mov:6, lea:5, pop:5, call:4, comiss:2, jbe:2, sub:1, or:1
- SSE/FPU mnemonics: comiss, movss, subss
- Stack memory operands: 19
- Image immediates referenced: 0xdeabb1, 0x1051b54, 0xf63066, 0xf63066, 0x11fd6d0, 0xffe35d, 0xf20282

## Supported behavioral claims
This body a 76-instruction body over 354 retained bytes with 0 observed direct callers. Mnemonic profile: movss:25, and:8, movups:8, push:6, mov:6, lea:5, pop:5, call:4. Branch census: {"calls_direct": 4, "jumps_conditional": 2, "returns": 1}. Resolved callees (sample): 0xabb1 (FUN_00deabb1), 0x271b54 (FUN_01051b54), 0x21e35d (FUN_00ffe35d), 0x140282 (FUN_00f20282). Direct callers (sample): none observed. SSE/FPU mnemonics: comiss, movss, subss. These are static observations from the retained linear decode of 0x182feb; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 76 instructions)
```asm
00f62feb push ebp
00f62fec mov ebp esp
00f62fee and esp 0xfffffff0
00f62ff1 sub esp 0x68
00f62ff4 push esi
00f62ff5 mov esi ecx
00f62ff7 mov dword ptr [esp + 8] 0x447a0000
00f62fff push edi
00f63000 mov edi dword ptr [esi + 0x478]
00f63006 or dword ptr [esi + 0xfc] 5
00f6300d call 0xdeabb1
00f63012 push 0
00f63014 lea edx [esp + 0x28]
00f63018 lea ecx [esp + 0x10]
00f6301c movss xmm2 dword ptr [eax + 0x38]
00f63021 movss xmm1 dword ptr [eax + 0x34]
00f63026 movss xmm0 dword ptr [eax + 0x30]
00f6302b call 0x1051b54
00f63030 movss xmm0 dword ptr [esp + 0x10]
00f63036 xorps xmm1 xmm1
00f63039 comiss xmm1 xmm0
00f6303c pop ecx
00f6303d movss dword ptr [esp + 0xc] xmm0
00f63043 jbe 0xf63066
00f63045 movss xmm0 dword ptr [esi + 0x84]
00f6304d comiss xmm1 xmm0
00f63050 movss dword ptr [esp + 0xc] xmm0
00f63056 jbe 0xf63066
00f63058 movss xmm0 dword ptr [0x11fd6d0]
00f63060 movss dword ptr [esp + 0xc] xmm0
00f63066 movss xmm0 dword ptr [esi + 0x70]
00f6306b lea eax [esp + 0x18]
```

## Acceptance
The per-RVA result in [acceptance-t336.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t336.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-336` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
