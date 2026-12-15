# FUN_00dee35f (0xe35f)

- Ticket: T-336
- RVA: `0xe35f` / VA: `0xdee35f`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 64 bytes, decoded 64 bytes, 21 instructions
- Body SHA256: `03cfc84513c7600c251191ab7777996eef94613e774e7d461b0862391ff0cac3`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-336-0xe35f.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xe35f.txt`

<!-- procedure-contracts: 0xe35f -->

## Observed static contract
- Direct callees observed: 0x336630 (FUN_01116630)
- Direct callers observed (5 total): 0xe3e5 (FUN_00dee3b5), 0x1b378d (FUN_00f9370c), 0x2bb53c (FUN_0109b4b0), 0x2be2b1 (FUN_0109e180), 0x2f05a7 (FUN_010d04d0)
- Branch census: `{"calls_direct": 1, "returns": 1}`
- Mnemonic profile: movups:8, mov:4, push:2, and:1, sub:1, lea:1, call:1, add:1, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 3
- Image immediates referenced: 0x1116630

## Supported behavioral claims
This body a 21-instruction body over 64 retained bytes with 5 observed direct callers. Mnemonic profile: movups:8, mov:4, push:2, and:1, sub:1, lea:1, call:1, add:1. Branch census: {"calls_direct": 1, "returns": 1}. Resolved callees (sample): 0x336630 (FUN_01116630). Direct callers (sample): 0xe3e5 (FUN_00dee3b5), 0x1b378d (FUN_00f9370c), 0x2bb53c (FUN_0109b4b0), 0x2be2b1 (FUN_0109e180), 0x2f05a7 (FUN_010d04d0). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xe35f; no runtime behavior is claimed.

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
00dee35f push ebp
00dee360 mov ebp esp
00dee362 and esp 0xfffffff0
00dee365 sub esp 0x40
00dee368 mov edx ecx
00dee36a lea ecx [esp]
00dee36d push dword ptr [ebp + 0xc]
00dee370 call 0x1116630
00dee375 mov ecx dword ptr [ebp + 8]
00dee378 add esp 4
00dee37b movups xmm0 xmmword ptr [eax]
00dee37e movups xmmword ptr [ecx] xmm0
00dee381 movups xmm0 xmmword ptr [eax + 0x10]
00dee385 movups xmmword ptr [ecx + 0x10] xmm0
00dee389 movups xmm0 xmmword ptr [eax + 0x20]
00dee38d movups xmmword ptr [ecx + 0x20] xmm0
00dee391 movups xmm0 xmmword ptr [eax + 0x30]
00dee395 movups xmmword ptr [ecx + 0x30] xmm0
00dee399 mov esp ebp
00dee39b pop ebp
00dee39c ret 8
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
