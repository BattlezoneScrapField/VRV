# FUN_00e19bfb (0x39bfb)

- Ticket: T-333
- RVA: `0x39bfb` / VA: `0xe19bfb`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 73 bytes, decoded 73 bytes, 26 instructions
- Body SHA256: `1ac1cbb8ed489f9de3426057bc159271981eb75dc4d94858ef61cb5a78b60137`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-333-0x39bfb.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x39bfb.txt`

<!-- procedure-contracts: 0x39bfb -->

## Observed static contract
- Direct callees observed: 0x73a29 (__EH_prolog3_GS), 0x39486 (FUN_00e19486), 0x739d3 (FUN_00e539d3)
- Direct callers observed (1 total): 0x39881 (FUN_00e197c2)
- Branch census: `{"calls_direct": 3, "jumps_conditional": 1, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:9, call:3, stosd:3, push:2, add:2, lea:1, xor:1, and:1, jmp:1, cmp:1, jne:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 9
- Image immediates referenced: 0x111ac83, 0xe53a29, 0xe19c35, 0xe19486, 0xe19c24, 0xe539d3

## Supported behavioral claims
This body a 26-instruction body over 73 retained bytes with 1 observed direct callers. Mnemonic profile: mov:9, call:3, stosd:3, push:2, add:2, lea:1, xor:1, and:1. Branch census: {"calls_direct": 3, "jumps_conditional": 1, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x73a29 (__EH_prolog3_GS), 0x39486 (FUN_00e19486), 0x739d3 (FUN_00e539d3). Direct callers (sample): 0x39881 (FUN_00e197c2). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x39bfb; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 26 instructions)
```asm
00e19bfb push 0x10
00e19bfd mov eax 0x111ac83
00e19c02 call 0xe53a29
00e19c07 mov esi dword ptr [ebp + 0x10]
00e19c0a lea edi [ebp - 0x1c]
00e19c0d mov ebx dword ptr [ebp + 8]
00e19c10 xor eax eax
00e19c12 stosd dword ptr es:[edi] eax
00e19c13 stosd dword ptr es:[edi] eax
00e19c14 stosd dword ptr es:[edi] eax
00e19c15 mov dword ptr [ebp - 0x1c] esi
00e19c18 mov dword ptr [ebp - 0x18] esi
00e19c1b mov dword ptr [ebp - 0x14] ecx
00e19c1e and dword ptr [ebp - 4] 0
00e19c22 jmp 0xe19c35
00e19c24 push ebx
00e19c25 mov ecx esi
00e19c27 call 0xe19486
00e19c2c add esi 0x30
00e19c2f add ebx 0x30
00e19c32 mov dword ptr [ebp - 0x18] esi
00e19c35 cmp ebx dword ptr [ebp + 0xc]
00e19c38 jne 0xe19c24
00e19c3a mov eax esi
00e19c3c call 0xe539d3
00e19c41 ret 0xc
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
