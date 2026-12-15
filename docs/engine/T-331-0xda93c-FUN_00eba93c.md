# FUN_00eba93c (0xda93c)

- Ticket: T-331
- RVA: `0xda93c` / VA: `0xeba93c`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 348 bytes, decoded 348 bytes, 90 instructions
- Body SHA256: `2dfffd067543e9a126ff6447f122a49de86fdb9d745844aaa854c189f5d975ab`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-331-0xda93c.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xda93c.txt`

<!-- procedure-contracts: 0xda93c -->

## Observed static contract
- Direct callees observed: 0xe84ac (FUN_00ec84ac), 0xabb1 (FUN_00deabb1), 0xe09d (FUN_00dee09d), 0xe8aff (FUN_00ec8aff), 0xabb1 (FUN_00deabb1)
- Direct callers observed (1 total): 0xdaaf1 (FUN_00ebaa98)
- Branch census: `{"calls_direct": 5, "calls_indirect": 1, "jumps_conditional": 7, "jumps_direct": 4, "returns": 1}`
- Mnemonic profile: mov:25, call:6, movsd:6, push:5, sub:4, jmp:4, movss:4, mulss:4, cmp:4, je:3, jne:3, pop:3
- SSE/FPU mnemonics: addsd, addss, comiss, cvtps2pd, movsd, movss, mulss, subsd, subss
- Stack memory operands: 8
- Image immediates referenced: 0xebaa6c, 0xeba971, 0xebaa93, 0xec84ac, 0xebaa93, 0xdeabb1, 0x11fd730, 0xebaa4d

## Supported behavioral claims
This body a 90-instruction body over 348 retained bytes with 1 observed direct callers. Mnemonic profile: mov:25, call:6, movsd:6, push:5, sub:4, jmp:4, movss:4, mulss:4. Branch census: {"calls_direct": 5, "calls_indirect": 1, "jumps_conditional": 7, "jumps_direct": 4, "returns": 1}. Resolved callees (sample): 0xe84ac (FUN_00ec84ac), 0xabb1 (FUN_00deabb1), 0xe09d (FUN_00dee09d), 0xe8aff (FUN_00ec8aff), 0xabb1 (FUN_00deabb1). Direct callers (sample): 0xdaaf1 (FUN_00ebaa98). SSE/FPU mnemonics: addsd, addss, comiss, cvtps2pd, movsd, movss, mulss, subsd, subss. These are static observations from the retained linear decode of 0xda93c; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 90 instructions)
```asm
00eba93c push ebp
00eba93d mov ebp esp
00eba93f sub esp 0x14
00eba942 push ebx
00eba943 push esi
00eba944 push edi
00eba945 mov edi ecx
00eba947 mov eax dword ptr [edi + 0x11c]
00eba94d mov esi dword ptr [edi + 0x14]
00eba950 sub eax 1
00eba953 je 0xebaa6c
00eba959 sub eax 1
00eba95c je 0xeba971
00eba95e sub eax 6
00eba961 jne 0xebaa93
00eba967 call 0xec84ac
00eba96c jmp 0xebaa93
00eba971 mov ecx dword ptr [edi + 0xb4]
00eba977 call 0xdeabb1
00eba97c movss xmm2 dword ptr [esi + 0x80]
00eba984 xor ebx ebx
00eba986 movss xmm1 dword ptr [esi + 0x88]
00eba98e movaps xmm0 xmm2
00eba991 subss xmm0 dword ptr [eax + 0x30]
00eba996 subss xmm1 dword ptr [eax + 0x38]
00eba99b mulss xmm0 xmm0
00eba99f mulss xmm1 xmm1
00eba9a3 addss xmm1 xmm0
00eba9a7 movss xmm0 dword ptr [0x11fd730]
00eba9af comiss xmm0 xmm1
00eba9b2 jbe 0xebaa4d
00eba9b8 mulss xmm2 dword ptr [0x12facd8]
```

## Acceptance
The per-RVA result in [acceptance-t331.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t331.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-331` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
