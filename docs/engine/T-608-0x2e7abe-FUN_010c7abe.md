# FUN_010c7abe (0x2e7abe)

- Ticket: T-608
- RVA: `0x2e7abe` / VA: `0x10c7abe`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 384 bytes, decoded 384 bytes, 123 instructions
- Body SHA256: `0a9949be67227be08d2c62ee1e993f79ca95a1d89329ae52532797ee409eed9f`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-608-0x2e7abe.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x2e7abe.txt`

<!-- procedure-contracts: 0x2e7abe -->

## Observed static contract
- Direct callees observed: 0x527a6 (FUN_00e327a6), 0x7458d (memset), 0x527a6 (FUN_00e327a6), 0x527a6 (FUN_00e327a6), 0x527a6 (FUN_00e327a6), 0x527a6 (FUN_00e327a6), 0x527a6 (FUN_00e327a6), 0x527a6 (FUN_00e327a6)
- Direct callers observed (1 total): 0x2e7525 (FUN_010c73c7)
- Branch census: `{"calls_direct": 12, "calls_indirect": 6, "jumps_conditional": 3, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:32, push:25, call:18, lea:14, pop:8, add:7, and:3, xor:3, cmp:2, sub:1, ja:1, test:1
- SSE/FPU mnemonics: cvtdq2ps, movss
- Stack memory operands: 21
- Image immediates referenced: 0x123c034, 0x113336c, 0xe327a6, 0x10c7c0f, 0x10c7bf8, 0x10c7b14, 0xe5458d, 0x1133298

## Supported behavioral claims
A 123-instruction body over 384 retained bytes with 1 observed direct caller. Mnemonic profile: mov:32, push:25, call:18, lea:14, pop:8, add:7, and:3, xor:3, cmp:2, sub:1, ja:1, test:1. Branch census: {"calls_direct": 12, "calls_indirect": 6, "jumps_conditional": 3, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x527a6 (FUN_00e327a6), 0x7458d (memset), 0x527a6 (FUN_00e327a6), 0x527a6 (FUN_00e327a6), 0x527a6 (FUN_00e327a6), 0x527a6 (FUN_00e327a6). Direct callers (sample): 0x2e7525 (FUN_010c73c7). SSE/FPU mnemonics: cvtdq2ps, movss. These are static observations from the retained linear decode of 0x2e7abe; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 123 instructions)
```asm
010c7abe push ebp
010c7abf mov ebp esp
010c7ac1 and esp 0xfffffff8
010c7ac4 sub esp 0x1c
010c7ac7 mov eax dword ptr [0x123c034]
010c7acc xor eax esp
010c7ace mov dword ptr [esp + 0x18] eax
010c7ad2 push ebx
010c7ad3 push esi
010c7ad4 push edi
010c7ad5 lea eax [esp + 0x18]
010c7ad9 mov edi edx
010c7adb push eax
010c7adc mov ebx ecx
010c7ade call dword ptr [0x113336c]
010c7ae4 lea edx [esp + 0xf]
010c7ae8 mov ecx eax
010c7aea call 0xe327a6
010c7aef mov esi dword ptr [esp + 0x18]
010c7af3 cmp esi 0x200
010c7af9 ja 0x10c7c0f
010c7aff and dword ptr [esp + 0x10] 0
010c7b04 test esi esi
010c7b06 je 0x10c7bf8
010c7b0c xor esi esi
010c7b0e jmp 0x10c7b14
010c7b10 mov esi dword ptr [esp + 0x14]
010c7b14 mov eax dword ptr [edi + 0xc]
010c7b17 push 0x30
010c7b19 add eax esi
010c7b1b push 0
010c7b1d push eax
```

## Acceptance
The per-RVA result in [acceptance-t608.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t608.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-608` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
