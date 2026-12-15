# FUN_00e9cef9 (0xbcef9)

- Ticket: T-337
- RVA: `0xbcef9` / VA: `0xe9cef9`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 75 bytes, decoded 75 bytes, 23 instructions
- Body SHA256: `b05ea04c7b0d88f295674ac938ea02ba839870657dc34337722b88e1ecf3d260`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-337-0xbcef9.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xbcef9.txt`

<!-- procedure-contracts: 0xbcef9 -->

## Observed static contract
- Direct callees observed: 0xabb1 (FUN_00deabb1)
- Direct callers observed (2 total): 0xbcfab (FUN_00e9cf44), 0xbd155 (FUN_00e9cf44)
- Branch census: `{"calls_direct": 1, "jumps_conditional": 4, "returns": 2}`
- Mnemonic profile: movss:4, comiss:4, ja:4, mov:3, pop:2, ret:2, push:1, call:1, add:1, xor:1
- SSE/FPU mnemonics: comiss, movss
- Stack memory operands: 0
- Image immediates referenced: 0xdeabb1, 0xe9cf40, 0xe9cf40, 0xe9cf40, 0xe9cf40

## Supported behavioral claims
This body a 23-instruction body over 75 retained bytes with 2 observed direct callers. Mnemonic profile: movss:4, comiss:4, ja:4, mov:3, pop:2, ret:2, push:1, call:1. Branch census: {"calls_direct": 1, "jumps_conditional": 4, "returns": 2}. Resolved callees (sample): 0xabb1 (FUN_00deabb1). Direct callers (sample): 0xbcfab (FUN_00e9cf44), 0xbd155 (FUN_00e9cf44). SSE/FPU mnemonics: comiss, movss. These are static observations from the retained linear decode of 0xbcef9; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 23 instructions)
```asm
00e9cef9 push esi
00e9cefa mov esi ecx
00e9cefc mov ecx dword ptr [esi + 0x14]
00e9ceff call 0xdeabb1
00e9cf04 movss xmm0 dword ptr [esi + 0x164]
00e9cf0c add eax 0x30
00e9cf0f movss xmm1 dword ptr [eax]
00e9cf13 comiss xmm0 xmm1
00e9cf16 ja 0xe9cf40
00e9cf18 comiss xmm1 dword ptr [esi + 0x170]
00e9cf1f ja 0xe9cf40
00e9cf21 movss xmm1 dword ptr [eax + 8]
00e9cf26 movss xmm0 dword ptr [esi + 0x16c]
00e9cf2e comiss xmm0 xmm1
00e9cf31 ja 0xe9cf40
00e9cf33 comiss xmm1 dword ptr [esi + 0x178]
00e9cf3a ja 0xe9cf40
00e9cf3c mov al 1
00e9cf3e pop esi
00e9cf3f ret
00e9cf40 xor al al
00e9cf42 pop esi
00e9cf43 ret
```

## Acceptance
The per-RVA result in [acceptance-t337.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t337.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-337` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
