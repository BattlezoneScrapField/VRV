# FUN_00eb7cd3 (0xd7cd3)

- Ticket: T-331
- RVA: `0xd7cd3` / VA: `0xeb7cd3`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 354 bytes, decoded 354 bytes, 95 instructions
- Body SHA256: `d12da4cf7d75bbb193c6a76de4a00fddaf22c791370e7a523c9e12c90c6bd8c5`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-331-0xd7cd3.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd7cd3.txt`

<!-- procedure-contracts: 0xd7cd3 -->

## Observed static contract
- Direct callees observed: 0x74530 (__alloca_probe), 0xb37d (FUN_00deb37d), 0xabb1 (FUN_00deabb1), 0xa614c (FUN_00e8614c), 0xca1e (FUN_00deca1e), 0xca1e (FUN_00deca1e), 0xabb1 (FUN_00deabb1), 0xa611e (FUN_00e8611e)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 9, "calls_indirect": 2, "jumps_conditional": 10, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:25, call:11, movss:10, push:7, test:7, jne:5, pop:4, and:3, xor:3, je:3, lea:3, comiss:2
- SSE/FPU mnemonics: addss, comiss, movss, mulss, subss
- Stack memory operands: 14
- Image immediates referenced: 0xe54530, 0x123c034, 0xdeb37d, 0xeb7e20, 0xdeabb1, 0x11fd7b0, 0x11fd6ac, 0xe8614c

## Supported behavioral claims
This body a 95-instruction body over 354 retained bytes with 0 observed direct callers. Mnemonic profile: mov:25, call:11, movss:10, push:7, test:7, jne:5, pop:4, and:3. Branch census: {"calls_direct": 9, "calls_indirect": 2, "jumps_conditional": 10, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x74530 (__alloca_probe), 0xb37d (FUN_00deb37d), 0xabb1 (FUN_00deabb1), 0xa614c (FUN_00e8614c), 0xca1e (FUN_00deca1e), 0xca1e (FUN_00deca1e). Direct callers (sample): none observed. SSE/FPU mnemonics: addss, comiss, movss, mulss, subss. These are static observations from the retained linear decode of 0xd7cd3; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 95 instructions)
```asm
00eb7cd3 push ebp
00eb7cd4 mov ebp esp
00eb7cd6 and esp 0xfffffff8
00eb7cd9 mov eax 0x401c
00eb7cde call 0xe54530
00eb7ce3 mov eax dword ptr [0x123c034]
00eb7ce8 xor eax esp
00eb7cea mov dword ptr [esp + 0x4018] eax
00eb7cf1 mov ecx dword ptr [ebp + 8]
00eb7cf4 push ebx
00eb7cf5 push esi
00eb7cf6 push edi
00eb7cf7 call 0xdeb37d
00eb7cfc mov edi eax
00eb7cfe test edi edi
00eb7d00 je 0xeb7e20
00eb7d06 mov ecx edi
00eb7d08 call 0xdeabb1
00eb7d0d movss xmm1 dword ptr [0x11fd7b0]
00eb7d15 lea ecx [esp + 0x18]
00eb7d19 movss xmm3 dword ptr [0x11fd6ac]
00eb7d21 add eax 0x30
00eb7d24 xor ebx ebx
00eb7d26 movss dword ptr [esp + 0xc] xmm1
00eb7d2c mov dword ptr [esp + 0x4018] ebx
00eb7d33 mov dword ptr [esp + 0x401c] ebx
00eb7d3a movss xmm2 dword ptr [eax + 8]
00eb7d3f movss xmm1 dword ptr [eax]
00eb7d43 mov dword ptr [esp + 0x14] eax
00eb7d47 call 0xe8614c
00eb7d4c jmp 0xeb7e08
00eb7d51 mov esi dword ptr [esp + 0x10]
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
