# FUN_00f8c5cb (0x1ac5cb)

- Ticket: T-288
- RVA: `0x1ac5cb` / VA: `0xf8c5cb`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 1032 bytes, decoded 1032 bytes, 230 instructions
- Body SHA256: `ab2276ec67361e5a4b45a14d083e2ac26b7a59188639ba4501c396f95347939c`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-288-0x1ac5cb.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1ac5cb.txt`

<!-- procedure-contracts: 0x1ac5cb -->

## Observed static contract
- Direct callees observed: 0xb37d (FUN_00deb37d), 0xb37d (FUN_00deb37d), 0x21f83f (FUN_00fff83f), 0x1af974 (FUN_00f8f974), 0x1afc34 (FUN_00f8fc34), 0x1afdbd (FUN_00f8fdbd), 0xe692 (FUN_00dee692), 0x1af9af (FUN_00f8f9af)
- Direct callers observed (1 total): 0x1ade44 (FUN_00f8de23)
- Branch census: `{"calls_direct": 17, "calls_indirect": 7, "jumps_conditional": 7, "jumps_direct": 5, "returns": 1}`
- Mnemonic profile: push:40, mov:33, movss:25, call:24, lea:14, pop:12, movsd:8, add:8, cvtps2pd:7, fstp:5, je:5, jmp:5
- SSE/FPU mnemonics: addss, cvtdq2ps, cvtps2pd, cvttss2si, movsd, movss, mulss, ucomiss
- Stack memory operands: 54
- Image immediates referenced: 0x123c034, 0xdeb37d, 0xdeb37d, 0xfff83f, 0xf8f974, 0x11fd614, 0x11337d4, 0xf8c797

## Supported behavioral claims
This body a 230-instruction body over 1032 retained bytes with 1 observed direct callers. Mnemonic profile: push:40, mov:33, movss:25, call:24, lea:14, pop:12, movsd:8, add:8. Branch census: {"calls_direct": 17, "calls_indirect": 7, "jumps_conditional": 7, "jumps_direct": 5, "returns": 1}. Resolved callees (sample): 0xb37d (FUN_00deb37d), 0xb37d (FUN_00deb37d), 0x21f83f (FUN_00fff83f), 0x1af974 (FUN_00f8f974), 0x1afc34 (FUN_00f8fc34), 0x1afdbd (FUN_00f8fdbd). Direct callers (sample): 0x1ade44 (FUN_00f8de23). SSE/FPU mnemonics: addss, cvtdq2ps, cvtps2pd, cvttss2si, movsd, movss, mulss, ucomiss. These are static observations from the retained linear decode of 0x1ac5cb; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 230 instructions)
```asm
00f8c5cb push ebp
00f8c5cc mov ebp esp
00f8c5ce sub esp 0x124
00f8c5d4 mov eax dword ptr [0x123c034]
00f8c5d9 xor eax ebp
00f8c5db mov dword ptr [ebp - 4] eax
00f8c5de mov ecx dword ptr [0x1290dcc]
00f8c5e4 push ebx
00f8c5e5 push esi
00f8c5e6 push edi
00f8c5e7 call 0xdeb37d
00f8c5ec mov ecx dword ptr [0x1290db8]
00f8c5f2 mov edi eax
00f8c5f4 call 0xdeb37d
00f8c5f9 mov ecx dword ptr [0x12a2ec0]
00f8c5ff mov dword ptr [ebp - 0x120] eax
00f8c605 call 0xfff83f
00f8c60a xor cl cl
00f8c60c movsd xmm0 qword ptr [eax + 0x90]
00f8c614 cvtpd2ps xmm0 xmm0
00f8c618 movss dword ptr [ebp - 0x110] xmm0
00f8c620 call 0xf8f974
00f8c625 movss xmm0 dword ptr [ebp - 0x110]
00f8c62d mulss xmm0 dword ptr [0x11fd614]
00f8c635 mov eax dword ptr [0x126d88c]
00f8c63a push ecx
00f8c63b push ecx
00f8c63c cvtps2pd xmm0 xmm0
00f8c63f mov esi dword ptr [eax + 0x3ac]
00f8c645 sub esi dword ptr [eax + 0x3a4]
00f8c64b movsd qword ptr [esp] xmm0
00f8c650 call dword ptr [0x11337d4]
```

## Acceptance
The per-RVA result in [acceptance-t288.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t288.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-288` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
