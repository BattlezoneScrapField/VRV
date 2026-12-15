# FUN_00ea4beb (0xc4beb)

- Ticket: T-299
- RVA: `0xc4beb` / VA: `0xea4beb`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 99 bytes, decoded 99 bytes, 42 instructions
- Body SHA256: `2c94aa8d41ae933feb9e32f7d70fea0f538c523a664ef0c5a3f29a8fefe64906`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-299-0xc4beb.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xc4beb.txt`

<!-- procedure-contracts: 0xc4beb -->

## Observed static contract
- Direct callees observed: 0xaa430 (FUN_00e8a430), 0x1f32e3 (FUN_00fd32e3), 0x72e4c (__security_check_cookie)
- Direct callers observed (1 total): 0xab72f (unnamed)
- Branch census: `{"calls_direct": 3, "jumps_conditional": 3, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:8, push:7, xor:5, pop:4, call:3, lea:2, cmp:2, sub:1, rep stosd:1, movss:1, comiss:1, jbe:1
- SSE/FPU mnemonics: comiss, movss
- Stack memory operands: 6
- Image immediates referenced: 0x123c034, 0xe8a430, 0xfd32e3, 0x11fd61c, 0xea4c40, 0xea4c3b, 0xea4c40, 0xea4c42

## Supported behavioral claims
This body a 42-instruction body over 99 retained bytes with 1 observed direct callers. Mnemonic profile: mov:8, push:7, xor:5, pop:4, call:3, lea:2, cmp:2, sub:1. Branch census: {"calls_direct": 3, "jumps_conditional": 3, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0xaa430 (FUN_00e8a430), 0x1f32e3 (FUN_00fd32e3), 0x72e4c (__security_check_cookie). Direct callers (sample): 0xab72f (unnamed). SSE/FPU mnemonics: comiss, movss. These are static observations from the retained linear decode of 0xc4beb; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 42 instructions)
```asm
00ea4beb push ebp
00ea4bec mov ebp esp
00ea4bee sub esp 0x28
00ea4bf1 mov eax dword ptr [0x123c034]
00ea4bf6 xor eax ebp
00ea4bf8 mov dword ptr [ebp - 4] eax
00ea4bfb push ebx
00ea4bfc push esi
00ea4bfd push edi
00ea4bfe mov esi ecx
00ea4c00 lea edi [ebp - 0x28]
00ea4c03 push 9
00ea4c05 pop ecx
00ea4c06 mov ebx edx
00ea4c08 xor eax eax
00ea4c0a rep stosd dword ptr es:[edi] eax
00ea4c0c push ebx
00ea4c0d push esi
00ea4c0e lea ecx [ebp - 0x28]
00ea4c11 call 0xe8a430
00ea4c16 mov edx ebx
00ea4c18 mov ecx esi
00ea4c1a call 0xfd32e3
00ea4c1f movss xmm1 dword ptr [0x11fd61c]
00ea4c27 comiss xmm1 xmm0
00ea4c2a pop edi
00ea4c2b pop esi
00ea4c2c pop ebx
00ea4c2d jbe 0xea4c40
00ea4c2f cmp dword ptr [ebp - 0x18] 2
00ea4c33 je 0xea4c3b
00ea4c35 cmp dword ptr [ebp - 0x18] 6
```

## Acceptance
The per-RVA result in [acceptance-t299.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t299.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-299` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
