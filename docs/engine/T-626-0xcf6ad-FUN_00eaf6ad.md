# FUN_00eaf6ad (0xcf6ad)

- Ticket: T-626
- RVA: `0xcf6ad` / VA: `0xeaf6ad`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 262 bytes, decoded 262 bytes, 58 instructions
- Body SHA256: `889ee2930af34e930873ce5f7ad40358cbf565bc353facc034ccdca6b7990ed5`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-626-0xcf6ad.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xcf6ad.txt`

<!-- procedure-contracts: 0xcf6ad -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (1 total): 0xcf286 (FUN_00eaf062)
- Branch census: `{"calls_indirect": 1, "jumps_conditional": 4, "jumps_direct": 3, "returns": 1}`
- Mnemonic profile: movss:14, mulss:9, mov:6, comiss:4, addss:4, jbe:3, jmp:3, movaps:3, minss:3, push:2, pop:2, call:1
- SSE/FPU mnemonics: addss, comiss, minss, movss, mulss
- Stack memory operands: 0
- Image immediates referenced: 0x11fd0ec, 0x11fd824, 0x11fd27c, 0xeaf6f0, 0xeaf785, 0x11fd804, 0xeaf738, 0xeaf73c

## Supported behavioral claims
A 58-instruction body over 262 retained bytes with 1 observed direct caller. Mnemonic profile: movss:14, mulss:9, mov:6, comiss:4, addss:4, jbe:3, jmp:3, movaps:3, minss:3, push:2, pop:2, call:1. Branch census: {"calls_indirect": 1, "jumps_conditional": 4, "jumps_direct": 3, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0xcf286 (FUN_00eaf062). SSE/FPU mnemonics: addss, comiss, minss, movss, mulss. These are static observations from the retained linear decode of 0xcf6ad; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 58 instructions)
```asm
00eaf6ad push esi
00eaf6ae push edi
00eaf6af mov edi ecx
00eaf6b1 mov esi dword ptr [edi + 0x14]
00eaf6b4 mov ecx esi
00eaf6b6 mov eax dword ptr [esi]
00eaf6b8 call dword ptr [eax + 0x88]
00eaf6be movss xmm0 dword ptr [0x11fd0ec]
00eaf6c6 mov ecx eax
00eaf6c8 comiss xmm0 dword ptr [esi + 0x36c]
00eaf6cf movss xmm2 dword ptr [0x11fd824]
00eaf6d7 movss xmm3 dword ptr [0x11fd27c]
00eaf6df jbe 0xeaf6f0
00eaf6e1 and dword ptr [esi + 0x71c] 0
00eaf6e8 xorps xmm1 xmm1
00eaf6eb jmp 0xeaf785
00eaf6f0 mov eax dword ptr [edi + 0x14]
00eaf6f3 movss xmm0 dword ptr [esi + 0x320]
00eaf6fb movss xmm4 dword ptr [0x11fd804]
00eaf703 movss xmm1 dword ptr [eax + 0x74]
00eaf708 mulss xmm1 dword ptr [esi + 0x324]
00eaf710 mulss xmm0 dword ptr [eax + 0x70]
00eaf715 addss xmm1 xmm0
00eaf719 movss xmm0 dword ptr [eax + 0x78]
00eaf71e mulss xmm0 dword ptr [esi + 0x328]
00eaf726 addss xmm1 xmm0
00eaf72a mulss xmm1 xmm4
00eaf72e comiss xmm2 xmm1
00eaf731 jbe 0xeaf738
00eaf733 movaps xmm1 xmm2
00eaf736 jmp 0xeaf73c
00eaf738 minss xmm1 xmm3
```

## Acceptance
The per-RVA result in [acceptance-t626.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t626.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-626` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
