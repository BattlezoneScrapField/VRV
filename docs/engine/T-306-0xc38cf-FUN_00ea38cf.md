# FUN_00ea38cf (0xc38cf)

- Ticket: T-306
- RVA: `0xc38cf` / VA: `0xea38cf`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 169 bytes, decoded 169 bytes, 46 instructions
- Body SHA256: `52c6cb9f9fab5782c3d09ea67eeea37de2941ad4fe3f37b5e0fbd64e7af521c3`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-306-0xc38cf.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xc38cf.txt`

<!-- procedure-contracts: 0xc38cf -->

## Observed static contract
- Direct callees observed: 0xb37d (FUN_00deb37d), 0xabb1 (FUN_00deabb1)
- Direct callers observed (2 total): 0xcc9c4 (FUN_00eac833), 0xcdcca (FUN_00eadb39)
- Branch census: `{"calls_direct": 2, "calls_indirect": 2, "jumps_conditional": 4, "returns": 2}`
- Mnemonic profile: mov:16, call:4, movss:4, pop:3, push:2, test:2, jne:2, ret:2, subss:2, mulss:2, xor:1, lea:1
- SSE/FPU mnemonics: addss, comiss, movss, mulss, subss
- Stack memory operands: 0
- Image immediates referenced: 0xdeb37d, 0xea38f5, 0xdeabb1, 0xea3968, 0xea395a, 0xea38f1

## Supported behavioral claims
This body a 46-instruction body over 169 retained bytes with 2 observed direct callers. Mnemonic profile: mov:16, call:4, movss:4, pop:3, push:2, test:2, jne:2, ret:2. Branch census: {"calls_direct": 2, "calls_indirect": 2, "jumps_conditional": 4, "returns": 2}. Resolved callees (sample): 0xb37d (FUN_00deb37d), 0xabb1 (FUN_00deabb1). Direct callers (sample): 0xcc9c4 (FUN_00eac833), 0xcdcca (FUN_00eadb39). SSE/FPU mnemonics: addss, comiss, movss, mulss, subss. These are static observations from the retained linear decode of 0xc38cf; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 46 instructions)
```asm
00ea38cf push edi
00ea38d0 mov edi ecx
00ea38d2 mov ecx dword ptr [edi + 0x124]
00ea38d8 call 0xdeb37d
00ea38dd mov dword ptr [edi + 0xb4] eax
00ea38e3 test eax eax
00ea38e5 jne 0xea38f5
00ea38e7 mov dword ptr [edi + 0x12c] 0x13
00ea38f1 xor al al
00ea38f3 pop edi
00ea38f4 ret
00ea38f5 mov ecx dword ptr [edi + 0x14]
00ea38f8 push esi
00ea38f9 call 0xdeabb1
00ea38fe mov ecx edi
00ea3900 lea esi [eax + 0x30]
00ea3903 mov eax dword ptr [edi]
00ea3905 call dword ptr [eax + 0x7c]
00ea3908 movss xmm0 dword ptr [esi]
00ea390c movss xmm1 dword ptr [esi + 8]
00ea3911 pop esi
00ea3912 subss xmm0 dword ptr [eax]
00ea3916 subss xmm1 dword ptr [eax + 8]
00ea391b mulss xmm0 xmm0
00ea391f mulss xmm1 xmm1
00ea3923 addss xmm1 xmm0
00ea3927 movss xmm0 dword ptr [edi + 0x170]
00ea392f comiss xmm0 xmm1
00ea3932 movss dword ptr [edi + 0x17c] xmm1
00ea393a jbe 0xea3968
00ea393c cmp byte ptr [edi + 0x174] 0
00ea3943 jne 0xea395a
```

## Acceptance
The per-RVA result in [acceptance-t306.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t306.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-306` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
