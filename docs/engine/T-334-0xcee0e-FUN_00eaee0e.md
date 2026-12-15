# FUN_00eaee0e (0xcee0e)

- Ticket: T-334
- RVA: `0xcee0e` / VA: `0xeaee0e`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 125 bytes, decoded 125 bytes, 32 instructions
- Body SHA256: `3a12e9c3be15ba2e6775c20a98f78703990fe473c007e00fa3aacc3a022d0aff`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-334-0xcee0e.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xcee0e.txt`

<!-- procedure-contracts: 0xcee0e -->

## Observed static contract
- Direct callees observed: 0xe8d2c (FUN_00ec8d2c), 0xabb1 (FUN_00deabb1), 0x1bc372 (FUN_00f9c372)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 3, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: movss:7, mov:4, push:3, call:3, mulss:3, addss:3, lea:2, pop:2, sub:1, cmp:1, jne:1, leave:1
- SSE/FPU mnemonics: addss, movss, mulss
- Stack memory operands: 4
- Image immediates referenced: 0xec8d2c, 0xeaee88, 0xdeabb1, 0x11fd5c0, 0x124a48c, 0xf9c372

## Supported behavioral claims
This body a 32-instruction body over 125 retained bytes with 0 observed direct callers. Mnemonic profile: movss:7, mov:4, push:3, call:3, mulss:3, addss:3, lea:2, pop:2. Branch census: {"calls_direct": 3, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0xe8d2c (FUN_00ec8d2c), 0xabb1 (FUN_00deabb1), 0x1bc372 (FUN_00f9c372). Direct callers (sample): none observed. SSE/FPU mnemonics: addss, movss, mulss. These are static observations from the retained linear decode of 0xcee0e; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 32 instructions)
```asm
00eaee0e push ebp
00eaee0f mov ebp esp
00eaee11 sub esp 0xc
00eaee14 push esi
00eaee15 mov esi ecx
00eaee17 call 0xec8d2c
00eaee1c cmp dword ptr [esi + 0x11c] 2
00eaee23 jne 0xeaee88
00eaee25 mov ecx dword ptr [esi + 0xb4]
00eaee2b call 0xdeabb1
00eaee30 movss xmm1 dword ptr [0x11fd5c0]
00eaee38 lea edx [ebp - 0xc]
00eaee3b push dword ptr [0x124a48c]
00eaee41 lea ecx [eax + 0x30]
00eaee44 mov eax dword ptr [esi + 0xb4]
00eaee4a movss xmm0 dword ptr [eax + 0x70]
00eaee4f mulss xmm0 xmm1
00eaee53 addss xmm0 dword ptr [ecx]
00eaee57 movss dword ptr [ebp - 0xc] xmm0
00eaee5c movss xmm0 dword ptr [eax + 0x74]
00eaee61 mulss xmm0 xmm1
00eaee65 addss xmm0 dword ptr [ecx + 4]
00eaee6a movss dword ptr [ebp - 8] xmm0
00eaee6f movss xmm0 dword ptr [eax + 0x78]
00eaee74 mulss xmm0 xmm1
00eaee78 addss xmm0 dword ptr [ecx + 8]
00eaee7d movss dword ptr [ebp - 4] xmm0
00eaee82 call 0xf9c372
00eaee87 pop ecx
00eaee88 pop esi
00eaee89 leave
00eaee8a ret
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
