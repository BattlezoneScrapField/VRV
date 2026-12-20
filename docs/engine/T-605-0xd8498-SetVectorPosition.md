# SetVectorPosition (0xd8498)

- Ticket: T-605
- RVA: `0xd8498` / VA: `0xeb8498`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 150 bytes, decoded 150 bytes, 41 instructions
- Body SHA256: `a1a558abe7047b1ffabcfc3a7ff972eafbb141c28ad05de22a6c0f5954f05421`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-605-0xd8498.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd8498.txt`

<!-- procedure-contracts: 0xd8498 -->

## Observed static contract
- Direct callees observed: 0xb37d (FUN_00deb37d), 0xabb1 (FUN_00deabb1), 0x11de4d (FUN_00efde4d), 0x72e4c (__security_check_cookie)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 4, "calls_indirect": 1, "jumps_conditional": 2, "returns": 1}`
- Mnemonic profile: mov:10, movss:6, call:5, push:3, addss:3, subss:3, xor:2, test:2, je:2, sub:1, lea:1, pop:1
- SSE/FPU mnemonics: addss, movss, subss
- Stack memory operands: 10
- Image immediates referenced: 0x123c034, 0xdeb37d, 0xeb8521, 0xdeabb1, 0xeb8521, 0xefde4d, 0xe52e4c

## Supported behavioral claims
A 41-instruction body over 150 retained bytes with 0 observed direct callers. Mnemonic profile: mov:10, movss:6, call:5, push:3, addss:3, subss:3, xor:2, test:2, je:2, sub:1, lea:1, pop:1. Branch census: {"calls_direct": 4, "calls_indirect": 1, "jumps_conditional": 2, "returns": 1}. Resolved callees (sample): 0xb37d (FUN_00deb37d), 0xabb1 (FUN_00deabb1), 0x11de4d (FUN_00efde4d), 0x72e4c (__security_check_cookie). Direct callers (sample): none observed. SSE/FPU mnemonics: addss, movss, subss. These are static observations from the retained linear decode of 0xd8498; no runtime behavior is claimed.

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
00eb8498 push ebp
00eb8499 mov ebp esp
00eb849b sub esp 0x10
00eb849e mov eax dword ptr [0x123c034]
00eb84a3 xor eax ebp
00eb84a5 mov dword ptr [ebp - 4] eax
00eb84a8 mov ecx dword ptr [ebp + 8]
00eb84ab push esi
00eb84ac call 0xdeb37d
00eb84b1 mov esi eax
00eb84b3 test esi esi
00eb84b5 je 0xeb8521
00eb84b7 mov ecx esi
00eb84b9 call 0xdeabb1
00eb84be movss xmm2 dword ptr [esi + 0x84]
00eb84c6 lea ecx [ebp - 0x10]
00eb84c9 movss xmm1 dword ptr [esi + 0x88]
00eb84d1 movss xmm0 dword ptr [esi + 0x80]
00eb84d9 addss xmm2 dword ptr [ebp + 0x10]
00eb84de addss xmm1 dword ptr [ebp + 0x14]
00eb84e3 addss xmm0 dword ptr [ebp + 0xc]
00eb84e8 push ecx
00eb84e9 mov ecx esi
00eb84eb subss xmm2 dword ptr [eax + 0x34]
00eb84f0 subss xmm1 dword ptr [eax + 0x38]
00eb84f5 subss xmm0 dword ptr [eax + 0x30]
00eb84fa movss dword ptr [ebp - 0xc] xmm2
00eb84ff movss dword ptr [ebp - 8] xmm1
00eb8504 movss dword ptr [ebp - 0x10] xmm0
00eb8509 mov eax dword ptr [esi]
00eb850b call dword ptr [eax + 0x1c4]
00eb8511 test byte ptr [esi + 0x2e8] 0x40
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
