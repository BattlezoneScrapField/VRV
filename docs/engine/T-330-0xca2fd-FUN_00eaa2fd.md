# FUN_00eaa2fd (0xca2fd)

- Ticket: T-330
- RVA: `0xca2fd` / VA: `0xeaa2fd`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 83 bytes, decoded 83 bytes, 28 instructions
- Body SHA256: `413a1343b3fcc0478e69616e48f0b6c551307c9a88c6e3ef6f4090cab487ba6e`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-330-0xca2fd.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xca2fd.txt`

<!-- procedure-contracts: 0xca2fd -->

## Observed static contract
- Direct callees observed: 0xb37d (FUN_00deb37d), 0xabb1 (FUN_00deabb1), 0xabb1 (FUN_00deabb1)
- Direct callers observed (1 total): 0xca6a9 (FUN_00eaa625)
- Branch census: `{"calls_direct": 3, "jumps_conditional": 1, "returns": 2}`
- Mnemonic profile: mov:4, call:3, pop:3, movss:3, push:2, ret:2, subss:2, mulss:2, test:1, jne:1, xor:1, lea:1
- SSE/FPU mnemonics: addss, comiss, movss, mulss, subss
- Stack memory operands: 0
- Image immediates referenced: 0xdeb37d, 0xeaa310, 0xdeabb1, 0xdeabb1

## Supported behavioral claims
This body a 28-instruction body over 83 retained bytes with 1 observed direct callers. Mnemonic profile: mov:4, call:3, pop:3, movss:3, push:2, ret:2, subss:2, mulss:2. Branch census: {"calls_direct": 3, "jumps_conditional": 1, "returns": 2}. Resolved callees (sample): 0xb37d (FUN_00deb37d), 0xabb1 (FUN_00deabb1), 0xabb1 (FUN_00deabb1). Direct callers (sample): 0xca6a9 (FUN_00eaa625). SSE/FPU mnemonics: addss, comiss, movss, mulss, subss. These are static observations from the retained linear decode of 0xca2fd; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 28 instructions)
```asm
00eaa2fd push edi
00eaa2fe mov edi ecx
00eaa300 mov ecx dword ptr [edi + 0x74]
00eaa303 call 0xdeb37d
00eaa308 test eax eax
00eaa30a jne 0xeaa310
00eaa30c xor al al
00eaa30e pop edi
00eaa30f ret
00eaa310 push esi
00eaa311 mov ecx eax
00eaa313 call 0xdeabb1
00eaa318 mov ecx dword ptr [edi + 0x34]
00eaa31b lea esi [eax + 0x30]
00eaa31e call 0xdeabb1
00eaa323 movss xmm0 dword ptr [eax + 0x30]
00eaa328 movss xmm1 dword ptr [eax + 0x38]
00eaa32d subss xmm0 dword ptr [esi]
00eaa331 subss xmm1 dword ptr [esi + 8]
00eaa336 pop esi
00eaa337 mulss xmm0 xmm0
00eaa33b mulss xmm1 xmm1
00eaa33f addss xmm1 xmm0
00eaa343 movss xmm0 dword ptr [edi + 0x60]
00eaa348 pop edi
00eaa349 comiss xmm0 xmm1
00eaa34c seta al
00eaa34f ret
```

## Acceptance
The per-RVA result in [acceptance-t330.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t330.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-330` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
