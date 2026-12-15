# FUN_00fa64cb (0x1c64cb)

- Ticket: T-307
- RVA: `0x1c64cb` / VA: `0xfa64cb`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 255 bytes, decoded 255 bytes, 72 instructions
- Body SHA256: `21418b8892d5e73e52faba79f21be889b830cd4cd00baa4893351f43cb9e9539`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-307-0x1c64cb.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1c64cb.txt`

<!-- procedure-contracts: 0x1c64cb -->

## Observed static contract
- Direct callees observed: 0x73a29 (__EH_prolog3_GS), 0x323fda (FUN_01103fda), 0xe692 (FUN_00dee692), 0x21db72 (FUN_00ffdb72), 0x16406 (FUN_00df6406), 0x32db91 (FUN_0110db91), 0x323ffe (FUN_01103ffe), 0x120ed (FUN_00df20ed)
- Direct callers observed (5 total): 0x1c8b2d (FUN_00fa8531), 0x1c8bbe (FUN_00fa8531), 0x1c9df0 (FUN_00fa9d73), 0x1cbdc5 (FUN_00fabc24), 0x1cdc29 (FUN_00fadac6)
- Branch census: `{"calls_direct": 9, "calls_indirect": 2, "jumps_conditional": 7, "returns": 1}`
- Mnemonic profile: mov:17, call:11, push:10, cmp:7, lea:7, jb:3, je:2, xor:2, inc:2, add:2, and:2, jbe:1
- SSE/FPU mnemonics: none
- Stack memory operands: 15
- Image immediates referenced: 0x1124394, 0xe53a29, 0xfa65c2, 0x1103fda, 0xfa65b0, 0xfa6519, 0xfa659f, 0xfa6527

## Supported behavioral claims
This body a 72-instruction body over 255 retained bytes with 5 observed direct callers. Mnemonic profile: mov:17, call:11, push:10, cmp:7, lea:7, jb:3, je:2, xor:2. Branch census: {"calls_direct": 9, "calls_indirect": 2, "jumps_conditional": 7, "returns": 1}. Resolved callees (sample): 0x73a29 (__EH_prolog3_GS), 0x323fda (FUN_01103fda), 0xe692 (FUN_00dee692), 0x21db72 (FUN_00ffdb72), 0x16406 (FUN_00df6406), 0x32db91 (FUN_0110db91). Direct callers (sample): 0x1c8b2d (FUN_00fa8531), 0x1c8bbe (FUN_00fa8531), 0x1c9df0 (FUN_00fa9d73), 0x1cbdc5 (FUN_00fabc24), 0x1cdc29 (FUN_00fadac6). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1c64cb; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 72 instructions)
```asm
00fa64cb push 0x128
00fa64d0 mov eax 0x1124394
00fa64d5 call 0xe53a29
00fa64da mov edi ecx
00fa64dc cmp byte ptr [edi] 0
00fa64df mov esi dword ptr [ebp + 8]
00fa64e2 je 0xfa65c2
00fa64e8 mov ecx esi
00fa64ea call 0x1103fda
00fa64ef xor ebx ebx
00fa64f1 cmp dword ptr [edi + 4] ebx
00fa64f4 jbe 0xfa65b0
00fa64fa lea eax [edi + 0x38]
00fa64fd mov dword ptr [ebp - 0x130] eax
00fa6503 cmp byte ptr [ebp + 0x10] 0
00fa6507 jne 0xfa6519
00fa6509 xor eax eax
00fa650b mov ecx ebx
00fa650d inc eax
00fa650e shl eax cl
00fa6510 test dword ptr [ebp + 0xc] eax
00fa6513 je 0xfa659f
00fa6519 lea eax [edi + 0x908]
00fa651f cmp dword ptr [eax + 0x14] 0x10
00fa6523 jb 0xfa6527
00fa6525 mov eax dword ptr [eax]
00fa6527 push ebx
00fa6528 push eax
00fa6529 lea eax [ebp - 0x114]
00fa652f push eax
00fa6530 call 0xdee692
00fa6535 mov eax dword ptr [ebp - 0x130]
```

## Acceptance
The per-RVA result in [acceptance-t307.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t307.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-307` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
