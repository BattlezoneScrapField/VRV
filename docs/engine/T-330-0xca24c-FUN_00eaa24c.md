# FUN_00eaa24c (0xca24c)

- Ticket: T-330
- RVA: `0xca24c` / VA: `0xeaa24c`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 177 bytes, decoded 177 bytes, 55 instructions
- Body SHA256: `43a1bab31330f237410a943e1606501b59274c5fa7a13bc09f8eb821b2503446`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-330-0xca24c.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xca24c.txt`

<!-- procedure-contracts: 0xca24c -->

## Observed static contract
- Direct callees observed: 0xb37d (FUN_00deb37d), 0xb37d (FUN_00deb37d), 0xabb1 (FUN_00deabb1), 0xabb1 (FUN_00deabb1), 0xabb1 (FUN_00deabb1), 0xabb1 (FUN_00deabb1)
- Direct callers observed (1 total): 0xca6b2 (FUN_00eaa625)
- Branch census: `{"calls_direct": 6, "jumps_conditional": 5, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:10, call:6, movss:6, subss:4, mulss:4, push:3, je:3, pop:3, test:2, lea:2, add:2, addss:2
- SSE/FPU mnemonics: addss, comiss, movss, mulss, subss
- Stack memory operands: 0
- Image immediates referenced: 0xdeb37d, 0xdeb37d, 0xeaa2f7, 0xeaa2f7, 0xeaa2f7, 0xdeabb1, 0xdeabb1, 0xeaa2f7

## Supported behavioral claims
This body a 55-instruction body over 177 retained bytes with 1 observed direct callers. Mnemonic profile: mov:10, call:6, movss:6, subss:4, mulss:4, push:3, je:3, pop:3. Branch census: {"calls_direct": 6, "jumps_conditional": 5, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0xb37d (FUN_00deb37d), 0xb37d (FUN_00deb37d), 0xabb1 (FUN_00deabb1), 0xabb1 (FUN_00deabb1), 0xabb1 (FUN_00deabb1), 0xabb1 (FUN_00deabb1). Direct callers (sample): 0xca6b2 (FUN_00eaa625). SSE/FPU mnemonics: addss, comiss, movss, mulss, subss. These are static observations from the retained linear decode of 0xca24c; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 55 instructions)
```asm
00eaa24c push ebx
00eaa24d push esi
00eaa24e push edi
00eaa24f mov edi ecx
00eaa251 mov ecx dword ptr [edi + 0x70]
00eaa254 call 0xdeb37d
00eaa259 mov ecx dword ptr [edi + 0x74]
00eaa25c mov esi eax
00eaa25e call 0xdeb37d
00eaa263 mov ebx eax
00eaa265 test esi esi
00eaa267 je 0xeaa2f7
00eaa26d test ebx ebx
00eaa26f je 0xeaa2f7
00eaa275 cmp ebx esi
00eaa277 je 0xeaa2f7
00eaa279 mov ecx esi
00eaa27b call 0xdeabb1
00eaa280 mov ecx dword ptr [edi + 0x34]
00eaa283 lea esi [eax + 0x30]
00eaa286 call 0xdeabb1
00eaa28b movss xmm1 dword ptr [eax + 0x38]
00eaa290 add eax 0x30
00eaa293 subss xmm1 dword ptr [esi + 8]
00eaa298 movss xmm0 dword ptr [eax]
00eaa29c subss xmm0 dword ptr [esi]
00eaa2a0 mulss xmm1 xmm1
00eaa2a4 mulss xmm0 xmm0
00eaa2a8 addss xmm1 xmm0
00eaa2ac movss xmm0 dword ptr [edi + 0x64]
00eaa2b1 comiss xmm0 xmm1
00eaa2b4 jbe 0xeaa2f7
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
