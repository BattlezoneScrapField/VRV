# FUN_00eaab20 (0xcab20)

- Ticket: T-505
- RVA: `0xcab20` / VA: `0xeaab20`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 74 bytes, decoded 74 bytes, 21 instructions
- Body SHA256: `8700344f7a970fdafa1bd9dcfa98c8fa83361201601f9dd67b574d86d111e5de`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-505-0xcab20.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xcab20.txt`

<!-- procedure-contracts: 0xcab20 -->

## Observed static contract
- Direct callees observed: 0x204b7d (FUN_00fe4b7d)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "jumps_conditional": 2, "returns": 1}`
- Mnemonic profile: mov:5, movaps:4, movss:3, push:1, cmp:1, jne:1, call:1, comiss:1, jbe:1, mulss:1, pop:1, ret:1
- SSE/FPU mnemonics: comiss, movss, mulss
- Stack memory operands: 1
- Image immediates referenced: 0xeaab5d, 0xfe4b7d, 0xeaab5d

## Supported behavioral claims
A 21-instruction body over 74 retained bytes with 0 observed direct callers. Mnemonic profile: mov:5, movaps:4, movss:3, push:1, cmp:1, jne:1, call:1, comiss:1, jbe:1, mulss:1, pop:1, ret:1. Branch census: {"calls_direct": 1, "jumps_conditional": 2, "returns": 1}. Resolved callees (sample): 0x204b7d (FUN_00fe4b7d). Direct callers (sample): none observed. SSE/FPU mnemonics: comiss, movss, mulss. These are static observations from the retained linear decode of 0xcab20; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 21 instructions)
```asm
00eaab20 push ebp
00eaab21 mov ebp esp
00eaab23 mov edx ecx
00eaab25 mov eax dword ptr [edx + 0x34]
00eaab28 mov eax dword ptr [eax + 0x478]
00eaab2e movss xmm2 dword ptr [eax + 0x2e74]
00eaab36 movss dword ptr [edx + 0x60] xmm2
00eaab3b movaps xmm0 xmm2
00eaab3e cmp byte ptr [eax + 0x2fc2] 0x53
00eaab45 jne 0xeaab5d
00eaab47 mov ecx dword ptr [ebp + 8]
00eaab4a call 0xfe4b7d
00eaab4f movaps xmm1 xmm0
00eaab52 movaps xmm0 xmm2
00eaab55 comiss xmm2 xmm1
00eaab58 jbe 0xeaab5d
00eaab5a movaps xmm0 xmm1
00eaab5d mulss xmm0 xmm0
00eaab61 movss dword ptr [edx + 0x60] xmm0
00eaab66 pop ebp
00eaab67 ret 4
```

## Acceptance
The per-RVA result in [acceptance-t505.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t505.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-505` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
