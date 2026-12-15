# FUN_00f2e5bc (0x14e5bc)

- Ticket: T-336
- RVA: `0x14e5bc` / VA: `0xf2e5bc`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 431 bytes, decoded 431 bytes, 111 instructions
- Body SHA256: `926a685d5cc1741f4e7527b7edede57d728c138b9e2044ab88bb14aa4d943d3e`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-336-0x14e5bc.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x14e5bc.txt`

<!-- procedure-contracts: 0x14e5bc -->

## Observed static contract
- Direct callees observed: 0x173d30 (FUN_00f53d30), 0x7458d (memset), 0x7458d (memset), 0x7458d (memset), 0x7458d (memset), 0x7458d (memset), 0x14dc4c (FUN_00f2dc4c), 0x7458d (memset)
- Direct callers observed (2 total): 0x3fed (unnamed), 0x175ebe (FUN_00f55ea6)
- Branch census: `{"calls_direct": 8, "calls_indirect": 2, "jumps_conditional": 2, "returns": 1}`
- Mnemonic profile: mov:43, push:30, call:10, lea:5, xor:5, and:4, pop:3, add:2, inc:2, cmp:2, jl:2, or:1
- SSE/FPU mnemonics: none
- Stack memory operands: 19
- Image immediates referenced: 0xf53d30, 0x119ebb8, 0x1133174, 0xe5458d, 0xe5458d, 0xe5458d, 0xe5458d, 0xe5458d

## Supported behavioral claims
This body a 111-instruction body over 431 retained bytes with 2 observed direct callers. Mnemonic profile: mov:43, push:30, call:10, lea:5, xor:5, and:4, pop:3, add:2. Branch census: {"calls_direct": 8, "calls_indirect": 2, "jumps_conditional": 2, "returns": 1}. Resolved callees (sample): 0x173d30 (FUN_00f53d30), 0x7458d (memset), 0x7458d (memset), 0x7458d (memset), 0x7458d (memset), 0x7458d (memset). Direct callers (sample): 0x3fed (unnamed), 0x175ebe (FUN_00f55ea6). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x14e5bc; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 111 instructions)
```asm
00f2e5bc push ebp
00f2e5bd mov ebp esp
00f2e5bf push ecx
00f2e5c0 push ebx
00f2e5c1 push esi
00f2e5c2 push edi
00f2e5c3 push ecx
00f2e5c4 push dword ptr [ebp + 0xc]
00f2e5c7 mov edi ecx
00f2e5c9 push dword ptr [ebp + 8]
00f2e5cc mov dword ptr [ebp - 4] edi
00f2e5cf call 0xf53d30
00f2e5d4 mov dword ptr [edi] 0x119ebb8
00f2e5da call dword ptr [0x1133174]
00f2e5e0 mov ecx edi
00f2e5e2 lea esi [edi + 0x2b98]
00f2e5e8 push 0xcf4
00f2e5ed and eax 0x73f4
00f2e5f2 and ecx 0xffff0000
00f2e5f8 xor ebx ebx
00f2e5fa or eax ecx
00f2e5fc push ebx
00f2e5fd push esi
00f2e5fe mov dword ptr [edi + 0x2b90] eax
00f2e604 call 0xe5458d
00f2e609 push 0x280
00f2e60e push ebx
00f2e60f push esi
00f2e610 mov dword ptr [edi + 0x16d0] 2
00f2e61a mov byte ptr [edi + 0x16de] 1
00f2e621 call 0xe5458d
00f2e626 push 0x124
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
