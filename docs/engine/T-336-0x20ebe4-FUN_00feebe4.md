# FUN_00feebe4 (0x20ebe4)

- Ticket: T-336
- RVA: `0x20ebe4` / VA: `0xfeebe4`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 1059 bytes, decoded 1059 bytes, 303 instructions
- Body SHA256: `aa8937240ad6933dfb807229783a9cbb88037cb779ccdcde41efa56033f85657`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-336-0x20ebe4.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x20ebe4.txt`

<!-- procedure-contracts: 0x20ebe4 -->

## Observed static contract
- Direct callees observed: 0x20f128 (FUN_00fef128), 0x20f007 (FUN_00fef007), 0x20f128 (FUN_00fef128), 0x20f007 (FUN_00fef007), 0x20f128 (FUN_00fef128), 0x20f007 (FUN_00fef007), 0x20f128 (FUN_00fef128), 0x20f007 (FUN_00fef007)
- Direct callers observed (1 total): 0x20d141 (FUN_00fed06e)
- Branch census: `{"calls_direct": 14, "jumps_conditional": 15, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: movss:65, push:47, lea:35, mulss:24, mov:23, subss:21, call:14, comiss:14, ja:14, movaps:12, add:9, movzx:5
- SSE/FPU mnemonics: comiss, movss, mulss, subss
- Stack memory operands: 104
- Image immediates referenced: 0xfef128, 0xfef007, 0xfef000, 0xfef000, 0xfef128, 0xfef007, 0xfef000, 0xfef000

## Supported behavioral claims
This body a 303-instruction body over 1059 retained bytes with 1 observed direct callers. Mnemonic profile: movss:65, push:47, lea:35, mulss:24, mov:23, subss:21, call:14, comiss:14. Branch census: {"calls_direct": 14, "jumps_conditional": 15, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x20f128 (FUN_00fef128), 0x20f007 (FUN_00fef007), 0x20f128 (FUN_00fef128), 0x20f007 (FUN_00fef007), 0x20f128 (FUN_00fef128), 0x20f007 (FUN_00fef007). Direct callers (sample): 0x20d141 (FUN_00fed06e). SSE/FPU mnemonics: comiss, movss, mulss, subss. These are static observations from the retained linear decode of 0x20ebe4; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 303 instructions)
```asm
00feebe4 push ebp
00feebe5 mov ebp esp
00feebe7 sub esp 0x2c
00feebea push ebx
00feebeb push esi
00feebec push edi
00feebed mov edi ecx
00feebef mov ebx edx
00feebf1 mov ecx dword ptr [ebp + 8]
00feebf4 movzx eax word ptr [ecx]
00feebf7 imul esi eax 0xc
00feebfa movzx eax word ptr [ecx + 4]
00feebfe imul eax eax 0xc
00feec01 add esi ebx
00feec03 movss xmm7 dword ptr [eax + ebx]
00feec08 movss xmm6 dword ptr [eax + ebx + 4]
00feec0e movss xmm4 dword ptr [eax + ebx + 8]
00feec14 movzx eax word ptr [ecx + 2]
00feec18 subss xmm6 dword ptr [esi + 4]
00feec1d subss xmm4 dword ptr [esi + 8]
00feec22 subss xmm7 dword ptr [esi]
00feec26 imul eax eax 0xc
00feec29 movss xmm2 dword ptr [eax + ebx + 4]
00feec2f movss xmm3 dword ptr [eax + ebx + 8]
00feec35 subss xmm3 dword ptr [esi + 8]
00feec3a subss xmm2 dword ptr [esi + 4]
00feec3f movss xmm5 dword ptr [eax + ebx]
00feec44 lea eax [ebp - 0xc]
00feec47 subss xmm5 dword ptr [esi]
00feec4b push eax
00feec4c movaps xmm0 xmm3
00feec4f lea eax [ebp - 4]
```

## Acceptance
The per-RVA result in [acceptance-t336.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t336.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-336` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
