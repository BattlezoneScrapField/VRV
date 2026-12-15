# FUN_00eaecdb (0xcecdb)

- Ticket: T-334
- RVA: `0xcecdb` / VA: `0xeaecdb`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 150 bytes, decoded 150 bytes, 49 instructions
- Body SHA256: `540266cf0ed7a00474e769030cb11330a29fbe7448d4711e3f713c97b696f15b`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-334-0xcecdb.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xcecdb.txt`

<!-- procedure-contracts: 0xcecdb -->

## Observed static contract
- Direct callees observed: 0xabb1 (FUN_00deabb1), 0xabb1 (FUN_00deabb1)
- Direct callers observed (1 total): 0xceca1 (unnamed)
- Branch census: `{"calls_direct": 2, "jumps_conditional": 3, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:15, movss:6, push:4, cmp:3, pop:3, call:2, subss:2, mulss:2, sub:1, xor:1, je:1, lea:1
- SSE/FPU mnemonics: addss, comiss, movss, mulss, subss
- Stack memory operands: 9
- Image immediates referenced: 0x11fd7b0, 0xeaed64, 0xdeabb1, 0xdeabb1, 0xeaed59, 0xeaed5c, 0xeaed0a

## Supported behavioral claims
This body a 49-instruction body over 150 retained bytes with 1 observed direct callers. Mnemonic profile: mov:15, movss:6, push:4, cmp:3, pop:3, call:2, subss:2, mulss:2. Branch census: {"calls_direct": 2, "jumps_conditional": 3, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0xabb1 (FUN_00deabb1), 0xabb1 (FUN_00deabb1). Direct callers (sample): 0xceca1 (unnamed). SSE/FPU mnemonics: addss, comiss, movss, mulss, subss. These are static observations from the retained linear decode of 0xcecdb; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 49 instructions)
```asm
00eaecdb push ebp
00eaecdc mov ebp esp
00eaecde sub esp 0xc
00eaece1 movss xmm1 dword ptr [0x11fd7b0]
00eaece9 mov eax ecx
00eaeceb push ebx
00eaecec mov dword ptr [ebp - 0xc] eax
00eaecef xor ecx ecx
00eaecf1 push esi
00eaecf2 mov ebx dword ptr [eax + 0x9c]
00eaecf8 movss dword ptr [ebp - 4] xmm1
00eaecfd mov dword ptr [ebp - 8] ecx
00eaed00 mov eax dword ptr [ebx + 8]
00eaed03 mov esi dword ptr [eax]
00eaed05 cmp esi eax
00eaed07 je 0xeaed64
00eaed09 push edi
00eaed0a mov ecx dword ptr [esi + 8]
00eaed0d call 0xdeabb1
00eaed12 lea edi [eax + 0x30]
00eaed15 mov eax dword ptr [ebp - 0xc]
00eaed18 mov ecx dword ptr [eax + 0xb4]
00eaed1e call 0xdeabb1
00eaed23 movss xmm0 dword ptr [eax + 0x30]
00eaed28 movss xmm1 dword ptr [eax + 0x38]
00eaed2d subss xmm0 dword ptr [edi]
00eaed31 subss xmm1 dword ptr [edi + 8]
00eaed36 mulss xmm0 xmm0
00eaed3a mulss xmm1 xmm1
00eaed3e addss xmm1 xmm0
00eaed42 movss xmm0 dword ptr [ebp - 4]
00eaed47 comiss xmm0 xmm1
```

## Acceptance
The per-RVA result in [acceptance-t334.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t334.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-334` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
