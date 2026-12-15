# FUN_00e9da1d (0xbda1d)

- Ticket: T-336
- RVA: `0xbda1d` / VA: `0xe9da1d`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 353 bytes, decoded 353 bytes, 94 instructions
- Body SHA256: `26860424258490b813298e8e6c41184392a76bdf5b7fe0cb699783ecb38ef0b6`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-336-0xbda1d.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xbda1d.txt`

<!-- procedure-contracts: 0xbda1d -->

## Observed static contract
- Direct callees observed: 0xb37d (FUN_00deb37d), 0xa1bb7 (FUN_00e81bb7), 0xbd8c3 (FUN_00e9d8c3), 0xabb1 (FUN_00deabb1), 0xabb1 (FUN_00deabb1), 0xabb1 (FUN_00deabb1), 0xabb1 (FUN_00deabb1), 0xe8aff (FUN_00ec8aff)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 8, "jumps_conditional": 7, "jumps_direct": 4, "returns": 1}`
- Mnemonic profile: mov:25, movss:9, call:8, push:7, mulss:6, subss:5, pop:4, jmp:4, addss:4, lea:3, sub:3, jne:2
- SSE/FPU mnemonics: addss, comiss, movss, mulss, subss
- Stack memory operands: 4
- Image immediates referenced: 0xdeb37d, 0xe81bb7, 0xe9da5e, 0xe9db79, 0x11fd5c0, 0xe9db24, 0xe9db79, 0xe9db79

## Supported behavioral claims
This body a 94-instruction body over 353 retained bytes with 0 observed direct callers. Mnemonic profile: mov:25, movss:9, call:8, push:7, mulss:6, subss:5, pop:4, jmp:4. Branch census: {"calls_direct": 8, "jumps_conditional": 7, "jumps_direct": 4, "returns": 1}. Resolved callees (sample): 0xb37d (FUN_00deb37d), 0xa1bb7 (FUN_00e81bb7), 0xbd8c3 (FUN_00e9d8c3), 0xabb1 (FUN_00deabb1), 0xabb1 (FUN_00deabb1), 0xabb1 (FUN_00deabb1). Direct callers (sample): none observed. SSE/FPU mnemonics: addss, comiss, movss, mulss, subss. These are static observations from the retained linear decode of 0xbda1d; no runtime behavior is claimed.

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
00e9da1d push ebp
00e9da1e mov ebp esp
00e9da20 push ecx
00e9da21 push ebx
00e9da22 push esi
00e9da23 push edi
00e9da24 mov edi ecx
00e9da26 lea esi [edi + 0x124]
00e9da2c mov ecx dword ptr [esi]
00e9da2e lea ebx [edi + 0xb4]
00e9da34 call 0xdeb37d
00e9da39 mov ecx dword ptr [edi + 0x14]
00e9da3c mov edx ebx
00e9da3e push esi
00e9da3f mov dword ptr [ebx] eax
00e9da41 call 0xe81bb7
00e9da46 mov eax dword ptr [ebx]
00e9da48 pop ecx
00e9da49 test eax eax
00e9da4b jne 0xe9da5e
00e9da4d and dword ptr [esi] eax
00e9da4f mov dword ptr [edi + 0x12c] 0x13
00e9da59 jmp 0xe9db79
00e9da5e movss xmm0 dword ptr [eax + 0x488]
00e9da66 addss xmm0 dword ptr [0x11fd5c0]
00e9da6e mov ecx dword ptr [edi + 0x14]
00e9da71 mov eax dword ptr [edi + 0x11c]
00e9da77 addss xmm0 dword ptr [ecx + 0x488]
00e9da7f and dword ptr [edi + 0xb8] 0
00e9da86 dec eax
00e9da87 movss dword ptr [ebp - 4] xmm0
00e9da8c sub eax 1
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
