# FUN_00e9bb7c (0xbbb7c)

- Ticket: T-332
- RVA: `0xbbb7c` / VA: `0xe9bb7c`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 110 bytes, decoded 110 bytes, 28 instructions
- Body SHA256: `e45ab120f50e267dfc0a9d1ac4bf31bf61105e6ccb073ef377f5cc273b1a7b09`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-332-0xbbb7c.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xbbb7c.txt`

<!-- procedure-contracts: 0xbbb7c -->

## Observed static contract
- Direct callees observed: 0x156c88 (FUN_00f36c88), 0xabb1 (FUN_00deabb1), 0x140a1d (FUN_00f20a1d)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 3, "jumps_conditional": 4, "jumps_direct": 1}`
- Mnemonic profile: mov:6, call:3, test:2, je:2, movss:2, subss:2, mulss:2, push:1, add:1, addss:1, comiss:1, jbe:1
- SSE/FPU mnemonics: addss, comiss, movss, mulss, subss
- Stack memory operands: 0
- Image immediates referenced: 0xf36c88, 0xe9bbe2, 0xe9bbe2, 0xdeabb1, 0xe9bbe2, 0xe9bbe2, 0xf20a1d, 0xea38cf

## Supported behavioral claims
This body a 28-instruction body over 110 retained bytes with 0 observed direct callers. Mnemonic profile: mov:6, call:3, test:2, je:2, movss:2, subss:2, mulss:2, push:1. Branch census: {"calls_direct": 3, "jumps_conditional": 4, "jumps_direct": 1}. Resolved callees (sample): 0x156c88 (FUN_00f36c88), 0xabb1 (FUN_00deabb1), 0x140a1d (FUN_00f20a1d). Direct callers (sample): none observed. SSE/FPU mnemonics: addss, comiss, movss, mulss, subss. These are static observations from the retained linear decode of 0xbbb7c; no runtime behavior is claimed.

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
00e9bb7c push esi
00e9bb7d mov esi ecx
00e9bb7f mov ecx dword ptr [esi + 0x124]
00e9bb85 call 0xf36c88
00e9bb8a mov ecx dword ptr [esi + 0x14]
00e9bb8d mov dword ptr [esi + 0xb4] eax
00e9bb93 test ecx ecx
00e9bb95 je 0xe9bbe2
00e9bb97 test eax eax
00e9bb99 je 0xe9bbe2
00e9bb9b call 0xdeabb1
00e9bba0 movss xmm0 dword ptr [eax + 0x38]
00e9bba5 add eax 0x30
00e9bba8 subss xmm0 dword ptr [esi + 0x16c]
00e9bbb0 movss xmm1 dword ptr [eax]
00e9bbb4 subss xmm1 dword ptr [esi + 0x164]
00e9bbbc mulss xmm0 xmm0
00e9bbc0 mulss xmm1 xmm1
00e9bbc4 addss xmm0 xmm1
00e9bbc8 comiss xmm0 dword ptr [esi + 0x170]
00e9bbcf jbe 0xe9bbe2
00e9bbd1 mov ecx dword ptr [esi + 0x14]
00e9bbd4 cmp dword ptr [ecx + 0x590] 2
00e9bbdb jne 0xe9bbe2
00e9bbdd call 0xf20a1d
00e9bbe2 mov ecx esi
00e9bbe4 pop esi
00e9bbe5 jmp 0xea38cf
```

## Acceptance
The per-RVA result in [acceptance-t332.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t332.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-332` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
