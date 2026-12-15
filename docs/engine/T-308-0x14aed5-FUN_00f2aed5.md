# FUN_00f2aed5 (0x14aed5)

- Ticket: T-308
- RVA: `0x14aed5` / VA: `0xf2aed5`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 220 bytes, decoded 220 bytes, 53 instructions
- Body SHA256: `bc81f7db369cc574a03270708a105ab4007e8db3813b72d901259e6deaf35f9c`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-308-0x14aed5.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x14aed5.txt`

<!-- procedure-contracts: 0x14aed5 -->

## Observed static contract
- Direct callees observed: 0x739f5 (__EH_prolog3), 0x16406 (FUN_00df6406), 0x205995 (FUN_00fe5995), 0x205629 (FUN_00fe5629), 0x120ed (FUN_00df20ed), 0x739be (__EH_epilog3)
- Direct callers observed (2 total): 0x1b2f0c (FUN_00f92ddf), 0x1b2fd1 (FUN_00f92ddf)
- Branch census: `{"calls_direct": 6, "jumps_conditional": 7, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:10, call:6, push:4, cmp:4, movss:3, inc:3, and:3, lea:3, comiss:2, jb:2, je:2, jne:2
- SSE/FPU mnemonics: addss, comiss, movss, subss
- Stack memory operands: 4
- Image immediates referenced: 0x1121691, 0xe539f5, 0xf2afab, 0xf2af28, 0xf2af3e, 0x123d730, 0xf2afab, 0xf2afab

## Supported behavioral claims
This body a 53-instruction body over 220 retained bytes with 2 observed direct callers. Mnemonic profile: mov:10, call:6, push:4, cmp:4, movss:3, inc:3, and:3, lea:3. Branch census: {"calls_direct": 6, "jumps_conditional": 7, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x739f5 (__EH_prolog3), 0x16406 (FUN_00df6406), 0x205995 (FUN_00fe5995), 0x205629 (FUN_00fe5629), 0x120ed (FUN_00df20ed), 0x739be (__EH_epilog3). Direct callers (sample): 0x1b2f0c (FUN_00f92ddf), 0x1b2fd1 (FUN_00f92ddf). SSE/FPU mnemonics: addss, comiss, movss, subss. These are static observations from the retained linear decode of 0x14aed5; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 53 instructions)
```asm
00f2aed5 push 0x1c
00f2aed7 mov eax 0x1121691
00f2aedc call 0xe539f5
00f2aee1 movss xmm0 dword ptr [ecx + 0x810]
00f2aee9 mov esi dword ptr [ecx + 0x478]
00f2aeef subss xmm0 xmm1
00f2aef3 xorps xmm1 xmm1
00f2aef6 comiss xmm1 xmm0
00f2aef9 movss dword ptr [ecx + 0x810] xmm0
00f2af01 jb 0xf2afab
00f2af07 addss xmm0 dword ptr [esi + 0x2754]
00f2af0f comiss xmm1 xmm0
00f2af12 movss dword ptr [ecx + 0x810] xmm0
00f2af1a jb 0xf2af28
00f2af1c mov eax dword ptr [esi + 0x2754]
00f2af22 mov dword ptr [ecx + 0x810] eax
00f2af28 mov edx dword ptr [ecx + 0x49c]
00f2af2e test edx edx
00f2af30 je 0xf2af3e
00f2af32 mov eax dword ptr [edx]
00f2af34 inc eax
00f2af35 cmp eax dword ptr [edx + 4]
00f2af38 cmovg eax dword ptr [edx + 4]
00f2af3c mov dword ptr [edx] eax
00f2af3e cmp dword ptr [0x123d730] 0
00f2af45 jne 0xf2afab
00f2af47 mov eax dword ptr [ecx + 0x2e8]
00f2af4d and eax 0xf
00f2af50 jbe 0xf2afab
00f2af52 imul eax eax 0x16c
00f2af58 cmp dword ptr [esi + 0x20cc] 0
00f2af5f je 0xf2afa5
```

## Acceptance
The per-RVA result in [acceptance-t308.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t308.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-308` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
