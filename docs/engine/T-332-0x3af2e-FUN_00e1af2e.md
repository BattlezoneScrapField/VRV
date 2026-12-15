# FUN_00e1af2e (0x3af2e)

- Ticket: T-332
- RVA: `0x3af2e` / VA: `0xe1af2e`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 144 bytes, decoded 144 bytes, 53 instructions
- Body SHA256: `baf98f6db5c991f23a5da9a28a5cf1960a44452c333cd29e111f20f3cd0f4178`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-332-0x3af2e.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x3af2e.txt`

<!-- procedure-contracts: 0x3af2e -->

## Observed static contract
- Direct callees observed: 0xb4bb (FUN_00deb4bb), 0x3ae54 (FUN_00e1ae54)
- Direct callers observed (1 total): 0x3aefd (FUN_00e1ae54)
- Branch census: `{"calls_direct": 2, "jumps_conditional": 5, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: push:10, mov:10, cmp:4, pop:3, movd:2, cvtdq2pd:2, shr:2, addsd:2, cvtpd2ps:2, jae:2, call:2, lea:2
- SSE/FPU mnemonics: addsd, comiss, divss
- Stack memory operands: 1
- Image immediates referenced: 0x11ff0c0, 0x11ff0c0, 0xe1afbb, 0xe1af84, 0xe1af8e, 0xe1af8e, 0xdeb4bb, 0xe1afbb

## Supported behavioral claims
This body a 53-instruction body over 144 retained bytes with 1 observed direct callers. Mnemonic profile: push:10, mov:10, cmp:4, pop:3, movd:2, cvtdq2pd:2, shr:2, addsd:2. Branch census: {"calls_direct": 2, "jumps_conditional": 5, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0xb4bb (FUN_00deb4bb), 0x3ae54 (FUN_00e1ae54). Direct callers (sample): 0x3aefd (FUN_00e1ae54). SSE/FPU mnemonics: addsd, comiss, divss. These are static observations from the retained linear decode of 0x3af2e; no runtime behavior is claimed.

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
00e1af2e push ebp
00e1af2f mov ebp esp
00e1af31 push ecx
00e1af32 push ecx
00e1af33 push ebx
00e1af34 mov ebx ecx
00e1af36 mov eax dword ptr [ebx + 8]
00e1af39 mov edx dword ptr [ebx + 0x1c]
00e1af3c movd xmm0 eax
00e1af40 cvtdq2pd xmm0 xmm0
00e1af44 shr eax 0x1f
00e1af47 addsd xmm0 qword ptr [eax*8 + 0x11ff0c0]
00e1af50 mov eax edx
00e1af52 shr eax 0x1f
00e1af55 cvtpd2ps xmm1 xmm0
00e1af59 movd xmm0 edx
00e1af5d cvtdq2pd xmm0 xmm0
00e1af61 addsd xmm0 qword ptr [eax*8 + 0x11ff0c0]
00e1af6a cvtpd2ps xmm0 xmm0
00e1af6e divss xmm1 xmm0
00e1af72 comiss xmm1 dword ptr [ebx]
00e1af75 jbe 0xe1afbb
00e1af77 cmp edx 0x200
00e1af7d jae 0xe1af84
00e1af7f shl edx 3
00e1af82 jmp 0xe1af8e
00e1af84 cmp edx 0x1fffffff
00e1af8a jae 0xe1af8e
00e1af8c add edx edx
00e1af8e push edx
00e1af8f call 0xdeb4bb
00e1af94 mov eax dword ptr [ebx + 4]
```

## Acceptance
The per-RVA result in [acceptance-t332.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t332.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-332` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
