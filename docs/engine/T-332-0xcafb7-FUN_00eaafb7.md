# FUN_00eaafb7 (0xcafb7)

- Ticket: T-332
- RVA: `0xcafb7` / VA: `0xeaafb7`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 157 bytes, decoded 157 bytes, 46 instructions
- Body SHA256: `c807b3fa09177f3c3b69e3815d66915dfb9de6c51e48663ab6339f79a43a18c1`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-332-0xcafb7.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xcafb7.txt`

<!-- procedure-contracts: 0xcafb7 -->

## Observed static contract
- Direct callees observed: 0x739f5 (__EH_prolog3), 0xa10e6 (FUN_00e810e6), 0xcb054 (FUN_00eab054), 0x32c613 (FUN_0110c613), 0xabb1 (FUN_00deabb1), 0xa126f (FUN_00e8126f), 0x739be (__EH_epilog3)
- Direct callers observed (1 total): 0xe1e72 (FUN_00ec1e50)
- Branch census: `{"calls_direct": 7, "jumps_conditional": 4, "returns": 1}`
- Mnemonic profile: mov:14, call:7, push:6, je:4, test:3, and:3, xor:2, cmp:1, pop:1, rep stosd:1, lea:1, add:1
- SSE/FPU mnemonics: none
- Stack memory operands: 3
- Image immediates referenced: 0x111e315, 0xe539f5, 0xeaafe4, 0xeaafe4, 0xe810e6, 0xeab054, 0xeab04e, 0x110c613

## Supported behavioral claims
This body a 46-instruction body over 157 retained bytes with 1 observed direct callers. Mnemonic profile: mov:14, call:7, push:6, je:4, test:3, and:3, xor:2, cmp:1. Branch census: {"calls_direct": 7, "jumps_conditional": 4, "returns": 1}. Resolved callees (sample): 0x739f5 (__EH_prolog3), 0xa10e6 (FUN_00e810e6), 0xcb054 (FUN_00eab054), 0x32c613 (FUN_0110c613), 0xabb1 (FUN_00deabb1), 0xa126f (FUN_00e8126f). Direct callers (sample): 0xe1e72 (FUN_00ec1e50). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xcafb7; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 46 instructions)
```asm
00eaafb7 push 0x10
00eaafb9 mov eax 0x111e315
00eaafbe call 0xe539f5
00eaafc3 mov esi ecx
00eaafc5 cmp byte ptr [esi + 0x160] 0
00eaafcc je 0xeaafe4
00eaafce mov ecx dword ptr [esi + 0x158]
00eaafd4 test ecx ecx
00eaafd6 je 0xeaafe4
00eaafd8 call 0xe810e6
00eaafdd and dword ptr [esi + 0x158] 0
00eaafe4 push ecx
00eaafe5 mov ecx esi
00eaafe7 call 0xeab054
00eaafec test eax eax
00eaafee je 0xeab04e
00eaaff0 push 0x18
00eaaff2 mov ecx 0x1496cd8
00eaaff7 call 0x110c613
00eaaffc mov ebx eax
00eaaffe mov dword ptr [ebp - 0x10] ebx
00eab001 and dword ptr [ebp - 4] 0
00eab005 xor eax eax
00eab007 test ebx ebx
00eab009 je 0xeab02c
00eab00b push 6
00eab00d pop ecx
00eab00e mov edi ebx
00eab010 rep stosd dword ptr es:[edi] eax
00eab012 mov ecx dword ptr [esi + 0x170]
00eab018 call 0xdeabb1
00eab01d lea ecx [ebp - 0x1c]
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
