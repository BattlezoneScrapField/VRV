# FUN_00fcffd1 (0x1effd1)

- Ticket: T-336
- RVA: `0x1effd1` / VA: `0xfcffd1`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 103 bytes, decoded 103 bytes, 31 instructions
- Body SHA256: `3d34977f8f8c11f8bcb0f42bf0eda1a592d8021b4866214a27a7daad24a897be`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-336-0x1effd1.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1effd1.txt`

<!-- procedure-contracts: 0x1effd1 -->

## Observed static contract
- Direct callees observed: 0x1f0d9d (FUN_00fd0d9d), 0xae50 (FUN_00deae50), 0x1ef645 (FUN_00fcf645), 0x1edbd5 (FUN_00fcdbd5)
- Direct callers observed (6 total): 0xf9c5 (FUN_00def9b9), 0x2f62c (FUN_00e0f626), 0x3cb7b (FUN_00e1cb6f), 0x1526f1 (FUN_00f3259d), 0x20423a (FUN_00fe41c2), 0x241b6b (FUN_01021a7d)
- Branch census: `{"calls_direct": 4, "jumps_conditional": 5, "jumps_direct": 1}`
- Mnemonic profile: mov:7, call:4, cmp:3, push:2, lea:2, test:2, je:2, xor:2, jne:2, and:1, inc:1, jb:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0x11b694c, 0xfd0d9d, 0xfcfff1, 0xdeae50, 0xfd0016, 0xfd0011, 0xfcfffd, 0xfd0025

## Supported behavioral claims
This body a 31-instruction body over 103 retained bytes with 6 observed direct callers. Mnemonic profile: mov:7, call:4, cmp:3, push:2, lea:2, test:2, je:2, xor:2. Branch census: {"calls_direct": 4, "jumps_conditional": 5, "jumps_direct": 1}. Resolved callees (sample): 0x1f0d9d (FUN_00fd0d9d), 0xae50 (FUN_00deae50), 0x1ef645 (FUN_00fcf645), 0x1edbd5 (FUN_00fcdbd5). Direct callers (sample): 0xf9c5 (FUN_00def9b9), 0x2f62c (FUN_00e0f626), 0x3cb7b (FUN_00e1cb6f), 0x1526f1 (FUN_00f3259d), 0x20423a (FUN_00fe41c2), 0x241b6b (FUN_01021a7d). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1effd1; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 31 instructions)
```asm
00fcffd1 push esi
00fcffd2 mov esi ecx
00fcffd4 mov dword ptr [esi] 0x11b694c
00fcffda call 0xfd0d9d
00fcffdf lea eax [esi + 0x3d0]
00fcffe5 mov ecx dword ptr [eax]
00fcffe7 test ecx ecx
00fcffe9 je 0xfcfff1
00fcffeb push eax
00fcffec call 0xdeae50
00fcfff1 mov ecx dword ptr [0x126ac74]
00fcfff7 xor eax eax
00fcfff9 test ecx ecx
00fcfffb je 0xfd0016
00fcfffd mov edx dword ptr [eax*4 + 0x126ac90]
00fd0004 cmp dword ptr [edx + 4] esi
00fd0007 jne 0xfd0011
00fd0009 and dword ptr [edx + 4] 0
00fd000d mov byte ptr [edx + 0x21] 1
00fd0011 inc eax
00fd0012 cmp eax ecx
00fd0014 jb 0xfcfffd
00fd0016 cmp dword ptr [0xb684bfc] esi
00fd001c jne 0xfd0025
00fd001e xor ecx ecx
00fd0020 call 0xfcf645
00fd0025 lea ecx [esi + 0x398]
00fd002b call 0xfcdbd5
00fd0030 mov ecx esi
00fd0032 pop esi
00fd0033 jmp 0xdfa4a1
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
