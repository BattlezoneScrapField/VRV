# GetNearestPowerup (0xd38b9)

- Ticket: T-604
- RVA: `0xd38b9` / VA: `0xeb38b9`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 287 bytes, decoded 287 bytes, 80 instructions
- Body SHA256: `a8d4c53806719e78fc7f5419124712a37683ff06a7a750c089eac0490abf0041`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-604-0xd38b9.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd38b9.txt`

<!-- procedure-contracts: 0xd38b9 -->

## Observed static contract
- Direct callees observed: 0x74530 (__alloca_probe), 0xb37d (FUN_00deb37d), 0xabb1 (FUN_00deabb1), 0xa614c (FUN_00e8614c), 0xabb1 (FUN_00deabb1), 0xa611e (FUN_00e8611e), 0x72e4c (__security_check_cookie)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 7, "calls_indirect": 1, "jumps_conditional": 7, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:18, call:8, movss:8, push:7, pop:6, je:4, xor:3, test:3, lea:3, mulss:3, cmp:3, add:2
- SSE/FPU mnemonics: addss, comiss, minss, movss, mulss, subss
- Stack memory operands: 16
- Image immediates referenced: 0xe54530, 0x123c034, 0xdeb37d, 0xeb39c3, 0xdeabb1, 0x11fd6ac, 0xe8614c, 0xeb39ab

## Supported behavioral claims
A 80-instruction body over 287 retained bytes with 0 observed direct callers. Mnemonic profile: mov:18, call:8, movss:8, push:7, pop:6, je:4, xor:3, test:3, lea:3, mulss:3, cmp:3, add:2. Branch census: {"calls_direct": 7, "calls_indirect": 1, "jumps_conditional": 7, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x74530 (__alloca_probe), 0xb37d (FUN_00deb37d), 0xabb1 (FUN_00deabb1), 0xa614c (FUN_00e8614c), 0xabb1 (FUN_00deabb1), 0xa611e (FUN_00e8611e). Direct callers (sample): none observed. SSE/FPU mnemonics: addss, comiss, minss, movss, mulss, subss. These are static observations from the retained linear decode of 0xd38b9; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 80 instructions)
```asm
00eb38b9 push ebp
00eb38ba mov ebp esp
00eb38bc and esp 0xfffffff8
00eb38bf mov eax 0x401c
00eb38c4 call 0xe54530
00eb38c9 mov eax dword ptr [0x123c034]
00eb38ce xor eax esp
00eb38d0 mov dword ptr [esp + 0x4018] eax
00eb38d7 mov ecx dword ptr [ebp + 8]
00eb38da push ebx
00eb38db push esi
00eb38dc push edi
00eb38dd call 0xdeb37d
00eb38e2 mov edi eax
00eb38e4 test edi edi
00eb38e6 je 0xeb39c3
00eb38ec mov ecx edi
00eb38ee call 0xdeabb1
00eb38f3 movss xmm3 dword ptr [ebp + 0x10]
00eb38f8 lea ecx [esp + 0x18]
00eb38fc minss xmm3 dword ptr [0x11fd6ac]
00eb3904 add eax 0x30
00eb3907 xor ebx ebx
00eb3909 mov dword ptr [esp + 0x4018] ebx
00eb3910 mov dword ptr [esp + 0x401c] ebx
00eb3917 mov dword ptr [esp + 0x14] eax
00eb391b movss xmm2 dword ptr [eax + 8]
00eb3920 movaps xmm0 xmm3
00eb3923 movss xmm1 dword ptr [eax]
00eb3927 mulss xmm0 xmm3
00eb392b movss dword ptr [esp + 0xc] xmm0
00eb3931 call 0xe8614c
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
