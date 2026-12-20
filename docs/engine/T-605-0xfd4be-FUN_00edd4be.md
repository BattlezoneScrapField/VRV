# FUN_00edd4be (0xfd4be)

- Ticket: T-605
- RVA: `0xfd4be` / VA: `0xedd4be`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 496 bytes, decoded 496 bytes, 148 instructions
- Body SHA256: `2d464ca8404de0983e63f8272fe08790f8e8c928848fe604e653aef8edac572c`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-605-0xfd4be.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xfd4be.txt`

<!-- procedure-contracts: 0xfd4be -->

## Observed static contract
- Direct callees observed: 0x2c59d0 (FUN_010a59d0), 0x2b3f80 (FUN_01093f80), 0xfd6ae (FUN_00edd6ae), 0x74575 (memcpy), 0x74575 (memcpy), 0x72e4c (__security_check_cookie), 0x73069 (FUN_00e53069), 0x7301f (FUN_00e5301f)
- Direct callers observed (3 total): 0xfc382 (FUN_00edc370), 0xfd775 (FUN_00edd74d), 0x31e33f (FUN_010fde03)
- Branch census: `{"calls_direct": 8, "calls_indirect": 9, "jumps_conditional": 9, "jumps_direct": 6, "returns": 1}`
- Mnemonic profile: mov:42, push:24, call:17, cmp:8, jmp:6, pop:6, xor:5, shl:5, jne:4, add:4, test:3, imul:3
- SSE/FPU mnemonics: addsd, movss, mulss
- Stack memory operands: 11
- Image immediates referenced: 0x123c034, 0xedd4e1, 0xedd673, 0x113363c, 0xedd682, 0xedd51e, 0xedd544, 0x11ff0c0

## Supported behavioral claims
A 148-instruction body over 496 retained bytes with 3 observed direct callers. Mnemonic profile: mov:42, push:24, call:17, cmp:8, jmp:6, pop:6, xor:5, shl:5, jne:4, add:4, test:3, imul:3. Branch census: {"calls_direct": 8, "calls_indirect": 9, "jumps_conditional": 9, "jumps_direct": 6, "returns": 1}. Resolved callees (sample): 0x2c59d0 (FUN_010a59d0), 0x2b3f80 (FUN_01093f80), 0xfd6ae (FUN_00edd6ae), 0x74575 (memcpy), 0x74575 (memcpy), 0x72e4c (__security_check_cookie). Direct callers (sample): 0xfc382 (FUN_00edc370), 0xfd775 (FUN_00edd74d), 0x31e33f (FUN_010fde03). SSE/FPU mnemonics: addsd, movss, mulss. These are static observations from the retained linear decode of 0xfd4be; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 148 instructions)
```asm
00edd4be push ebp
00edd4bf mov ebp esp
00edd4c1 sub esp 0x1c
00edd4c4 mov eax dword ptr [0x123c034]
00edd4c9 xor eax ebp
00edd4cb mov dword ptr [ebp - 4] eax
00edd4ce cmp dword ptr [0x65ff494] 0
00edd4d5 push ebx
00edd4d6 push esi
00edd4d7 push edi
00edd4d8 jne 0xedd4e1
00edd4da xor eax eax
00edd4dc jmp 0xedd673
00edd4e1 mov eax dword ptr fs:[0x2c]
00edd4e7 mov esi dword ptr [0x113363c]
00edd4ed mov ecx dword ptr [eax]
00edd4ef mov eax dword ptr [0xb6d9c8c]
00edd4f4 cmp eax dword ptr [ecx + 4]
00edd4fa jg 0xedd682
00edd500 call esi
00edd502 mov esi eax
00edd504 mov ecx esi
00edd506 sub ecx dword ptr [0xb6d9c90]
00edd50c cmp ecx 0x12c
00edd512 jbe 0xedd51e
00edd514 push ecx
00edd515 mov dword ptr [esp] 0x3e99999a
00edd51c jmp 0xedd544
00edd51e movd xmm0 ecx
00edd522 cvtdq2pd xmm0 xmm0
00edd526 shr ecx 0x1f
00edd529 push ecx
```

## Acceptance
The per-RVA result in [acceptance-t605.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t605.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-605` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
