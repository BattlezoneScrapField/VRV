# GetLookFront (0xd2073)

- Ticket: T-602
- RVA: `0xd2073` / VA: `0xeb2073`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 154 bytes, decoded 154 bytes, 51 instructions
- Body SHA256: `247467faac6e69c9de4ae17a1da1412ee8c1b8e2de41eddd27693570e977838a`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-602-0xd2073.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd2073.txt`

<!-- procedure-contracts: 0xd2073 -->

## Observed static contract
- Direct callees observed: 0xb37d (FUN_00deb37d), 0x141d23 (FUN_00f21d23)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 2, "calls_indirect": 2, "jumps_conditional": 3, "jumps_direct": 2, "returns": 1}`
- Mnemonic profile: mov:24, movss:6, call:4, push:3, test:3, jne:3, jmp:2, pop:2, and:1, sub:1, lea:1, ret:1
- SSE/FPU mnemonics: movss
- Stack memory operands: 5
- Image immediates referenced: 0xdeb37d, 0xeb20b6, 0x1259650, 0x1259654, 0x1259658, 0xeb2108, 0xeb20e8, 0xeb20e8

## Supported behavioral claims
A 51-instruction body over 154 retained bytes with 0 observed direct callers. Mnemonic profile: mov:24, movss:6, call:4, push:3, test:3, jne:3, jmp:2, pop:2, and:1, sub:1, lea:1, ret:1. Branch census: {"calls_direct": 2, "calls_indirect": 2, "jumps_conditional": 3, "jumps_direct": 2, "returns": 1}. Resolved callees (sample): 0xb37d (FUN_00deb37d), 0x141d23 (FUN_00f21d23). Direct callers (sample): none observed. SSE/FPU mnemonics: movss. These are static observations from the retained linear decode of 0xd2073; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 51 instructions)
```asm
00eb2073 push ebp
00eb2074 mov ebp esp
00eb2076 and esp 0xfffffff0
00eb2079 mov ecx dword ptr [ebp + 8]
00eb207c sub esp 0x4c
00eb207f push esi
00eb2080 call 0xdeb37d
00eb2085 mov esi eax
00eb2087 test esi esi
00eb2089 jne 0xeb20b6
00eb208b mov eax dword ptr [ebp + 0xc]
00eb208e movss xmm0 dword ptr [0x1259650]
00eb2096 movss dword ptr [eax] xmm0
00eb209a movss xmm0 dword ptr [0x1259654]
00eb20a2 movss dword ptr [eax + 4] xmm0
00eb20a7 movss xmm0 dword ptr [0x1259658]
00eb20af movss dword ptr [eax + 8] xmm0
00eb20b4 jmp 0xeb2108
00eb20b6 mov eax dword ptr [esi]
00eb20b8 mov ecx esi
00eb20ba call dword ptr [eax + 0xcc]
00eb20c0 test al al
00eb20c2 jne 0xeb20e8
00eb20c4 mov eax dword ptr [esi]
00eb20c6 mov ecx esi
00eb20c8 call dword ptr [eax + 0xd4]
00eb20ce test al al
00eb20d0 jne 0xeb20e8
00eb20d2 mov ecx dword ptr [ebp + 0xc]
00eb20d5 mov eax dword ptr [esi + 0x70]
00eb20d8 mov dword ptr [ecx] eax
00eb20da mov eax dword ptr [esi + 0x74]
```

## Acceptance
The per-RVA result in [acceptance-t602.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t602.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-602` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
