# FUN_00ed1fe9 (0xf1fe9)

- Ticket: T-331
- RVA: `0xf1fe9` / VA: `0xed1fe9`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 530 bytes, decoded 530 bytes, 152 instructions
- Body SHA256: `64b21774dfd998909697ddab80dae2c017c4a1757152192a9ea1d0d92c85e5e5`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-331-0xf1fe9.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xf1fe9.txt`

<!-- procedure-contracts: 0xf1fe9 -->

## Observed static contract
- Direct callees observed: 0xeff9d (FUN_00ecff9d), 0x72e4c (__security_check_cookie)
- Direct callers observed (2 total): 0xef3d1 (FUN_00ecf38e), 0xf1f8b (FUN_00ed1e19)
- Branch census: `{"calls_direct": 2, "calls_indirect": 9, "jumps_conditional": 10, "jumps_direct": 2, "returns": 1}`
- Mnemonic profile: push:40, mov:24, movss:12, call:11, pop:8, test:6, je:5, cmp:5, mulss:5, xor:3, js:3, jmp:2
- SSE/FPU mnemonics: addss, cvtdq2ps, cvtps2pd, divss, minss, movsd, movss, mulss
- Stack memory operands: 24
- Image immediates referenced: 0x123c034, 0x1246afc, 0xed2028, 0xed2026, 0xed2013, 0xed2028, 0xed21ec, 0xed21ec

## Supported behavioral claims
This body a 152-instruction body over 530 retained bytes with 2 observed direct callers. Mnemonic profile: push:40, mov:24, movss:12, call:11, pop:8, test:6, je:5, cmp:5. Branch census: {"calls_direct": 2, "calls_indirect": 9, "jumps_conditional": 10, "jumps_direct": 2, "returns": 1}. Resolved callees (sample): 0xeff9d (FUN_00ecff9d), 0x72e4c (__security_check_cookie). Direct callers (sample): 0xef3d1 (FUN_00ecf38e), 0xf1f8b (FUN_00ed1e19). SSE/FPU mnemonics: addss, cvtdq2ps, cvtps2pd, divss, minss, movsd, movss, mulss. These are static observations from the retained linear decode of 0xf1fe9; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 152 instructions)
```asm
00ed1fe9 push ebp
00ed1fea mov ebp esp
00ed1fec sub esp 0x24
00ed1fef mov eax dword ptr [0x123c034]
00ed1ff4 xor eax ebp
00ed1ff6 mov dword ptr [ebp - 4] eax
00ed1ff9 mov eax dword ptr [0x1246afc]
00ed1ffe xor edx edx
00ed2000 push ebx
00ed2001 push esi
00ed2002 mov esi dword ptr [0x126ac74]
00ed2008 push edi
00ed2009 or edi 0xffffffff
00ed200c mov dword ptr [ebp - 0x20] eax
00ed200f test esi esi
00ed2011 je 0xed2028
00ed2013 mov eax dword ptr [edx*4 + 0x126ac90]
00ed201a cmp dword ptr [eax + 0x1c] ecx
00ed201d je 0xed2026
00ed201f inc edx
00ed2020 cmp edx esi
00ed2022 jb 0xed2013
00ed2024 jmp 0xed2028
00ed2026 mov edi edx
00ed2028 test ecx ecx
00ed202a js 0xed21ec
00ed2030 cmp ecx 0x3c
00ed2033 jae 0xed21ec
00ed2039 mov esi dword ptr [ecx*4 + 0x14b4520]
00ed2040 test esi esi
00ed2042 je 0xed21ec
00ed2048 cmp byte ptr [0x14b4742] 0
```

## Acceptance
The per-RVA result in [acceptance-t331.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t331.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-331` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
