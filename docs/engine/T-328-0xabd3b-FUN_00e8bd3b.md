# FUN_00e8bd3b (0xabd3b)

- Ticket: T-328
- RVA: `0xabd3b` / VA: `0xe8bd3b`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 718 bytes, decoded 718 bytes, 171 instructions
- Body SHA256: `b998e26fe7bf5903dcefcde557ac2034533dce014f2f5f4d8a98abfbf8248c56`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-328-0xabd3b.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xabd3b.txt`

<!-- procedure-contracts: 0xabd3b -->

## Observed static contract
- Direct callees observed: 0xb37d (FUN_00deb37d), 0xa1bb7 (FUN_00e81bb7), 0xaad4d (FUN_00e8ad4d), 0xe5f77 (FUN_00ec5f77), 0xabb1 (FUN_00deabb1), 0xe7a4c (FUN_00ec7a4c), 0xaa92d (FUN_00e8a92d), 0xe7a15 (FUN_00ec7a15)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 18, "calls_indirect": 2, "jumps_conditional": 3, "jumps_direct": 10, "jumps_indirect": 1, "returns": 1}`
- Mnemonic profile: mov:40, movss:20, call:20, push:11, jmp:11, and:8, pop:8, mulss:8, lea:6, addss:5, add:4, cvttss2si:3
- SSE/FPU mnemonics: addss, cvtdq2ps, cvtps2pd, cvttss2si, movsd, movss, mulss, subss
- Stack memory operands: 17
- Image immediates referenced: 0xdeb37d, 0xe81bb7, 0xe8bdb5, 0xe8c002, 0xe8c002, 0xe8c00b, 0xe8ad4d, 0xe8c002

## Supported behavioral claims
This body a 171-instruction body over 718 retained bytes with 0 observed direct callers. Mnemonic profile: mov:40, movss:20, call:20, push:11, jmp:11, and:8, pop:8, mulss:8. Branch census: {"calls_direct": 18, "calls_indirect": 2, "jumps_conditional": 3, "jumps_direct": 10, "jumps_indirect": 1, "returns": 1}. Resolved callees (sample): 0xb37d (FUN_00deb37d), 0xa1bb7 (FUN_00e81bb7), 0xaad4d (FUN_00e8ad4d), 0xe5f77 (FUN_00ec5f77), 0xabb1 (FUN_00deabb1), 0xe7a4c (FUN_00ec7a4c). Direct callers (sample): none observed. SSE/FPU mnemonics: addss, cvtdq2ps, cvtps2pd, cvttss2si, movsd, movss, mulss, subss. These are static observations from the retained linear decode of 0xabd3b; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 171 instructions)
```asm
00e8bd3b push ebp
00e8bd3c mov ebp esp
00e8bd3e and esp 0xfffffff8
00e8bd41 sub esp 0xc
00e8bd44 xor eax eax
00e8bd46 push ebx
00e8bd47 mov ebx ecx
00e8bd49 push esi
00e8bd4a push edi
00e8bd4b push 6
00e8bd4d mov edx dword ptr [ebx + 0x14]
00e8bd50 lea esi [ebx + 0x124]
00e8bd56 pop ecx
00e8bd57 movss xmm0 dword ptr [edx + 0x714]
00e8bd5f lea edi [edx + 0x710]
00e8bd65 rep stosd dword ptr es:[edi] eax
00e8bd67 movss dword ptr [edx + 0x714] xmm0
00e8bd6f lea edi [ebx + 0xb4]
00e8bd75 mov ecx dword ptr [esi]
00e8bd77 call 0xdeb37d
00e8bd7c mov ecx dword ptr [ebx + 0x14]
00e8bd7f mov edx edi
00e8bd81 push esi
00e8bd82 mov dword ptr [edi] eax
00e8bd84 call 0xe81bb7
00e8bd89 mov eax dword ptr [ebx + 0x14]
00e8bd8c mov edx dword ptr [ebx + 0xb4]
00e8bd92 pop ecx
00e8bd93 mov ecx dword ptr [0x12a8e18]
00e8bd99 mov edi dword ptr [eax + 0x2e0]
00e8bd9f add edi dword ptr [ecx + 0x60]
00e8bda2 test edx edx
```

## Acceptance
The per-RVA result in [acceptance-t328.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t328.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-328` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
