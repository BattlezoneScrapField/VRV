# FUN_00e9db9a (0xbdb9a)

- Ticket: T-336
- RVA: `0xbdb9a` / VA: `0xe9db9a`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 318 bytes, decoded 318 bytes, 69 instructions
- Body SHA256: `5510cd7f52e4d4c2057b3a61b07a7e84ca3111ae216df9f121a906476801b6b3`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-336-0xbdb9a.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xbdb9a.txt`

<!-- procedure-contracts: 0xbdb9a -->

## Observed static contract
- Direct callees observed: 0xb37d (FUN_00deb37d), 0xabb1 (FUN_00deabb1), 0x222262 (FUN_01002262), 0x3372a0 (FUN_011172a0), 0x33727f (FUN_0111727f), 0xabb1 (FUN_00deabb1), 0xe7a4c (FUN_00ec7a4c)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 7, "jumps_conditional": 5, "jumps_direct": 3, "returns": 1}`
- Mnemonic profile: mov:18, movss:14, call:7, sub:5, addss:5, je:3, mulss:3, jmp:3, push:2, jne:2, pop:2, and:1
- SSE/FPU mnemonics: addss, cvttss2si, movss, mulss
- Stack memory operands: 9
- Image immediates referenced: 0xe9dcc9, 0xe9dcc2, 0xe9dcd3, 0xe9dcd3, 0x11fd588, 0x11fd1d4, 0xdeb37d, 0xe9dc2f

## Supported behavioral claims
This body a 69-instruction body over 318 retained bytes with 0 observed direct callers. Mnemonic profile: mov:18, movss:14, call:7, sub:5, addss:5, je:3, mulss:3, jmp:3. Branch census: {"calls_direct": 7, "jumps_conditional": 5, "jumps_direct": 3, "returns": 1}. Resolved callees (sample): 0xb37d (FUN_00deb37d), 0xabb1 (FUN_00deabb1), 0x222262 (FUN_01002262), 0x3372a0 (FUN_011172a0), 0x33727f (FUN_0111727f), 0xabb1 (FUN_00deabb1). Direct callers (sample): none observed. SSE/FPU mnemonics: addss, cvttss2si, movss, mulss. These are static observations from the retained linear decode of 0xbdb9a; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 69 instructions)
```asm
00e9db9a push ebp
00e9db9b mov ebp esp
00e9db9d and esp 0xfffffff8
00e9dba0 sub esp 0xc
00e9dba3 push esi
00e9dba4 mov esi ecx
00e9dba6 mov eax dword ptr [esi + 0x11c]
00e9dbac sub eax 1
00e9dbaf je 0xe9dcc9
00e9dbb5 sub eax 1
00e9dbb8 je 0xe9dcc2
00e9dbbe sub eax 1
00e9dbc1 je 0xe9dcd3
00e9dbc7 sub eax 3
00e9dbca jne 0xe9dcd3
00e9dbd0 mov ecx dword ptr [0x12a8e18]
00e9dbd6 movss xmm0 dword ptr [ecx + 0xc8]
00e9dbde mulss xmm0 dword ptr [0x11fd588]
00e9dbe6 addss xmm0 dword ptr [0x11fd1d4]
00e9dbee cvttss2si eax xmm0
00e9dbf2 add eax dword ptr [ecx + 0x60]
00e9dbf5 mov ecx dword ptr [esi + 0x124]
00e9dbfb mov dword ptr [esi + 0xd4] eax
00e9dc01 call 0xdeb37d
00e9dc06 mov dword ptr [esi + 0xb4] eax
00e9dc0c test eax eax
00e9dc0e jne 0xe9dc2f
00e9dc10 mov ecx dword ptr [esi + 0x14]
00e9dc13 call 0xdeabb1
00e9dc18 mov ecx dword ptr [eax + 0x30]
00e9dc1b mov dword ptr [esi + 0x1c] ecx
00e9dc1e mov ecx dword ptr [eax + 0x34]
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
