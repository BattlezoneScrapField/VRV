# GetCurAmmo (0xd69a3)

- Ticket: T-605
- RVA: `0xd69a3` / VA: `0xeb69a3`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 79 bytes, decoded 79 bytes, 25 instructions
- Body SHA256: `f4af38fe4ff3702bc4c67a70324c21775c4aa53be12f14b01b00c3ee3de2a62d`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-605-0xd69a3.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd69a3.txt`

<!-- procedure-contracts: 0xd69a3 -->

## Observed static contract
- Direct callees observed: 0xb37d (FUN_00deb37d)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "calls_indirect": 1, "jumps_conditional": 1, "returns": 2}`
- Mnemonic profile: mov:6, push:3, movsd:3, call:2, leave:2, ret:2, test:1, jne:1, fstp:1, movss:1, cvtps2pd:1, subsd:1
- SSE/FPU mnemonics: addsd, cvtps2pd, movsd, movss, subsd
- Stack memory operands: 5
- Image immediates referenced: 0xdeb37d, 0xeb69bd, 0x1246530, 0x1246538

## Supported behavioral claims
A 25-instruction body over 79 retained bytes with 0 observed direct callers. Mnemonic profile: mov:6, push:3, movsd:3, call:2, leave:2, ret:2, test:1, jne:1, fstp:1, movss:1, cvtps2pd:1, subsd:1. Branch census: {"calls_direct": 1, "calls_indirect": 1, "jumps_conditional": 1, "returns": 2}. Resolved callees (sample): 0xb37d (FUN_00deb37d). Direct callers (sample): none observed. SSE/FPU mnemonics: addsd, cvtps2pd, movsd, movss, subsd. These are static observations from the retained linear decode of 0xd69a3; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 25 instructions)
```asm
00eb69a3 push ebp
00eb69a4 mov ebp esp
00eb69a6 push ecx
00eb69a7 push ecx
00eb69a8 mov ecx dword ptr [ebp + 8]
00eb69ab call 0xdeb37d
00eb69b0 mov ecx eax
00eb69b2 test ecx ecx
00eb69b4 jne 0xeb69bd
00eb69b6 mov eax 0xfffffb2e
00eb69bb leave
00eb69bc ret
00eb69bd mov eax dword ptr [ecx]
00eb69bf call dword ptr [eax + 0x158]
00eb69c5 movsd xmm0 qword ptr [0x1246530]
00eb69cd fstp dword ptr [ebp - 4]
00eb69d0 movss xmm1 dword ptr [ebp - 4]
00eb69d5 cvtps2pd xmm1 xmm1
00eb69d8 subsd xmm1 xmm0
00eb69dc movsd xmm0 qword ptr [0x1246538]
00eb69e4 addsd xmm0 xmm1
00eb69e8 movsd qword ptr [ebp - 8] xmm0
00eb69ed mov eax dword ptr [ebp - 8]
00eb69f0 leave
00eb69f1 ret
```

## Acceptance
The per-RVA result in [acceptance-t605.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t605.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-605` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
