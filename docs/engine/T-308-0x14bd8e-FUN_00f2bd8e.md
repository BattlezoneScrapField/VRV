# FUN_00f2bd8e (0x14bd8e)

- Ticket: T-308
- RVA: `0x14bd8e` / VA: `0xf2bd8e`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 616 bytes, decoded 616 bytes, 215 instructions
- Body SHA256: `17797c54c90f96f6daa79cc23d1f922b48107620360fd407e2463eb2e2d7fee0`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-308-0x14bd8e.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x14bd8e.txt`

<!-- procedure-contracts: 0x14bd8e -->

## Observed static contract
- Direct callees observed: 0x19080 (FUN_00df9080), 0x21adf7 (FUN_00ffadf7), 0x14b77e (FUN_00f2b77e), 0x14d62d (FUN_00f2d62d), 0x1573e1 (FUN_00f373e1), 0x15cbd9 (FUN_00f3cbd9), 0x21acc5 (FUN_00ffacc5), 0x173610 (FUN_00f53610)
- Direct callers observed (1 total): 0x1759f2 (FUN_00f559d0)
- Branch census: `{"calls_direct": 9, "calls_indirect": 12, "jumps_conditional": 10, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:71, push:51, call:21, lea:14, xor:9, cmp:9, inc:5, jl:5, add:5, stosd:5, and:4, pop:4
- SSE/FPU mnemonics: none
- Stack memory operands: 39
- Image immediates referenced: 0x123c034, 0x11884d8, 0x11884cc, 0x119985c, 0xf2be1f, 0xdf9080, 0x1199868, 0xffadf7

## Supported behavioral claims
This body a 215-instruction body over 616 retained bytes with 1 observed direct callers. Mnemonic profile: mov:71, push:51, call:21, lea:14, xor:9, cmp:9, inc:5, jl:5. Branch census: {"calls_direct": 9, "calls_indirect": 12, "jumps_conditional": 10, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x19080 (FUN_00df9080), 0x21adf7 (FUN_00ffadf7), 0x14b77e (FUN_00f2b77e), 0x14d62d (FUN_00f2d62d), 0x1573e1 (FUN_00f373e1), 0x15cbd9 (FUN_00f3cbd9). Direct callers (sample): 0x1759f2 (FUN_00f559d0). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x14bd8e; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 215 instructions)
```asm
00f2bd8e push ebp
00f2bd8f mov ebp esp
00f2bd91 sub esp 0x48
00f2bd94 mov eax dword ptr [0x123c034]
00f2bd99 xor eax ebp
00f2bd9b mov dword ptr [ebp - 4] eax
00f2bd9e push ebx
00f2bd9f push esi
00f2bda0 mov esi dword ptr [ebp + 8]
00f2bda3 mov ebx ecx
00f2bda5 push edi
00f2bda6 push 0x11884d8
00f2bdab push 4
00f2bdad mov edx dword ptr [esi]
00f2bdaf lea eax [ebx + 0x880]
00f2bdb5 push eax
00f2bdb6 mov ecx esi
00f2bdb8 mov dword ptr [ebp - 0x30] ebx
00f2bdbb mov dword ptr [ebp - 0x48] esi
00f2bdbe call dword ptr [edx + 0x30]
00f2bdc1 mov edx dword ptr [esi]
00f2bdc3 lea eax [ebx + 0x888]
00f2bdc9 push 0x11884cc
00f2bdce push 1
00f2bdd0 push eax
00f2bdd1 mov ecx esi
00f2bdd3 call dword ptr [edx + 0x4c]
00f2bdd6 mov eax dword ptr [ebx + 0x87c]
00f2bddc lea ecx [ebp - 0x1c]
00f2bddf push 0x119985c
00f2bde4 mov dword ptr [ebp - 0x1c] eax
00f2bde7 mov eax dword ptr [esi]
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
