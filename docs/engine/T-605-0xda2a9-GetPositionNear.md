# GetPositionNear (0xda2a9)

- Ticket: T-605
- RVA: `0xda2a9` / VA: `0xeba2a9`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 727 bytes, decoded 727 bytes, 159 instructions
- Body SHA256: `e75a188453f68024ae19893c8d11e0b7f09f8d0344d2605ac71e4f26caa095cd`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-605-0xda2a9.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xda2a9.txt`

<!-- procedure-contracts: 0xda2a9 -->

## Observed static contract
- Direct callees observed: 0xcc6b (FUN_00decc6b), 0x222262 (FUN_01002262), 0x222262 (FUN_01002262), 0x3372a0 (FUN_011172a0), 0x33727f (FUN_0111727f), 0xcc6b (FUN_00decc6b), 0x3372a0 (FUN_011172a0), 0x33727f (FUN_0111727f)
- Direct callers observed (3 total): 0xc56ac (unnamed), 0xd4882 (BuildEmptyCraftNear), 0x14c81b (FUN_00f2c610)
- Branch census: `{"calls_direct": 9, "calls_indirect": 2, "jumps_conditional": 10, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: movss:64, call:11, addss:9, push:8, comiss:8, pop:8, mulss:7, movaps:7, mov:6, subss:5, ja:3, jae:3
- SSE/FPU mnemonics: addss, comiss, maxss, movsd, movss, mulss, subss
- Stack memory operands: 68
- Image immediates referenced: 0x11fd1d4, 0x11fd478, 0xdecc6b, 0x11fd728, 0x11fd588, 0x11fd554, 0x1002262, 0x11fd27c

## Supported behavioral claims
A 159-instruction body over 727 retained bytes with 3 observed direct callers. Mnemonic profile: movss:64, call:11, addss:9, push:8, comiss:8, pop:8, mulss:7, movaps:7, mov:6, subss:5, ja:3, jae:3. Branch census: {"calls_direct": 9, "calls_indirect": 2, "jumps_conditional": 10, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0xcc6b (FUN_00decc6b), 0x222262 (FUN_01002262), 0x222262 (FUN_01002262), 0x3372a0 (FUN_011172a0), 0x33727f (FUN_0111727f), 0xcc6b (FUN_00decc6b). Direct callers (sample): 0xc56ac (unnamed), 0xd4882 (BuildEmptyCraftNear), 0x14c81b (FUN_00f2c610). SSE/FPU mnemonics: addss, comiss, maxss, movsd, movss, mulss, subss. These are static observations from the retained linear decode of 0xda2a9; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 159 instructions)
```asm
00eba2a9 push ebp
00eba2aa mov ebp esp
00eba2ac and esp 0xfffffff8
00eba2af sub esp 0x34
00eba2b2 movss xmm0 dword ptr [ebp + 0x1c]
00eba2b7 mulss xmm0 dword ptr [0x11fd1d4]
00eba2bf push ebx
00eba2c0 movss xmm1 dword ptr [ebp + 0x14]
00eba2c5 push esi
00eba2c6 maxss xmm0 dword ptr [0x11fd478]
00eba2ce mov esi dword ptr [ebp + 8]
00eba2d1 push edi
00eba2d2 movss dword ptr [esp + 0x28] xmm0
00eba2d8 movss xmm0 dword ptr [ebp + 0xc]
00eba2dd call 0xdecc6b
00eba2e2 movss xmm1 dword ptr [0x11fd728]
00eba2ea xor ebx ebx
00eba2ec movss xmm4 dword ptr [0x1263de4]
00eba2f4 mov edi ebx
00eba2f6 movss xmm3 dword ptr [0x1263de0]
00eba2fe movss xmm2 dword ptr [0x1263dd8]
00eba306 movss dword ptr [esp + 0x24] xmm1
00eba30c movss xmm1 dword ptr [ebp + 0xc]
00eba311 movss dword ptr [ebp + 0x10] xmm0
00eba316 movss dword ptr [esi + 4] xmm0
00eba31b movss xmm0 dword ptr [ebp + 0x14]
00eba320 movss dword ptr [esi] xmm1
00eba324 movss xmm1 dword ptr [0x1263ddc]
00eba32c movss dword ptr [esi + 8] xmm0
00eba331 movss xmm0 dword ptr [0x11fd588]
00eba339 addss xmm4 xmm0
00eba33d addss xmm1 xmm0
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
