# GetMaxAmmo (0xd6954)

- Ticket: T-605
- RVA: `0xd6954` / VA: `0xeb6954`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 79 bytes, decoded 79 bytes, 25 instructions
- Body SHA256: `e06ab06b73d861f8ca728f4520f56ee5adf5e3c070b01e4cf50e2fa858e2c97a`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-605-0xd6954.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd6954.txt`

<!-- procedure-contracts: 0xd6954 -->

## Observed static contract
- Direct callees observed: 0xb37d (FUN_00deb37d)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "calls_indirect": 1, "jumps_conditional": 1, "returns": 2}`
- Mnemonic profile: mov:6, push:3, movsd:3, call:2, leave:2, ret:2, test:1, jne:1, fstp:1, movss:1, cvtps2pd:1, subsd:1
- SSE/FPU mnemonics: addsd, cvtps2pd, movsd, movss, subsd
- Stack memory operands: 5
- Image immediates referenced: 0xdeb37d, 0xeb696e, 0x1246530, 0x1246538

## Supported behavioral claims
A 25-instruction body over 79 retained bytes with 0 observed direct callers. Mnemonic profile: mov:6, push:3, movsd:3, call:2, leave:2, ret:2, test:1, jne:1, fstp:1, movss:1, cvtps2pd:1, subsd:1. Branch census: {"calls_direct": 1, "calls_indirect": 1, "jumps_conditional": 1, "returns": 2}. Resolved callees (sample): 0xb37d (FUN_00deb37d). Direct callers (sample): none observed. SSE/FPU mnemonics: addsd, cvtps2pd, movsd, movss, subsd. These are static observations from the retained linear decode of 0xd6954; no runtime behavior is claimed.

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
00eb6954 push ebp
00eb6955 mov ebp esp
00eb6957 push ecx
00eb6958 push ecx
00eb6959 mov ecx dword ptr [ebp + 8]
00eb695c call 0xdeb37d
00eb6961 mov ecx eax
00eb6963 test ecx ecx
00eb6965 jne 0xeb696e
00eb6967 mov eax 0xfffffb2e
00eb696c leave
00eb696d ret
00eb696e mov eax dword ptr [ecx]
00eb6970 call dword ptr [eax + 0x160]
00eb6976 movsd xmm0 qword ptr [0x1246530]
00eb697e fstp dword ptr [ebp - 4]
00eb6981 movss xmm1 dword ptr [ebp - 4]
00eb6986 cvtps2pd xmm1 xmm1
00eb6989 subsd xmm1 xmm0
00eb698d movsd xmm0 qword ptr [0x1246538]
00eb6995 addsd xmm0 xmm1
00eb6999 movsd qword ptr [ebp - 8] xmm0
00eb699e mov eax dword ptr [ebp - 8]
00eb69a1 leave
00eb69a2 ret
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
