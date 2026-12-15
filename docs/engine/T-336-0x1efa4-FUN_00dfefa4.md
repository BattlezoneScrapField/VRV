# FUN_00dfefa4 (0x1efa4)

- Ticket: T-336
- RVA: `0x1efa4` / VA: `0xdfefa4`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 144 bytes, decoded 144 bytes, 53 instructions
- Body SHA256: `041ab42d4bd456774bd1cca9de028d684d1f09165b06912a147d0772d399411d`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-336-0x1efa4.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1efa4.txt`

<!-- procedure-contracts: 0x1efa4 -->

## Observed static contract
- Direct callees observed: 0xb4bb (FUN_00deb4bb), 0x1ebf1 (FUN_00dfebf1)
- Direct callers observed (1 total): 0x1ecec (FUN_00dfebf1)
- Branch census: `{"calls_direct": 2, "jumps_conditional": 5, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: push:10, mov:10, cmp:4, pop:3, movd:2, cvtdq2pd:2, shr:2, addsd:2, cvtpd2ps:2, jae:2, call:2, lea:2
- SSE/FPU mnemonics: addsd, comiss, divss
- Stack memory operands: 1
- Image immediates referenced: 0x11ff0c0, 0x11ff0c0, 0xdff031, 0xdfeffa, 0xdff004, 0xdff004, 0xdeb4bb, 0xdff031

## Supported behavioral claims
This body a 53-instruction body over 144 retained bytes with 1 observed direct callers. Mnemonic profile: push:10, mov:10, cmp:4, pop:3, movd:2, cvtdq2pd:2, shr:2, addsd:2. Branch census: {"calls_direct": 2, "jumps_conditional": 5, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0xb4bb (FUN_00deb4bb), 0x1ebf1 (FUN_00dfebf1). Direct callers (sample): 0x1ecec (FUN_00dfebf1). SSE/FPU mnemonics: addsd, comiss, divss. These are static observations from the retained linear decode of 0x1efa4; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 53 instructions)
```asm
00dfefa4 push ebp
00dfefa5 mov ebp esp
00dfefa7 push ecx
00dfefa8 push ecx
00dfefa9 push ebx
00dfefaa mov ebx ecx
00dfefac mov eax dword ptr [ebx + 8]
00dfefaf mov edx dword ptr [ebx + 0x1c]
00dfefb2 movd xmm0 eax
00dfefb6 cvtdq2pd xmm0 xmm0
00dfefba shr eax 0x1f
00dfefbd addsd xmm0 qword ptr [eax*8 + 0x11ff0c0]
00dfefc6 mov eax edx
00dfefc8 shr eax 0x1f
00dfefcb cvtpd2ps xmm1 xmm0
00dfefcf movd xmm0 edx
00dfefd3 cvtdq2pd xmm0 xmm0
00dfefd7 addsd xmm0 qword ptr [eax*8 + 0x11ff0c0]
00dfefe0 cvtpd2ps xmm0 xmm0
00dfefe4 divss xmm1 xmm0
00dfefe8 comiss xmm1 dword ptr [ebx]
00dfefeb jbe 0xdff031
00dfefed cmp edx 0x200
00dfeff3 jae 0xdfeffa
00dfeff5 shl edx 3
00dfeff8 jmp 0xdff004
00dfeffa cmp edx 0x1fffffff
00dff000 jae 0xdff004
00dff002 add edx edx
00dff004 push edx
00dff005 call 0xdeb4bb
00dff00a mov eax dword ptr [ebx + 4]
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
