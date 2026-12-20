# GetNearestPerson (0xd375b)

- Ticket: T-604
- RVA: `0xd375b` / VA: `0xeb375b`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 350 bytes, decoded 350 bytes, 94 instructions
- Body SHA256: `c2d5379136b199c739ea7747233031f7191704a8dad3afe48415038b03ce8d27`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-604-0xd375b.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd375b.txt`

<!-- procedure-contracts: 0xd375b -->

## Observed static contract
- Direct callees observed: 0x74530 (__alloca_probe), 0xb37d (FUN_00deb37d), 0xabb1 (FUN_00deabb1), 0xa614c (FUN_00e8614c), 0xca1e (FUN_00deca1e), 0xca1e (FUN_00deca1e), 0xabb1 (FUN_00deabb1), 0xa611e (FUN_00e8611e)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 9, "calls_indirect": 1, "jumps_conditional": 10, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:23, call:10, movss:9, push:7, test:6, je:4, jne:4, pop:4, and:3, xor:3, lea:3, mulss:3
- SSE/FPU mnemonics: addss, comiss, minss, movss, mulss, subss
- Stack memory operands: 16
- Image immediates referenced: 0xe54530, 0x123c034, 0xdeb37d, 0xeb38a4, 0xdeabb1, 0x11fd6ac, 0xe8614c, 0xeb388c

## Supported behavioral claims
A 94-instruction body over 350 retained bytes with 0 observed direct callers. Mnemonic profile: mov:23, call:10, movss:9, push:7, test:6, je:4, jne:4, pop:4, and:3, xor:3, lea:3, mulss:3. Branch census: {"calls_direct": 9, "calls_indirect": 1, "jumps_conditional": 10, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x74530 (__alloca_probe), 0xb37d (FUN_00deb37d), 0xabb1 (FUN_00deabb1), 0xa614c (FUN_00e8614c), 0xca1e (FUN_00deca1e), 0xca1e (FUN_00deca1e). Direct callers (sample): none observed. SSE/FPU mnemonics: addss, comiss, minss, movss, mulss, subss. These are static observations from the retained linear decode of 0xd375b; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 94 instructions)
```asm
00eb375b push ebp
00eb375c mov ebp esp
00eb375e and esp 0xfffffff8
00eb3761 mov eax 0x401c
00eb3766 call 0xe54530
00eb376b mov eax dword ptr [0x123c034]
00eb3770 xor eax esp
00eb3772 mov dword ptr [esp + 0x4018] eax
00eb3779 mov ecx dword ptr [ebp + 8]
00eb377c push ebx
00eb377d push esi
00eb377e push edi
00eb377f call 0xdeb37d
00eb3784 mov edi eax
00eb3786 test edi edi
00eb3788 je 0xeb38a4
00eb378e mov ecx edi
00eb3790 call 0xdeabb1
00eb3795 movss xmm3 dword ptr [ebp + 0x10]
00eb379a lea ecx [esp + 0x18]
00eb379e minss xmm3 dword ptr [0x11fd6ac]
00eb37a6 add eax 0x30
00eb37a9 xor ebx ebx
00eb37ab mov dword ptr [esp + 0x4018] ebx
00eb37b2 mov dword ptr [esp + 0x401c] ebx
00eb37b9 mov dword ptr [esp + 0x14] eax
00eb37bd movss xmm2 dword ptr [eax + 8]
00eb37c2 movaps xmm0 xmm3
00eb37c5 movss xmm1 dword ptr [eax]
00eb37c9 mulss xmm0 xmm3
00eb37cd movss dword ptr [esp + 0xc] xmm0
00eb37d3 call 0xe8614c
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
