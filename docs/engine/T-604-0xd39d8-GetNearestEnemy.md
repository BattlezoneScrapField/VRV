# GetNearestEnemy (0xd39d8)

- Ticket: T-604
- RVA: `0xd39d8` / VA: `0xeb39d8`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 432 bytes, decoded 432 bytes, 116 instructions
- Body SHA256: `e05487e72a3fae42253378ad049e28abf96d6ecd30e72c6cc79b9d1d0b9026a2`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-604-0xd39d8.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd39d8.txt`

<!-- procedure-contracts: 0xd39d8 -->

## Observed static contract
- Direct callees observed: 0x74530 (__alloca_probe), 0xb37d (FUN_00deb37d), 0xabb1 (FUN_00deabb1), 0xa614c (FUN_00e8614c), 0xca1e (FUN_00deca1e), 0xca1e (FUN_00deca1e), 0xabb1 (FUN_00deabb1), 0xa611e (FUN_00e8611e)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 9, "calls_indirect": 3, "jumps_conditional": 15, "jumps_direct": 2, "returns": 1}`
- Mnemonic profile: mov:32, call:12, movss:9, test:8, push:7, je:7, jne:6, cmp:5, pop:4, and:3, xor:3, lea:3
- SSE/FPU mnemonics: addss, comiss, minss, movss, mulss, subss
- Stack memory operands: 20
- Image immediates referenced: 0xe54530, 0x123c034, 0xdeb37d, 0xeb3b73, 0xdeabb1, 0x11fd6ac, 0xe8614c, 0xeb3b5b

## Supported behavioral claims
A 116-instruction body over 432 retained bytes with 0 observed direct callers. Mnemonic profile: mov:32, call:12, movss:9, test:8, push:7, je:7, jne:6, cmp:5, pop:4, and:3, xor:3, lea:3. Branch census: {"calls_direct": 9, "calls_indirect": 3, "jumps_conditional": 15, "jumps_direct": 2, "returns": 1}. Resolved callees (sample): 0x74530 (__alloca_probe), 0xb37d (FUN_00deb37d), 0xabb1 (FUN_00deabb1), 0xa614c (FUN_00e8614c), 0xca1e (FUN_00deca1e), 0xca1e (FUN_00deca1e). Direct callers (sample): none observed. SSE/FPU mnemonics: addss, comiss, minss, movss, mulss, subss. These are static observations from the retained linear decode of 0xd39d8; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 116 instructions)
```asm
00eb39d8 push ebp
00eb39d9 mov ebp esp
00eb39db and esp 0xfffffff8
00eb39de mov eax 0x4024
00eb39e3 call 0xe54530
00eb39e8 mov eax dword ptr [0x123c034]
00eb39ed xor eax esp
00eb39ef mov dword ptr [esp + 0x4020] eax
00eb39f6 mov ecx dword ptr [ebp + 8]
00eb39f9 push ebx
00eb39fa push esi
00eb39fb push edi
00eb39fc call 0xdeb37d
00eb3a01 mov edi eax
00eb3a03 test edi edi
00eb3a05 je 0xeb3b73
00eb3a0b mov ecx edi
00eb3a0d call 0xdeabb1
00eb3a12 movss xmm3 dword ptr [ebp + 0x14]
00eb3a17 lea ecx [esp + 0x20]
00eb3a1b minss xmm3 dword ptr [0x11fd6ac]
00eb3a23 add eax 0x30
00eb3a26 xor ebx ebx
00eb3a28 mov dword ptr [esp + 0x4020] ebx
00eb3a2f mov dword ptr [esp + 0x4024] ebx
00eb3a36 mov dword ptr [esp + 0x1c] eax
00eb3a3a movss xmm2 dword ptr [eax + 8]
00eb3a3f movaps xmm0 xmm3
00eb3a42 movss xmm1 dword ptr [eax]
00eb3a46 mulss xmm0 xmm3
00eb3a4a mov dword ptr [esp + 0x10] ebx
00eb3a4e movss dword ptr [esp + 0x14] xmm0
```

## Acceptance
The per-RVA result in [acceptance-t604.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t604.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-604` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
