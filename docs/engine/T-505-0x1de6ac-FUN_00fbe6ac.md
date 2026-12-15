# FUN_00fbe6ac (0x1de6ac)

- Ticket: T-505
- RVA: `0x1de6ac` / VA: `0xfbe6ac`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 53 bytes, decoded 53 bytes, 21 instructions
- Body SHA256: `9e93fce09a01de7897f12933754726383d2a94e099d11a598eb3827b5e770ed0`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-505-0x1de6ac.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1de6ac.txt`

<!-- procedure-contracts: 0x1de6ac -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (10 total): 0x152e84 (FUN_00f32e20), 0x152e96 (FUN_00f32e20), 0x1b278c (FUN_00f92776), 0x1d24bc (FUN_00fb24ae), 0x1d390b (FUN_00fb3901), 0x1d39c1 (FUN_00fb39a1), 0x1d5dcc (FUN_00fb5dcc), 0x1d5e09 (FUN_00fb5dcc)
- Branch census: `{"jumps_conditional": 3, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:4, push:2, add:2, cmp:2, pop:2, xor:1, test:1, jle:1, movzx:1, je:1, inc:1, jl:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xfbe6d5, 0xfbe6dd, 0xfbe6c3, 0xfbe6da

## Supported behavioral claims
A 21-instruction body over 53 retained bytes with 10 observed direct callers. Mnemonic profile: mov:4, push:2, add:2, cmp:2, pop:2, xor:1, test:1, jle:1, movzx:1, je:1, inc:1, jl:1. Branch census: {"jumps_conditional": 3, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0x152e84 (FUN_00f32e20), 0x152e96 (FUN_00f32e20), 0x1b278c (FUN_00f92776), 0x1d24bc (FUN_00fb24ae), 0x1d390b (FUN_00fb3901), 0x1d39c1 (FUN_00fb39a1). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1de6ac; no runtime behavior is claimed.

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
00fbe6ac push esi
00fbe6ad push edi
00fbe6ae mov edi dword ptr [0x129aa58]
00fbe6b4 xor edx edx
00fbe6b6 test edi edi
00fbe6b8 jle 0xfbe6d5
00fbe6ba mov esi dword ptr [0x129aa54]
00fbe6c0 add esi 0x12
00fbe6c3 movzx eax byte ptr [esi]
00fbe6c6 cmp eax ecx
00fbe6c8 je 0xfbe6dd
00fbe6ca inc edx
00fbe6cb add esi 0xf70
00fbe6d1 cmp edx edi
00fbe6d3 jl 0xfbe6c3
00fbe6d5 mov eax 0xa5a5a5a5
00fbe6da pop edi
00fbe6db pop esi
00fbe6dc ret
00fbe6dd mov eax edx
00fbe6df jmp 0xfbe6da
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
