# FUN_00f6d8ee (0x18d8ee)

- Ticket: T-436
- RVA: `0x18d8ee` / VA: `0xf6d8ee`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 341 bytes, decoded 341 bytes, 89 instructions
- Body SHA256: `f2829cb99e3acd5a3ad53766f413c0d9ab48f61cb4f52f11aff586158b4e072c`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-436-0x18d8ee.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x18d8ee.txt`

<!-- procedure-contracts: 0x18d8ee -->

## Observed static contract
- Direct callees observed: 0x147e3a (FUN_00f27e3a), 0x16b0a5 (FUN_00f4b0a5), 0x16b0a5 (FUN_00f4b0a5), 0x16b0a5 (FUN_00f4b0a5), 0x16b0a5 (FUN_00f4b0a5), 0x16b0a5 (FUN_00f4b0a5)
- Direct callers observed (4 total): 0x12d336 (FUN_00f0d323), 0x1623e3 (unnamed), 0x162413 (FUN_00f42403), 0x18d852 (unnamed)
- Branch census: `{"calls_direct": 6, "returns": 1}`
- Mnemonic profile: push:18, mov:18, movss:17, pop:9, call:6, lea:6, stosd:5, add:2, addss:2, divss:2, xor:1, movaps:1
- SSE/FPU mnemonics: addss, divss, movss
- Stack memory operands: 8
- Image immediates referenced: 0xf27e3a, 0x11a715c, 0xf4b0a5, 0xf4b0a5, 0xf4b0a5, 0xf4b0a5, 0xf4b0a5, 0x11fd0a0

## Supported behavioral claims
This body a 89-instruction body over 341 retained bytes with 4 observed direct callers. Mnemonic profile: push:18, mov:18, movss:17, pop:9, call:6, lea:6, stosd:5, add:2, addss:2, divss:2, xor:1, movaps:1. Branch census: {"calls_direct": 6, "returns": 1}. Resolved callees (sample): 0x147e3a (FUN_00f27e3a), 0x16b0a5 (FUN_00f4b0a5), 0x16b0a5 (FUN_00f4b0a5), 0x16b0a5 (FUN_00f4b0a5), 0x16b0a5 (FUN_00f4b0a5), 0x16b0a5 (FUN_00f4b0a5). Direct callers (sample): 0x12d336 (FUN_00f0d323), 0x1623e3 (unnamed), 0x162413 (FUN_00f42403), 0x18d852 (unnamed). SSE/FPU mnemonics: addss, divss, movss. These are static observations from the retained linear decode of 0x18d8ee; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 89 instructions)
```asm
00f6d8ee push ebp
00f6d8ef mov ebp esp
00f6d8f1 push ecx
00f6d8f2 push ebx
00f6d8f3 mov ebx dword ptr [ebp + 8]
00f6d8f6 push esi
00f6d8f7 push edi
00f6d8f8 push dword ptr [ebp + 0xc]
00f6d8fb mov esi ecx
00f6d8fd push ebx
00f6d8fe mov dword ptr [ebp - 4] esi
00f6d901 call 0xf27e3a
00f6d906 lea ecx [esi + 0x45c0]
00f6d90c mov dword ptr [esi] 0x11a715c
00f6d912 mov edi ecx
00f6d914 xor eax eax
00f6d916 push ecx
00f6d917 mov edx 0xe45a3c50
00f6d91c stosd dword ptr es:[edi] eax
00f6d91d stosd dword ptr es:[edi] eax
00f6d91e stosd dword ptr es:[edi] eax
00f6d91f stosd dword ptr es:[edi] eax
00f6d920 stosd dword ptr es:[edi] eax
00f6d921 movss xmm0 dword ptr [ebx + 0x45c0]
00f6d929 mov edi esi
00f6d92b movss dword ptr [esp] xmm0
00f6d930 push ecx
00f6d931 push 0x4ccd4e6
00f6d936 mov ecx dword ptr [edi + 0xac]
00f6d93c call 0xf4b0a5
00f6d941 movss xmm0 dword ptr [ebx + 0x45c4]
00f6d949 lea esi [edi + 0x45c4]
```

## Acceptance
The per-RVA result in [acceptance-t436.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t436.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-436` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
