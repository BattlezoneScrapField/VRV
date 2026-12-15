# FUN_00eaa86c (0xca86c)

- Ticket: T-333
- RVA: `0xca86c` / VA: `0xeaa86c`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 597 bytes, decoded 597 bytes, 157 instructions
- Body SHA256: `df0f1f4d7d55b784cf73d8660aa4c911cf8dc6e7bf6610bf622b2a0e9c74f975`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-333-0xca86c.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xca86c.txt`

<!-- procedure-contracts: 0xca86c -->

## Observed static contract
- Direct callees observed: 0xe11b2 (FUN_00ec11b2), 0xabb1 (FUN_00deabb1), 0x1bc2e8 (FUN_00f9c2e8), 0xb37d (FUN_00deb37d), 0xabb1 (FUN_00deabb1), 0x1bc2e8 (FUN_00f9c2e8), 0xb37d (FUN_00deb37d), 0xabb1 (FUN_00deabb1)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 19, "calls_indirect": 2, "jumps_conditional": 6, "returns": 1}`
- Mnemonic profile: mov:29, call:21, movss:19, mulss:16, push:11, pop:11, lea:9, movaps:8, subss:5, addss:5, je:4, cmp:3
- SSE/FPU mnemonics: addss, cvtps2pd, movsd, movss, mulss, subss
- Stack memory operands: 24
- Image immediates referenced: 0xec11b2, 0x124a498, 0x11337d8, 0xdeabb1, 0xf9c2e8, 0xeaa904, 0xdeb37d, 0xeaa904

## Supported behavioral claims
This body a 157-instruction body over 597 retained bytes with 0 observed direct callers. Mnemonic profile: mov:29, call:21, movss:19, mulss:16, push:11, pop:11, lea:9, movaps:8. Branch census: {"calls_direct": 19, "calls_indirect": 2, "jumps_conditional": 6, "returns": 1}. Resolved callees (sample): 0xe11b2 (FUN_00ec11b2), 0xabb1 (FUN_00deabb1), 0x1bc2e8 (FUN_00f9c2e8), 0xb37d (FUN_00deb37d), 0xabb1 (FUN_00deabb1), 0x1bc2e8 (FUN_00f9c2e8). Direct callers (sample): none observed. SSE/FPU mnemonics: addss, cvtps2pd, movsd, movss, mulss, subss. These are static observations from the retained linear decode of 0xca86c; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 157 instructions)
```asm
00eaa86c push ebp
00eaa86d mov ebp esp
00eaa86f and esp 0xfffffff8
00eaa872 sub esp 0x1c
00eaa875 push ebx
00eaa876 push esi
00eaa877 push edi
00eaa878 mov ebx ecx
00eaa87a call 0xec11b2
00eaa87f movss xmm0 dword ptr [ebx + 0x60]
00eaa884 mov esi dword ptr [0x124a498]
00eaa88a cvtps2pd xmm0 xmm0
00eaa88d push ecx
00eaa88e push ecx
00eaa88f movsd qword ptr [esp] xmm0
00eaa894 call dword ptr [0x11337d8]
00eaa89a pop ecx
00eaa89b pop ecx
00eaa89c mov ecx dword ptr [ebx + 0x34]
00eaa89f fstp dword ptr [esp + 0xc]
00eaa8a3 call 0xdeabb1
00eaa8a8 movss xmm1 dword ptr [esp + 0xc]
00eaa8ae mov edx esi
00eaa8b0 lea ecx [eax + 0x30]
00eaa8b3 call 0xf9c2e8
00eaa8b8 cmp dword ptr [ebx + 0x20] 8
00eaa8bc jne 0xeaa904
00eaa8be mov ecx dword ptr [ebx + 0x3c]
00eaa8c1 call 0xdeb37d
00eaa8c6 mov edi eax
00eaa8c8 test edi edi
00eaa8ca je 0xeaa904
```

## Acceptance
The per-RVA result in [acceptance-t333.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t333.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-333` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
