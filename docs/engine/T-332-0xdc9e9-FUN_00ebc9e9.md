# FUN_00ebc9e9 (0xdc9e9)

- Ticket: T-332
- RVA: `0xdc9e9` / VA: `0xebc9e9`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 246 bytes, decoded 246 bytes, 61 instructions
- Body SHA256: `509c911bfbbcc5c1d8b4f30773446937a76da894ff778372b7c1e965b39548c0`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-332-0xdc9e9.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xdc9e9.txt`

<!-- procedure-contracts: 0xdc9e9 -->

## Observed static contract
- Direct callees observed: 0x739f5 (__EH_prolog3), 0xe6bc0 (FUN_00ec6bc0), 0xaa685 (FUN_00e8a685), 0xaa713 (FUN_00e8a713), 0xabb1 (FUN_00deabb1), 0xabb1 (FUN_00deabb1), 0x739be (__EH_epilog3)
- Direct callers observed (2 total): 0xdcd0d (unnamed), 0xdcd7b (unnamed)
- Branch census: `{"calls_direct": 7, "calls_indirect": 1, "jumps_conditional": 3, "jumps_direct": 2, "returns": 1}`
- Mnemonic profile: mov:16, call:8, push:7, movss:5, and:2, jmp:2, subss:2, mulss:2, pop:2, comiss:2, jbe:2, test:1
- SSE/FPU mnemonics: addss, comiss, cvtps2pd, movsd, movss, mulss, subss
- Stack memory operands: 9
- Image immediates referenced: 0x111ec95, 0xe539f5, 0xec6bc0, 0x118e068, 0xebca29, 0xebcad5, 0xe8a685, 0xe8a713

## Supported behavioral claims
This body a 61-instruction body over 246 retained bytes with 2 observed direct callers. Mnemonic profile: mov:16, call:8, push:7, movss:5, and:2, jmp:2, subss:2, mulss:2. Branch census: {"calls_direct": 7, "calls_indirect": 1, "jumps_conditional": 3, "jumps_direct": 2, "returns": 1}. Resolved callees (sample): 0x739f5 (__EH_prolog3), 0xe6bc0 (FUN_00ec6bc0), 0xaa685 (FUN_00e8a685), 0xaa713 (FUN_00e8a713), 0xabb1 (FUN_00deabb1), 0xabb1 (FUN_00deabb1). Direct callers (sample): 0xdcd0d (unnamed), 0xdcd7b (unnamed). SSE/FPU mnemonics: addss, comiss, cvtps2pd, movsd, movss, mulss, subss. These are static observations from the retained linear decode of 0xdc9e9; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 61 instructions)
```asm
00ebc9e9 push 4
00ebc9eb mov eax 0x111ec95
00ebc9f0 call 0xe539f5
00ebc9f5 mov edi ecx
00ebc9f7 mov dword ptr [ebp - 0x10] edi
00ebc9fa mov esi dword ptr [ebp + 0xc]
00ebc9fd push esi
00ebc9fe push dword ptr [ebp + 8]
00ebca01 call 0xec6bc0
00ebca06 and dword ptr [ebp - 4] 0
00ebca0a mov dword ptr [edi] 0x118e068
00ebca10 test esi esi
00ebca12 jne 0xebca29
00ebca14 and dword ptr [edi + 0x98] esi
00ebca1a mov dword ptr [edi + 0x12c] 0x13
00ebca24 jmp 0xebcad5
00ebca29 mov ecx esi
00ebca2b call 0xe8a685
00ebca30 push edi
00ebca31 push dword ptr [ebp + 8]
00ebca34 mov ecx eax
00ebca36 mov dword ptr [edi + 0x98] eax
00ebca3c call 0xe8a713
00ebca41 xor eax eax
00ebca43 mov ecx esi
00ebca45 inc eax
00ebca46 mov dword ptr [edi + 0x11c] eax
00ebca4c mov dword ptr [edi + 0x12c] eax
00ebca52 call 0xdeabb1
00ebca57 mov ecx dword ptr [ebp + 8]
00ebca5a lea esi [eax + 0x30]
00ebca5d call 0xdeabb1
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
