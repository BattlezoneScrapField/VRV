# FUN_00fda4a0 (0x1fa4a0)

- Ticket: T-391
- RVA: `0x1fa4a0` / VA: `0xfda4a0`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 481 bytes, decoded 481 bytes, 111 instructions
- Body SHA256: `859075df6d29256d6bdea3c76ce521c0c8ac430e78d5535d93b8c8d404095724`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-391-0x1fa4a0.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1fa4a0.txt`

<!-- procedure-contracts: 0x1fa4a0 -->

## Observed static contract
- Direct callees observed: 0xabb1 (FUN_00deabb1), 0x271b54 (FUN_01051b54), 0x1d2d8 (FUN_00dfd2d8), 0x1d2d8 (FUN_00dfd2d8), 0x3368d0 (FUN_011168d0), 0x10aca (FUN_00df0aca)
- Direct callers observed (2 total): 0x1fa976 (FUN_00fda8a6), 0x1faa74 (FUN_00fda8a6)
- Branch census: `{"calls_direct": 6, "jumps_conditional": 6, "returns": 1}`
- Mnemonic profile: movss:38, mov:13, mulss:13, push:8, call:6, lea:6, pop:4, comiss:3, jbe:3, cmp:2, jne:2, subss:2
- SSE/FPU mnemonics: addss, comiss, divss, movss, mulss, subss
- Stack memory operands: 29
- Image immediates referenced: 0xfda4d0, 0xfda4d2, 0x11fd04c, 0xfda56c, 0xdeabb1, 0x1051b54, 0xfda56c, 0x11fd0a0

## Supported behavioral claims
This body a 111-instruction body over 481 retained bytes with 2 observed direct callers. Mnemonic profile: movss:38, mov:13, mulss:13, push:8, call:6, lea:6, pop:4, comiss:3, jbe:3, cmp:2, jne:2, subss:2. Branch census: {"calls_direct": 6, "jumps_conditional": 6, "returns": 1}. Resolved callees (sample): 0xabb1 (FUN_00deabb1), 0x271b54 (FUN_01051b54), 0x1d2d8 (FUN_00dfd2d8), 0x1d2d8 (FUN_00dfd2d8), 0x3368d0 (FUN_011168d0), 0x10aca (FUN_00df0aca). Direct callers (sample): 0x1fa976 (FUN_00fda8a6), 0x1faa74 (FUN_00fda8a6). SSE/FPU mnemonics: addss, comiss, divss, movss, mulss, subss. These are static observations from the retained linear decode of 0x1fa4a0; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 111 instructions)
```asm
00fda4a0 push ebp
00fda4a1 mov ebp esp
00fda4a3 sub esp 0x18
00fda4a6 mov eax dword ptr [ebp + 8]
00fda4a9 push ebx
00fda4aa push esi
00fda4ab push edi
00fda4ac cmp byte ptr [eax + 0x22] 0
00fda4b0 mov edi ecx
00fda4b2 movss xmm0 dword ptr [eax]
00fda4b6 movss dword ptr [ebp - 0xc] xmm0
00fda4bb mov esi dword ptr [edi + 0x4a0]
00fda4c1 mov dword ptr [ebp - 8] esi
00fda4c4 jne 0xfda4d0
00fda4c6 xor ebx ebx
00fda4c8 cmp dword ptr [edi + 0x430] ebx
00fda4ce jne 0xfda4d2
00fda4d0 mov bl 1
00fda4d2 movss xmm1 dword ptr [esi + 0x738]
00fda4da mulss xmm1 xmm0
00fda4de movss xmm0 dword ptr [esi + 0x744]
00fda4e6 comiss xmm0 dword ptr [0x11fd04c]
00fda4ed movss dword ptr [ebp + 8] xmm1
00fda4f2 jbe 0xfda56c
00fda4f4 mov ecx dword ptr [edi + 0x430]
00fda4fa call 0xdeabb1
00fda4ff mov esi eax
00fda501 lea edx [ebp - 0x18]
00fda504 push 1
00fda506 lea ecx [ebp - 4]
00fda509 movss xmm2 dword ptr [esi + 0x38]
00fda50e movss xmm1 dword ptr [esi + 0x34]
```

## Acceptance
The per-RVA result in [acceptance-t391.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t391.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-391` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
