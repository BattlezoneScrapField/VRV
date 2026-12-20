# IsWithin (0xd8261)

- Ticket: T-605
- RVA: `0xd8261` / VA: `0xeb8261`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 106 bytes, decoded 106 bytes, 37 instructions
- Body SHA256: `ad65ae1988a469b87519141439452b83f1812b2c9a7536b71469fc3c24ba6a29`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-605-0xd8261.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd8261.txt`

<!-- procedure-contracts: 0xd8261 -->

## Observed static contract
- Direct callees observed: 0xb37d (FUN_00deb37d), 0xb37d (FUN_00deb37d), 0xabb1 (FUN_00deabb1), 0xabb1 (FUN_00deabb1)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 4, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:8, call:4, push:3, movss:3, pop:3, mulss:3, test:2, je:2, subss:2, lea:1, addss:1, comiss:1
- SSE/FPU mnemonics: addss, comiss, movss, mulss, subss
- Stack memory operands: 3
- Image immediates referenced: 0xdeb37d, 0xdeb37d, 0xeb82c6, 0xeb82c6, 0xdeabb1, 0xdeabb1, 0xeb82c8

## Supported behavioral claims
A 37-instruction body over 106 retained bytes with 0 observed direct callers. Mnemonic profile: mov:8, call:4, push:3, movss:3, pop:3, mulss:3, test:2, je:2, subss:2, lea:1, addss:1, comiss:1. Branch census: {"calls_direct": 4, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0xb37d (FUN_00deb37d), 0xb37d (FUN_00deb37d), 0xabb1 (FUN_00deabb1), 0xabb1 (FUN_00deabb1). Direct callers (sample): none observed. SSE/FPU mnemonics: addss, comiss, movss, mulss, subss. These are static observations from the retained linear decode of 0xd8261; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 37 instructions)
```asm
00eb8261 push ebp
00eb8262 mov ebp esp
00eb8264 mov ecx dword ptr [ebp + 8]
00eb8267 push edi
00eb8268 mov ecx dword ptr [ecx]
00eb826a call 0xdeb37d
00eb826f mov ecx dword ptr [ebp + 0xc]
00eb8272 mov edi eax
00eb8274 mov ecx dword ptr [ecx]
00eb8276 call 0xdeb37d
00eb827b test edi edi
00eb827d je 0xeb82c6
00eb827f test eax eax
00eb8281 je 0xeb82c6
00eb8283 push esi
00eb8284 mov ecx eax
00eb8286 call 0xdeabb1
00eb828b mov ecx edi
00eb828d lea esi [eax + 0x30]
00eb8290 call 0xdeabb1
00eb8295 movss xmm0 dword ptr [eax + 0x30]
00eb829a subss xmm0 dword ptr [esi]
00eb829e movss xmm1 dword ptr [eax + 0x38]
00eb82a3 subss xmm1 dword ptr [esi + 8]
00eb82a8 pop esi
00eb82a9 mulss xmm0 xmm0
00eb82ad mulss xmm1 xmm1
00eb82b1 addss xmm1 xmm0
00eb82b5 movss xmm0 dword ptr [ebp + 0x10]
00eb82ba mulss xmm0 xmm0
00eb82be comiss xmm0 xmm1
00eb82c1 seta al
```

## Acceptance
The per-RVA result in [acceptance-t605.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t605.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-605` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
