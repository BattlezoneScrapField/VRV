# FUN_00ec20fe (0xe20fe)

- Ticket: T-316
- RVA: `0xe20fe` / VA: `0xec20fe`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 232 bytes, decoded 232 bytes, 72 instructions
- Body SHA256: `e806d2e4631674cc03bf75423b09574458453b3b9a0b71ac0b39f87afbd25d14`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-316-0xe20fe.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xe20fe.txt`

<!-- procedure-contracts: 0xe20fe -->

## Observed static contract
- Direct callees observed: 0xabb1 (FUN_00deabb1), 0xabb1 (FUN_00deabb1), 0x12b76f (FUN_00f0b76f), 0xce47 (FUN_00dece47), 0xe4c8f (FUN_00ec4c8f)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 5, "jumps_conditional": 8, "jumps_direct": 3, "returns": 1}`
- Mnemonic profile: mov:19, test:9, push:6, je:6, movss:5, call:5, xor:3, jmp:3, pop:3, jne:2, subss:2, mulss:2
- SSE/FPU mnemonics: addss, comiss, movss, mulss, subss
- Stack memory operands: 4
- Image immediates referenced: 0xec218b, 0x11fd7b0, 0xec21c0, 0xec21c0, 0xdeabb1, 0xdeabb1, 0xec21c0, 0xec21e1

## Supported behavioral claims
This body a 72-instruction body over 232 retained bytes with 0 observed direct callers. Mnemonic profile: mov:19, test:9, push:6, je:6, movss:5, call:5, xor:3, jmp:3. Branch census: {"calls_direct": 5, "jumps_conditional": 8, "jumps_direct": 3, "returns": 1}. Resolved callees (sample): 0xabb1 (FUN_00deabb1), 0xabb1 (FUN_00deabb1), 0x12b76f (FUN_00f0b76f), 0xce47 (FUN_00dece47), 0xe4c8f (FUN_00ec4c8f). Direct callers (sample): none observed. SSE/FPU mnemonics: addss, comiss, movss, mulss, subss. These are static observations from the retained linear decode of 0xe20fe; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 72 instructions)
```asm
00ec20fe push ebp
00ec20ff mov ebp esp
00ec2101 push ecx
00ec2102 push ecx
00ec2103 push ebx
00ec2104 mov ebx ecx
00ec2106 push esi
00ec2107 push edi
00ec2108 mov eax dword ptr [ebx + 0x34]
00ec210b mov esi dword ptr [eax + 0x49c]
00ec2111 test esi esi
00ec2113 jne 0xec218b
00ec2115 xor edi edi
00ec2117 movss xmm0 dword ptr [0x11fd7b0]
00ec211f movss dword ptr [ebp - 4] xmm0
00ec2124 test esi esi
00ec2126 je 0xec21c0
00ec212c mov ecx dword ptr [esi + 0x50]
00ec212f mov dword ptr [ebp - 8] ecx
00ec2132 test ecx ecx
00ec2134 je 0xec21c0
00ec213a call 0xdeabb1
00ec213f mov ecx dword ptr [ebx + 0x34]
00ec2142 lea esi [eax + 0x30]
00ec2145 call 0xdeabb1
00ec214a xor ecx ecx
00ec214c movss xmm0 dword ptr [eax + 0x30]
00ec2151 movss xmm1 dword ptr [eax + 0x38]
00ec2156 subss xmm1 dword ptr [esi + 8]
00ec215b subss xmm0 dword ptr [esi]
00ec215f mov eax dword ptr [ebp - 8]
00ec2162 mulss xmm1 xmm1
```

## Acceptance
The per-RVA result in [acceptance-t316.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t316.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-316` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
