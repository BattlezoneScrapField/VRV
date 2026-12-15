# FUN_00f68ead (0x188ead)

- Ticket: T-314
- RVA: `0x188ead` / VA: `0xf68ead`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 316 bytes, decoded 316 bytes, 84 instructions
- Body SHA256: `2cc6ec582f091b84f3969f401370029e88bd6818f7cabcd657556ba63a26187f`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-314-0x188ead.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x188ead.txt`

<!-- procedure-contracts: 0x188ead -->

## Observed static contract
- Direct callees observed: 0x74530 (__alloca_probe), 0x156c88 (FUN_00f36c88), 0xabb1 (FUN_00deabb1), 0xa614c (FUN_00e8614c), 0xa611e (FUN_00e8611e), 0xabb1 (FUN_00deabb1), 0xabb1 (FUN_00deabb1), 0xa611e (FUN_00e8611e)
- Direct callers observed (1 total): 0x1887c9 (FUN_00f6861a)
- Branch census: `{"calls_direct": 10, "jumps_conditional": 9, "returns": 1}`
- Mnemonic profile: mov:19, call:10, movss:8, push:7, test:6, lea:6, jne:4, je:4, pop:3, xor:2, and:2, cmp:2
- SSE/FPU mnemonics: addss, comiss, movss, mulss, subss
- Stack memory operands: 16
- Image immediates referenced: 0xe54530, 0x123c034, 0xf36c88, 0xf68fd2, 0xdeabb1, 0x11fd5e4, 0xe8614c, 0x11fd6c8

## Supported behavioral claims
This body a 84-instruction body over 316 retained bytes with 1 observed direct callers. Mnemonic profile: mov:19, call:10, movss:8, push:7, test:6, lea:6, jne:4, je:4. Branch census: {"calls_direct": 10, "jumps_conditional": 9, "returns": 1}. Resolved callees (sample): 0x74530 (__alloca_probe), 0x156c88 (FUN_00f36c88), 0xabb1 (FUN_00deabb1), 0xa614c (FUN_00e8614c), 0xa611e (FUN_00e8611e), 0xabb1 (FUN_00deabb1). Direct callers (sample): 0x1887c9 (FUN_00f6861a). SSE/FPU mnemonics: addss, comiss, movss, mulss, subss. These are static observations from the retained linear decode of 0x188ead; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 84 instructions)
```asm
00f68ead push ebp
00f68eae mov ebp esp
00f68eb0 mov eax 0x401c
00f68eb5 call 0xe54530
00f68eba mov eax dword ptr [0x123c034]
00f68ebf xor eax ebp
00f68ec1 mov dword ptr [ebp - 4] eax
00f68ec4 push ebx
00f68ec5 push esi
00f68ec6 mov esi ecx
00f68ec8 push edi
00f68ec9 mov dword ptr [ebp - 0x4014] esi
00f68ecf mov ecx dword ptr [esi + 0x570]
00f68ed5 call 0xf36c88
00f68eda mov ebx eax
00f68edc test ebx ebx
00f68ede jne 0xf68fd2
00f68ee4 mov ecx esi
00f68ee6 call 0xdeabb1
00f68eeb and dword ptr [ebp - 0x10] ebx
00f68eee lea ecx [ebp - 0x4010]
00f68ef4 and dword ptr [ebp - 0xc] ebx
00f68ef7 movss xmm3 dword ptr [0x11fd5e4]
00f68eff movss xmm2 dword ptr [eax + 0x38]
00f68f04 movss xmm1 dword ptr [eax + 0x30]
00f68f09 call 0xe8614c
00f68f0e movss xmm0 dword ptr [0x11fd6c8]
00f68f16 lea eax [ebp - 0x401c]
00f68f1c push eax
00f68f1d lea ecx [ebp - 0x4010]
00f68f23 movss dword ptr [ebp - 0x4018] xmm0
00f68f2b call 0xe8611e
```

## Acceptance
The per-RVA result in [acceptance-t314.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t314.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-314` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
