# FUN_00dfa8bf (0x1a8bf)

- Ticket: T-290
- RVA: `0x1a8bf` / VA: `0xdfa8bf`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 1172 bytes, decoded 1172 bytes, 255 instructions
- Body SHA256: `ce833bcd404590892506f1e9a135e86e00fa0bc65886557714818151e471f673`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-290-0x1a8bf.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1a8bf.txt`

<!-- procedure-contracts: 0x1a8bf -->

## Observed static contract
- Direct callees observed: 0x21af3e (FUN_00ffaf3e), 0x1ad53 (FUN_00dfad53), 0x18e55 (FUN_00df8e55), 0x1c520 (FUN_00dfc520), 0x18e55 (FUN_00df8e55), 0x1c566 (FUN_00dfc566), 0x72e4c (__security_check_cookie)
- Direct callers observed (1 total): 0x14a14e (FUN_00f2a040)
- Branch census: `{"calls_direct": 7, "jumps_conditional": 8, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:58, movss:54, addss:19, subss:15, mulss:15, push:13, lea:12, movaps:11, add:10, call:7, pop:7, and:5
- SSE/FPU mnemonics: addss, movss, mulss, subss
- Stack memory operands: 95
- Image immediates referenced: 0x123c034, 0x119e2cc, 0xffaf3e, 0x119df88, 0xdfad05, 0xdfad53, 0xdfa974, 0xdf8e55

## Supported behavioral claims
This body a 255-instruction body over 1172 retained bytes with 1 observed direct callers. Mnemonic profile: mov:58, movss:54, addss:19, subss:15, mulss:15, push:13, lea:12, movaps:11. Branch census: {"calls_direct": 7, "jumps_conditional": 8, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x21af3e (FUN_00ffaf3e), 0x1ad53 (FUN_00dfad53), 0x18e55 (FUN_00df8e55), 0x1c520 (FUN_00dfc520), 0x18e55 (FUN_00df8e55), 0x1c566 (FUN_00dfc566). Direct callers (sample): 0x14a14e (FUN_00f2a040). SSE/FPU mnemonics: addss, movss, mulss, subss. These are static observations from the retained linear decode of 0x1a8bf; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 255 instructions)
```asm
00dfa8bf push ebp
00dfa8c0 mov ebp esp
00dfa8c2 and esp 0xfffffff0
00dfa8c5 sub esp 0xe8
00dfa8cb mov eax dword ptr [0x123c034]
00dfa8d0 xor eax esp
00dfa8d2 mov dword ptr [esp + 0xe4] eax
00dfa8d9 mov eax dword ptr [ebp + 0xc]
00dfa8dc push esi
00dfa8dd push edi
00dfa8de mov edi ecx
00dfa8e0 movss dword ptr [esp + 0xc] xmm3
00dfa8e6 push eax
00dfa8e7 mov dword ptr [esp + 0x1c] edi
00dfa8eb push 0x119e2cc
00dfa8f0 mov dword ptr [esp + 0x1c] edi
00dfa8f4 mov dword ptr [esp + 0x20] edi
00dfa8f8 call 0xffaf3e
00dfa8fd movss xmm0 dword ptr [esp + 0xc]
00dfa903 mov eax dword ptr [edi + 0xf4]
00dfa909 and dword ptr [edi + 0x160] 0
00dfa910 and dword ptr [edi + 0x164] 0
00dfa917 movss dword ptr [edi + 0x168] xmm0
00dfa91f movss xmm0 dword ptr [ebp + 0x10]
00dfa924 mov dword ptr [edi] 0x119df88
00dfa92a movss dword ptr [edi + 0x16c] xmm0
00dfa932 mov esi dword ptr [eax + 0x150]
00dfa938 mov dword ptr [esp + 8] esi
00dfa93c cmp dword ptr [esi + 0x220] 4
00dfa943 jne 0xdfad05
00dfa949 push dword ptr [esi + 0x1fc]
00dfa94f lea eax [esp + 0xe0]
```

## Acceptance
The per-RVA result in [acceptance-t290.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t290.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-290` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
