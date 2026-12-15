# FUN_00ebb71d (0xdb71d)

- Ticket: T-331
- RVA: `0xdb71d` / VA: `0xebb71d`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 348 bytes, decoded 348 bytes, 90 instructions
- Body SHA256: `eb2ce1cf815eb414b492f32cd37c1e772cb2f78052d4c6cd2caaf705aa60719f`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-331-0xdb71d.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xdb71d.txt`

<!-- procedure-contracts: 0xdb71d -->

## Observed static contract
- Direct callees observed: 0xe84ac (FUN_00ec84ac), 0xabb1 (FUN_00deabb1), 0xe09d (FUN_00dee09d), 0xe8aff (FUN_00ec8aff), 0xabb1 (FUN_00deabb1)
- Direct callers observed (1 total): 0xdb8d2 (FUN_00ebb879)
- Branch census: `{"calls_direct": 5, "calls_indirect": 1, "jumps_conditional": 7, "jumps_direct": 4, "returns": 1}`
- Mnemonic profile: mov:25, call:6, movsd:6, push:5, sub:4, jmp:4, movss:4, mulss:4, cmp:4, je:3, jne:3, pop:3
- SSE/FPU mnemonics: addsd, addss, comiss, cvtps2pd, movsd, movss, mulss, subsd, subss
- Stack memory operands: 8
- Image immediates referenced: 0xebb84d, 0xebb752, 0xebb874, 0xec84ac, 0xebb874, 0xdeabb1, 0x11fd730, 0xebb82e

## Supported behavioral claims
This body a 90-instruction body over 348 retained bytes with 1 observed direct callers. Mnemonic profile: mov:25, call:6, movsd:6, push:5, sub:4, jmp:4, movss:4, mulss:4. Branch census: {"calls_direct": 5, "calls_indirect": 1, "jumps_conditional": 7, "jumps_direct": 4, "returns": 1}. Resolved callees (sample): 0xe84ac (FUN_00ec84ac), 0xabb1 (FUN_00deabb1), 0xe09d (FUN_00dee09d), 0xe8aff (FUN_00ec8aff), 0xabb1 (FUN_00deabb1). Direct callers (sample): 0xdb8d2 (FUN_00ebb879). SSE/FPU mnemonics: addsd, addss, comiss, cvtps2pd, movsd, movss, mulss, subsd, subss. These are static observations from the retained linear decode of 0xdb71d; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 90 instructions)
```asm
00ebb71d push ebp
00ebb71e mov ebp esp
00ebb720 sub esp 0x14
00ebb723 push ebx
00ebb724 push esi
00ebb725 push edi
00ebb726 mov edi ecx
00ebb728 mov eax dword ptr [edi + 0x11c]
00ebb72e mov esi dword ptr [edi + 0x14]
00ebb731 sub eax 1
00ebb734 je 0xebb84d
00ebb73a sub eax 1
00ebb73d je 0xebb752
00ebb73f sub eax 6
00ebb742 jne 0xebb874
00ebb748 call 0xec84ac
00ebb74d jmp 0xebb874
00ebb752 mov ecx dword ptr [edi + 0xb4]
00ebb758 call 0xdeabb1
00ebb75d movss xmm2 dword ptr [esi + 0x80]
00ebb765 xor ebx ebx
00ebb767 movss xmm1 dword ptr [esi + 0x88]
00ebb76f movaps xmm0 xmm2
00ebb772 subss xmm0 dword ptr [eax + 0x30]
00ebb777 subss xmm1 dword ptr [eax + 0x38]
00ebb77c mulss xmm0 xmm0
00ebb780 mulss xmm1 xmm1
00ebb784 addss xmm1 xmm0
00ebb788 movss xmm0 dword ptr [0x11fd730]
00ebb790 comiss xmm0 xmm1
00ebb793 jbe 0xebb82e
00ebb799 mulss xmm2 dword ptr [0x12facd8]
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
