# FUN_00f2afb1 (0x14afb1)

- Ticket: T-308
- RVA: `0x14afb1` / VA: `0xf2afb1`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 453 bytes, decoded 453 bytes, 112 instructions
- Body SHA256: `62d07ef8e8159cb80e7d90f4d68d5d20509860a230950b7c67b10c5eba056319`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-308-0x14afb1.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x14afb1.txt`

<!-- procedure-contracts: 0x14afb1 -->

## Observed static contract
- Direct callees observed: 0x74530 (__alloca_probe), 0x32dd81 (FUN_0110dd81), 0x2b9c50 (FUN_01099c50), 0xa614c (FUN_00e8614c), 0xca1e (FUN_00deca1e), 0xabb1 (FUN_00deabb1), 0xa611e (FUN_00e8611e), 0x131981 (FUN_00f11981)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 9, "jumps_conditional": 12, "jumps_direct": 3, "returns": 1}`
- Mnemonic profile: mov:22, push:10, movss:10, call:9, and:7, jne:7, pop:6, cmp:5, test:5, mulss:4, xor:3, je:3
- SSE/FPU mnemonics: addss, comiss, movss, mulss, subss
- Stack memory operands: 18
- Image immediates referenced: 0xe54530, 0x123c034, 0xf2b02c, 0xf2b02c, 0x119e530, 0x110dd81, 0x1099c50, 0xf2b02c

## Supported behavioral claims
This body a 112-instruction body over 453 retained bytes with 0 observed direct callers. Mnemonic profile: mov:22, push:10, movss:10, call:9, and:7, jne:7, pop:6, cmp:5. Branch census: {"calls_direct": 9, "jumps_conditional": 12, "jumps_direct": 3, "returns": 1}. Resolved callees (sample): 0x74530 (__alloca_probe), 0x32dd81 (FUN_0110dd81), 0x2b9c50 (FUN_01099c50), 0xa614c (FUN_00e8614c), 0xca1e (FUN_00deca1e), 0xabb1 (FUN_00deabb1). Direct callers (sample): none observed. SSE/FPU mnemonics: addss, comiss, movss, mulss, subss. These are static observations from the retained linear decode of 0x14afb1; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 112 instructions)
```asm
00f2afb1 push ebp
00f2afb2 mov ebp esp
00f2afb4 and esp 0xfffffff8
00f2afb7 mov eax 0x4024
00f2afbc call 0xe54530
00f2afc1 mov eax dword ptr [0x123c034]
00f2afc6 xor eax esp
00f2afc8 mov dword ptr [esp + 0x4020] eax
00f2afcf mov eax dword ptr [ebp + 8]
00f2afd2 push ebx
00f2afd3 push esi
00f2afd4 mov esi ecx
00f2afd6 mov dword ptr [esp + 0x18] eax
00f2afda xor ebx ebx
00f2afdc inc ebx
00f2afdd push edi
00f2afde cmp byte ptr [esi + 0x815] 0
00f2afe5 mov edi dword ptr [esi + 0x478]
00f2afeb jne 0xf2b02c
00f2afed test byte ptr [esi + 0x24c] bl
00f2aff3 jne 0xf2b02c
00f2aff5 push 0
00f2aff7 push 0x119e530
00f2affc mov byte ptr [esi + 0x815] bl
00f2b002 call 0x110dd81
00f2b007 pop ecx
00f2b008 pop ecx
00f2b009 push eax
00f2b00a mov ecx esi
00f2b00c call 0x1099c50
00f2b011 test al al
00f2b013 je 0xf2b02c
```

## Acceptance
The per-RVA result in [acceptance-t308.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t308.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-308` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
