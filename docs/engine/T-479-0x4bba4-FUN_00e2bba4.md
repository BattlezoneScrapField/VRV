# FUN_00e2bba4 (0x4bba4)

- Ticket: T-479
- RVA: `0x4bba4` / VA: `0xe2bba4`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 388 bytes, decoded 388 bytes, 135 instructions
- Body SHA256: `b770d658fde7ad2fc0b22d8c91c8e45c1caf3a02898487badb499e9a89d6dbda`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-479-0x4bba4.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x4bba4.txt`

<!-- procedure-contracts: 0x4bba4 -->

## Observed static contract
- Direct callees observed: 0x2938e3 (FUN_010738e3), 0x2939f5 (FUN_010739f5), 0x4aa25 (FUN_00e2aa25), 0x4aa25 (FUN_00e2aa25), 0x47644 (FUN_00e27644), 0x29369e (FUN_0107369e), 0x2938fe (FUN_010738fe), 0x72e4c (__security_check_cookie)
- Direct callers observed (2 total): 0x2ad3b4 (FUN_0108d353), 0x2aed2a (FUN_0108eb68)
- Branch census: `{"calls_direct": 8, "jumps_conditional": 7, "returns": 1}`
- Mnemonic profile: mov:49, push:17, lea:14, call:8, add:8, sub:6, cmp:6, pop:5, xor:4, je:3, inc:3, shl:2
- SSE/FPU mnemonics: none
- Stack memory operands: 39
- Image immediates referenced: 0x111b119, 0x123c034, 0x10738e3, 0xe2bc7c, 0xe2bc77, 0x10739f5, 0xe2aa25, 0xe2bc6e

## Supported behavioral claims
A 135-instruction body over 388 retained bytes with 2 observed direct callers. Mnemonic profile: mov:49, push:17, lea:14, call:8, add:8, sub:6, cmp:6, pop:5, xor:4, je:3, inc:3, shl:2. Branch census: {"calls_direct": 8, "jumps_conditional": 7, "returns": 1}. Resolved callees (sample): 0x2938e3 (FUN_010738e3), 0x2939f5 (FUN_010739f5), 0x4aa25 (FUN_00e2aa25), 0x4aa25 (FUN_00e2aa25), 0x47644 (FUN_00e27644), 0x29369e (FUN_0107369e). Direct callers (sample): 0x2ad3b4 (FUN_0108d353), 0x2aed2a (FUN_0108eb68). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x4bba4; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 135 instructions)
```asm
00e2bba4 push ebp
00e2bba5 lea ebp [esp - 0x118]
00e2bbac sub esp 0x118
00e2bbb2 push -1
00e2bbb4 push 0x111b119
00e2bbb9 mov eax dword ptr fs:[0]
00e2bbbf push eax
00e2bbc0 sub esp 0x18
00e2bbc3 mov eax dword ptr [0x123c034]
00e2bbc8 xor eax ebp
00e2bbca mov dword ptr [ebp + 0x114] eax
00e2bbd0 push ebx
00e2bbd1 push esi
00e2bbd2 push edi
00e2bbd3 push eax
00e2bbd4 lea eax [ebp - 0xc]
00e2bbd7 mov dword ptr fs:[0] eax
00e2bbdd mov ebx ecx
00e2bbdf mov edx dword ptr [ebp + 0x120]
00e2bbe5 lea ecx [ebp]
00e2bbe8 mov dword ptr [ebp - 0x20] edx
00e2bbeb call 0x10738e3
00e2bbf0 xor edi edi
00e2bbf2 mov dword ptr [ebp - 4] edi
00e2bbf5 mov dword ptr [ebp - 0x1c] edi
00e2bbf8 mov dword ptr [ebp - 0x14] edi
00e2bbfb cmp dword ptr [ebx + 4] edi
00e2bbfe jbe 0xe2bc7c
00e2bc00 push 0x51
00e2bc02 pop ecx
00e2bc03 mov dword ptr [ebp - 0x18] ecx
00e2bc06 cmp ecx dword ptr [ebp + 0x124]
```

## Acceptance
The per-RVA result in [acceptance-t479.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t479.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-479` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
