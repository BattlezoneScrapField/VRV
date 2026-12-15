# FUN_00ebf6e9 (0xdf6e9)

- Ticket: T-292
- RVA: `0xdf6e9` / VA: `0xebf6e9`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 170 bytes, decoded 170 bytes, 55 instructions
- Body SHA256: `8aa5b52b100516dae812106fa83073e451dca4d3935c2ea25e3d5f3624d20e45`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-292-0xdf6e9.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xdf6e9.txt`

<!-- procedure-contracts: 0xdf6e9 -->

## Observed static contract
- Direct callees observed: 0xe5cd4 (FUN_00ec5cd4), 0xb37d (FUN_00deb37d), 0xabb1 (FUN_00deabb1), 0xabb1 (FUN_00deabb1)
- Direct callers observed (1 total): 0xdf37e (FUN_00ebf142)
- Branch census: `{"calls_direct": 4, "jumps_conditional": 6, "jumps_direct": 3, "returns": 1}`
- Mnemonic profile: mov:14, push:5, call:4, jne:4, cmp:4, jmp:3, movss:3, pop:3, add:2, subss:2, mulss:2, test:1
- SSE/FPU mnemonics: addss, comiss, movss, mulss, subss
- Stack memory operands: 2
- Image immediates referenced: 0xec5cd4, 0xebf70a, 0xebf78b, 0xebf779, 0xebf723, 0xebf776, 0xdeb37d, 0xebf776

## Supported behavioral claims
This body a 55-instruction body over 170 retained bytes with 1 observed direct callers. Mnemonic profile: mov:14, push:5, call:4, jne:4, cmp:4, jmp:3, movss:3, pop:3. Branch census: {"calls_direct": 4, "jumps_conditional": 6, "jumps_direct": 3, "returns": 1}. Resolved callees (sample): 0xe5cd4 (FUN_00ec5cd4), 0xb37d (FUN_00deb37d), 0xabb1 (FUN_00deabb1), 0xabb1 (FUN_00deabb1). Direct callers (sample): 0xdf37e (FUN_00ebf142). SSE/FPU mnemonics: addss, comiss, movss, mulss, subss. These are static observations from the retained linear decode of 0xdf6e9; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 55 instructions)
```asm
00ebf6e9 push ebp
00ebf6ea mov ebp esp
00ebf6ec push ecx
00ebf6ed push ebx
00ebf6ee push edi
00ebf6ef mov ebx ecx
00ebf6f1 call 0xec5cd4
00ebf6f6 mov edi dword ptr [ebx + 0x98]
00ebf6fc mov dword ptr [ebp - 4] edi
00ebf6ff test edi edi
00ebf701 jne 0xebf70a
00ebf703 mov al 1
00ebf705 jmp 0xebf78b
00ebf70a push esi
00ebf70b mov esi dword ptr [edi + 4]
00ebf70e jmp 0xebf779
00ebf710 mov ecx dword ptr [esi + 4]
00ebf713 mov eax dword ptr [ecx + 0x11c]
00ebf719 cmp eax 4
00ebf71c je 0xebf723
00ebf71e cmp eax 0xc
00ebf721 jne 0xebf776
00ebf723 mov ecx dword ptr [ecx + 0x124]
00ebf729 call 0xdeb37d
00ebf72e cmp eax dword ptr [ebx + 0x14]
00ebf731 jne 0xebf776
00ebf733 mov ecx dword ptr [esi]
00ebf735 call 0xdeabb1
00ebf73a mov ecx dword ptr [ebx + 0x14]
00ebf73d lea edi [eax + 0x30]
00ebf740 call 0xdeabb1
00ebf745 movss xmm0 dword ptr [eax + 0x38]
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
