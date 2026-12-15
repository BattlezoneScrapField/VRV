# FUN_00eb7fc8 (0xd7fc8)

- Ticket: T-333
- RVA: `0xd7fc8` / VA: `0xeb7fc8`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 198 bytes, decoded 198 bytes, 63 instructions
- Body SHA256: `006766f51c388c23ba52c9b5ec4976db4c91fa820b97ecccce837c7fb8a9e758`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-333-0xd7fc8.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd7fc8.txt`

<!-- procedure-contracts: 0xd7fc8 -->

## Observed static contract
- Direct callees observed: 0xb37d (FUN_00deb37d), 0xabb1 (FUN_00deabb1), 0xabb1 (FUN_00deabb1)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 3, "calls_indirect": 1, "jumps_conditional": 6, "jumps_direct": 3, "returns": 1}`
- Mnemonic profile: mov:21, movss:6, push:4, call:4, test:3, je:3, jmp:3, pop:3, cmp:2, jne:2, subss:2, mulss:2
- SSE/FPU mnemonics: addss, comiss, movss, mulss, subss
- Stack memory operands: 13
- Image immediates referenced: 0xdeb37d, 0xeb808b, 0xdeabb1, 0x11fd7b0, 0xeb8079, 0xeb807c, 0xeb807c, 0xeb8076

## Supported behavioral claims
This body a 63-instruction body over 198 retained bytes with 0 observed direct callers. Mnemonic profile: mov:21, movss:6, push:4, call:4, test:3, je:3, jmp:3, pop:3. Branch census: {"calls_direct": 3, "calls_indirect": 1, "jumps_conditional": 6, "jumps_direct": 3, "returns": 1}. Resolved callees (sample): 0xb37d (FUN_00deb37d), 0xabb1 (FUN_00deabb1), 0xabb1 (FUN_00deabb1). Direct callers (sample): none observed. SSE/FPU mnemonics: addss, comiss, movss, mulss, subss. These are static observations from the retained linear decode of 0xd7fc8; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 63 instructions)
```asm
00eb7fc8 push ebp
00eb7fc9 mov ebp esp
00eb7fcb mov ecx dword ptr [ebp + 8]
00eb7fce sub esp 0x10
00eb7fd1 push ebx
00eb7fd2 call 0xdeb37d
00eb7fd7 mov ebx eax
00eb7fd9 test ebx ebx
00eb7fdb je 0xeb808b
00eb7fe1 push esi
00eb7fe2 push edi
00eb7fe3 mov ecx ebx
00eb7fe5 call 0xdeabb1
00eb7fea movss xmm0 dword ptr [0x11fd7b0]
00eb7ff2 xor ecx ecx
00eb7ff4 mov esi dword ptr [0x126d8c4]
00eb7ffa movss dword ptr [ebp - 0xc] xmm0
00eb7fff lea edx [eax + 0x30]
00eb8002 mov dword ptr [ebp - 8] ecx
00eb8005 mov dword ptr [ebp - 0x10] edx
00eb8008 mov dword ptr [ebp - 4] esi
00eb800b jmp 0xeb8079
00eb800d cmp edi ebx
00eb800f je 0xeb807c
00eb8011 test dword ptr [edi + 0x2e8] 0x400
00eb801b jne 0xeb807c
00eb801d mov eax dword ptr [edi]
00eb801f mov ecx edi
00eb8021 call dword ptr [eax + 0xcc]
00eb8027 test al al
00eb8029 je 0xeb8076
00eb802b mov ecx edi
```

## Acceptance
The per-RVA result in [acceptance-t333.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t333.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-333` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
