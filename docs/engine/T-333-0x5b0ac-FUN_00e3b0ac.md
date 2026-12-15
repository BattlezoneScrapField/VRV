# FUN_00e3b0ac (0x5b0ac)

- Ticket: T-333
- RVA: `0x5b0ac` / VA: `0xe3b0ac`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 107 bytes, decoded 107 bytes, 32 instructions
- Body SHA256: `496e85d0295f92dd85f606b2604c84c3e7cc028cf2118e6fe3c6f8964c60531f`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-333-0x5b0ac.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x5b0ac.txt`

<!-- procedure-contracts: 0x5b0ac -->

## Observed static contract
- Direct callees observed: 0xb4bb (FUN_00deb4bb)
- Direct callers observed (1 total): 0x5b08d (FUN_00e3af9b)
- Branch census: `{"calls_direct": 1, "jumps_conditional": 3, "jumps_direct": 2, "returns": 1}`
- Mnemonic profile: mov:5, push:2, movd:2, cvtdq2pd:2, shr:2, addsd:2, cvtpd2ps:2, cmp:2, jae:2, jmp:2, pop:2, divss:1
- SSE/FPU mnemonics: addsd, comiss, divss
- Stack memory operands: 0
- Image immediates referenced: 0x11ff0c0, 0x11ff0c0, 0xe3b115, 0xe3b0fd, 0xe3b107, 0xe3b107, 0xdeb4bb, 0xe3af62

## Supported behavioral claims
This body a 32-instruction body over 107 retained bytes with 1 observed direct callers. Mnemonic profile: mov:5, push:2, movd:2, cvtdq2pd:2, shr:2, addsd:2, cvtpd2ps:2, cmp:2. Branch census: {"calls_direct": 1, "jumps_conditional": 3, "jumps_direct": 2, "returns": 1}. Resolved callees (sample): 0xb4bb (FUN_00deb4bb). Direct callers (sample): 0x5b08d (FUN_00e3af9b). SSE/FPU mnemonics: addsd, comiss, divss. These are static observations from the retained linear decode of 0x5b0ac; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 32 instructions)
```asm
00e3b0ac push esi
00e3b0ad mov esi ecx
00e3b0af mov eax dword ptr [esi + 8]
00e3b0b2 mov edx dword ptr [esi + 0x1c]
00e3b0b5 movd xmm0 eax
00e3b0b9 cvtdq2pd xmm0 xmm0
00e3b0bd shr eax 0x1f
00e3b0c0 addsd xmm0 qword ptr [eax*8 + 0x11ff0c0]
00e3b0c9 mov eax edx
00e3b0cb shr eax 0x1f
00e3b0ce cvtpd2ps xmm1 xmm0
00e3b0d2 movd xmm0 edx
00e3b0d6 cvtdq2pd xmm0 xmm0
00e3b0da addsd xmm0 qword ptr [eax*8 + 0x11ff0c0]
00e3b0e3 cvtpd2ps xmm0 xmm0
00e3b0e7 divss xmm1 xmm0
00e3b0eb comiss xmm1 dword ptr [esi]
00e3b0ee jbe 0xe3b115
00e3b0f0 cmp edx 0x200
00e3b0f6 jae 0xe3b0fd
00e3b0f8 shl edx 3
00e3b0fb jmp 0xe3b107
00e3b0fd cmp edx 0x1fffffff
00e3b103 jae 0xe3b107
00e3b105 add edx edx
00e3b107 push edx
00e3b108 call 0xdeb4bb
00e3b10d mov ecx esi
00e3b10f pop esi
00e3b110 jmp 0xe3af62
00e3b115 pop esi
00e3b116 ret
```

## Acceptance
The per-RVA result in [acceptance-t333.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t333.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-333` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
