# FUN_00ebf5c4 (0xdf5c4)

- Ticket: T-292
- RVA: `0xdf5c4` / VA: `0xebf5c4`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 194 bytes, decoded 194 bytes, 64 instructions
- Body SHA256: `ce65c88d0ad11470f1044792a1eaa98a922eea3d6421cb8160624633159395ae`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-292-0xdf5c4.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xdf5c4.txt`

<!-- procedure-contracts: 0xdf5c4 -->

## Observed static contract
- Direct callees observed: 0xe5f77 (FUN_00ec5f77), 0xb37d (FUN_00deb37d), 0xabb1 (FUN_00deabb1)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 3, "jumps_conditional": 8, "jumps_direct": 4, "returns": 1}`
- Mnemonic profile: mov:21, pop:11, cmp:7, je:6, jmp:4, push:3, call:3, movss:2, jle:2, xor:1, lea:1, rep stosd:1
- SSE/FPU mnemonics: movss
- Stack memory operands: 0
- Image immediates referenced: 0xebf67d, 0xebf64c, 0xebf615, 0xebf637, 0xebf618, 0xebf615, 0xebf64c, 0xec5f77

## Supported behavioral claims
This body a 64-instruction body over 194 retained bytes with 0 observed direct callers. Mnemonic profile: mov:21, pop:11, cmp:7, je:6, jmp:4, push:3, call:3, movss:2. Branch census: {"calls_direct": 3, "jumps_conditional": 8, "jumps_direct": 4, "returns": 1}. Resolved callees (sample): 0xe5f77 (FUN_00ec5f77), 0xb37d (FUN_00deb37d), 0xabb1 (FUN_00deabb1). Direct callers (sample): none observed. SSE/FPU mnemonics: movss. These are static observations from the retained linear decode of 0xdf5c4; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 64 instructions)
```asm
00ebf5c4 push esi
00ebf5c5 mov esi ecx
00ebf5c7 xor eax eax
00ebf5c9 push edi
00ebf5ca push 6
00ebf5cc pop ecx
00ebf5cd mov edx dword ptr [esi + 0x14]
00ebf5d0 movss xmm0 dword ptr [edx + 0x714]
00ebf5d8 lea edi [edx + 0x710]
00ebf5de rep stosd dword ptr es:[edi] eax
00ebf5e0 movss dword ptr [edx + 0x714] xmm0
00ebf5e8 mov eax dword ptr [esi + 0x11c]
00ebf5ee cmp eax 1
00ebf5f1 je 0xebf67d
00ebf5f7 cmp eax 2
00ebf5fa je 0xebf64c
00ebf5fc cmp eax 3
00ebf5ff je 0xebf615
00ebf601 cmp eax 4
00ebf604 je 0xebf637
00ebf606 cmp eax 5
00ebf609 je 0xebf618
00ebf60b cmp eax 0xa
00ebf60e jle 0xebf615
00ebf610 cmp eax 0xc
00ebf613 jle 0xebf64c
00ebf615 pop edi
00ebf616 pop esi
00ebf617 ret
00ebf618 mov eax dword ptr [0x12a8e18]
00ebf61d mov ecx esi
00ebf61f mov eax dword ptr [eax + 0x60]
```

## Acceptance
The per-RVA result in [acceptance-t292.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t292.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-292` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
