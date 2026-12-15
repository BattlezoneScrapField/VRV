# FUN_00e9b2ce (0xbb2ce)

- Ticket: T-315
- RVA: `0xbb2ce` / VA: `0xe9b2ce`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 1033 bytes, decoded 1033 bytes, 267 instructions
- Body SHA256: `5930ef846fee5345f9c6a8862e967f60c112bc6b141ee78580b461b95c76180a`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-315-0xbb2ce.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xbb2ce.txt`

<!-- procedure-contracts: 0xbb2ce -->

## Observed static contract
- Direct callees observed: 0x73a29 (__EH_prolog3_GS), 0x183bd7 (FUN_00f63bd7), 0xe8fb (FUN_00dee8fb), 0x7458d (memset), 0xbb1b6 (FUN_00e9b1b6), 0xc1e0 (FUN_00dec1e0), 0x32dd81 (FUN_0110dd81), 0x16ac31 (FUN_00f4ac31)
- Direct callers observed (1 total): 0xbb293 (unnamed)
- Branch census: `{"calls_direct": 33, "calls_indirect": 2, "jumps_conditional": 9, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: push:82, mov:67, call:35, lea:25, add:12, cmp:8, xor:6, pop:6, jl:4, jne:4, movss:4, and:3
- SSE/FPU mnemonics: movss
- Stack memory operands: 38
- Image immediates referenced: 0x111d729, 0xe53a29, 0xf63bd7, 0x118887c, 0xdee8fb, 0x1133174, 0xe5458d, 0x1133774

## Supported behavioral claims
This body a 267-instruction body over 1033 retained bytes with 1 observed direct callers. Mnemonic profile: push:82, mov:67, call:35, lea:25, add:12, cmp:8, xor:6, pop:6. Branch census: {"calls_direct": 33, "calls_indirect": 2, "jumps_conditional": 9, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x73a29 (__EH_prolog3_GS), 0x183bd7 (FUN_00f63bd7), 0xe8fb (FUN_00dee8fb), 0x7458d (memset), 0xbb1b6 (FUN_00e9b1b6), 0xc1e0 (FUN_00dec1e0). Direct callers (sample): 0xbb293 (unnamed). SSE/FPU mnemonics: movss. These are static observations from the retained linear decode of 0xbb2ce; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 267 instructions)
```asm
00e9b2ce push 0xa8
00e9b2d3 mov eax 0x111d729
00e9b2d8 call 0xe53a29
00e9b2dd mov edi ecx
00e9b2df mov dword ptr [ebp - 0xa4] edi
00e9b2e5 mov eax dword ptr [ebp + 0xc]
00e9b2e8 mov ebx dword ptr [ebp + 8]
00e9b2eb push eax
00e9b2ec push ebx
00e9b2ed mov dword ptr [ebp - 0xb4] edi
00e9b2f3 mov dword ptr [ebp - 0x98] ebx
00e9b2f9 call 0xf63bd7
00e9b2fe and dword ptr [ebp - 4] 0
00e9b302 lea ecx [edi + 0x3c30]
00e9b308 mov dword ptr [edi] 0x118887c
00e9b30e call 0xdee8fb
00e9b313 call dword ptr [0x1133174]
00e9b319 mov ecx eax
00e9b31b mov eax edi
00e9b31d and eax 0xffff0000
00e9b322 and ecx 0x6fb0
00e9b328 or ecx eax
00e9b32a lea eax [edi + 0x3928]
00e9b330 push 0x10d4
00e9b335 push 0
00e9b337 push eax
00e9b338 mov dword ptr [edi + 0x3920] ecx
00e9b33e mov dword ptr [ebp - 0x94] eax
00e9b344 call 0xe5458d
00e9b349 push 0x190
00e9b34e call dword ptr [0x1133774]
00e9b354 xor eax edi
```

## Acceptance
The per-RVA result in [acceptance-t315.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t315.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-315` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
