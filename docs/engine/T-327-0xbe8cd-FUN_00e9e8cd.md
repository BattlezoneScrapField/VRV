# FUN_00e9e8cd (0xbe8cd)

- Ticket: T-327
- RVA: `0xbe8cd` / VA: `0xe9e8cd`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 400 bytes, decoded 400 bytes, 94 instructions
- Body SHA256: `72a22a15ec410b588c77530a9320a587583f2b5b6f9e542fd1bd6d4fa13ee1fd`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-327-0xbe8cd.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xbe8cd.txt`

<!-- procedure-contracts: 0xbe8cd -->

## Observed static contract
- Direct callees observed: 0x21e843 (FUN_00ffe843), 0x21e7a7 (FUN_00ffe7a7), 0x336630 (FUN_01116630), 0x32d6a8 (FUN_0110d6a8), 0x270a63 (FUN_01050a63), 0x72e4c (__security_check_cookie)
- Direct callers observed (3 total): 0xbe3ae (FUN_00e9e327), 0xbee94 (FUN_00e9ee7f), 0x1a4710 (FUN_00f84648)
- Branch census: `{"calls_direct": 6, "jumps_conditional": 5, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:20, movups:16, movss:12, push:9, call:6, lea:5, pop:5, test:3, add:3, sub:2, xor:2, je:2
- SSE/FPU mnemonics: addss, movss
- Stack memory operands: 14
- Image immediates referenced: 0x123c034, 0xffe843, 0xe9e9dc, 0xe9e9dc, 0xe9e94e, 0x11fd344, 0xe9e941, 0xffe7a7

## Supported behavioral claims
This body a 94-instruction body over 400 retained bytes with 3 observed direct callers. Mnemonic profile: mov:20, movups:16, movss:12, push:9, call:6, lea:5, pop:5, test:3. Branch census: {"calls_direct": 6, "jumps_conditional": 5, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x21e843 (FUN_00ffe843), 0x21e7a7 (FUN_00ffe7a7), 0x336630 (FUN_01116630), 0x32d6a8 (FUN_0110d6a8), 0x270a63 (FUN_01050a63), 0x72e4c (__security_check_cookie). Direct callers (sample): 0xbe3ae (FUN_00e9e327), 0xbee94 (FUN_00e9ee7f), 0x1a4710 (FUN_00f84648). SSE/FPU mnemonics: addss, movss. These are static observations from the retained linear decode of 0xbe8cd; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 94 instructions)
```asm
00e9e8cd push ebp
00e9e8ce mov ebp esp
00e9e8d0 and esp 0xfffffff0
00e9e8d3 sub esp 0xa8
00e9e8d9 mov eax dword ptr [0x123c034]
00e9e8de xor eax esp
00e9e8e0 mov dword ptr [esp + 0xa4] eax
00e9e8e7 mov eax dword ptr [ebp + 0xc]
00e9e8ea mov edx dword ptr [ebp + 8]
00e9e8ed push esi
00e9e8ee push edi
00e9e8ef mov esi ecx
00e9e8f1 lea ecx [esp + 0x60]
00e9e8f5 push eax
00e9e8f6 call 0xffe843
00e9e8fb lea edi [esi + 0x950]
00e9e901 pop ecx
00e9e902 movups xmm0 xmmword ptr [eax]
00e9e905 movups xmmword ptr [edi] xmm0
00e9e908 movups xmm0 xmmword ptr [eax + 0x10]
00e9e90c movups xmmword ptr [edi + 0x10] xmm0
00e9e910 movups xmm0 xmmword ptr [eax + 0x20]
00e9e914 movups xmmword ptr [edi + 0x20] xmm0
00e9e918 movups xmm0 xmmword ptr [eax + 0x30]
00e9e91c movups xmmword ptr [edi + 0x30] xmm0
00e9e920 mov eax dword ptr [esi + 0x49c]
00e9e926 test eax eax
00e9e928 je 0xe9e9dc
00e9e92e mov al byte ptr [eax + 0x1d]
00e9e931 test al al
00e9e933 je 0xe9e9dc
00e9e939 xorps xmm1 xmm1
```

## Acceptance
The per-RVA result in [acceptance-t327.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t327.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-327` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
