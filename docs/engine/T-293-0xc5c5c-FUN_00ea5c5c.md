# FUN_00ea5c5c (0xc5c5c)

- Ticket: T-293
- RVA: `0xc5c5c` / VA: `0xea5c5c`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 810 bytes, decoded 810 bytes, 184 instructions
- Body SHA256: `82b00d6cea8a2e752a8a1d4dc57759eaebf4ae74b3362a878d7ceedee2dd946f`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-293-0xc5c5c.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xc5c5c.txt`

<!-- procedure-contracts: 0xc5c5c -->

## Observed static contract
- Direct callees observed: 0xb37d (FUN_00deb37d), 0xa1bb7 (FUN_00e81bb7), 0xabb1 (FUN_00deabb1), 0xabb1 (FUN_00deabb1), 0xf39ef (FUN_00ed39ef), 0xf3a43 (FUN_00ed3a43), 0xedbde (FUN_00ecdbde), 0xe84ac (FUN_00ec84ac)
- Direct callers observed (3 total): 0xc6862 (unnamed), 0xc68d0 (FUN_00ea6897), 0xc6b42 (unnamed)
- Branch census: `{"calls_direct": 14, "calls_indirect": 3, "jumps_conditional": 11, "jumps_direct": 2, "returns": 1}`
- Mnemonic profile: mov:49, movss:35, call:17, push:14, pop:9, cmp:5, je:5, xor:4, jne:4, and:3, sub:3, lea:3
- SSE/FPU mnemonics: addss, comiss, cvtps2pd, movsd, movss, mulss, subss
- Stack memory operands: 45
- Image immediates referenced: 0x123c034, 0x11fd638, 0x11fd27c, 0x11fd540, 0xea5d11, 0xea5f37, 0xea5f72, 0xdeb37d

## Supported behavioral claims
This body a 184-instruction body over 810 retained bytes with 3 observed direct callers. Mnemonic profile: mov:49, movss:35, call:17, push:14, pop:9, cmp:5, je:5, xor:4. Branch census: {"calls_direct": 14, "calls_indirect": 3, "jumps_conditional": 11, "jumps_direct": 2, "returns": 1}. Resolved callees (sample): 0xb37d (FUN_00deb37d), 0xa1bb7 (FUN_00e81bb7), 0xabb1 (FUN_00deabb1), 0xabb1 (FUN_00deabb1), 0xf39ef (FUN_00ed39ef), 0xf3a43 (FUN_00ed3a43). Direct callers (sample): 0xc6862 (unnamed), 0xc68d0 (FUN_00ea6897), 0xc6b42 (unnamed). SSE/FPU mnemonics: addss, comiss, cvtps2pd, movsd, movss, mulss, subss. These are static observations from the retained linear decode of 0xc5c5c; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 184 instructions)
```asm
00ea5c5c push ebp
00ea5c5d mov ebp esp
00ea5c5f and esp 0xfffffff8
00ea5c62 sub esp 0x4c
00ea5c65 mov eax dword ptr [0x123c034]
00ea5c6a xor eax esp
00ea5c6c mov dword ptr [esp + 0x48] eax
00ea5c70 movss xmm0 dword ptr [0x11fd638]
00ea5c78 movss xmm1 dword ptr [0x11fd27c]
00ea5c80 movss xmm2 dword ptr [0x11fd540]
00ea5c88 push ebx
00ea5c89 mov ebx ecx
00ea5c8b movss dword ptr [esp + 0x18] xmm2
00ea5c91 push esi
00ea5c92 push edi
00ea5c93 movss dword ptr [esp + 0x24] xmm0
00ea5c99 mov esi dword ptr [ebx + 0x14]
00ea5c9c mov dword ptr [esp + 0x18] esi
00ea5ca0 movss dword ptr [esp + 0x28] xmm1
00ea5ca6 movss dword ptr [esp + 0x2c] xmm1
00ea5cac cmp dword ptr [esi + 0x2ec] 6
00ea5cb3 movss dword ptr [esp + 0x30] xmm0
00ea5cb9 mov byte ptr [esp + 0x12] 0
00ea5cbe jne 0xea5d11
00ea5cc0 mov eax dword ptr [esi + 0x478]
00ea5cc6 mov byte ptr [esp + 0x12] 1
00ea5ccb movss xmm0 dword ptr [eax + 0x3e80]
00ea5cd3 movss dword ptr [esp + 0x20] xmm0
00ea5cd9 movss xmm0 dword ptr [eax + 0x3e84]
00ea5ce1 movss dword ptr [esp + 0x24] xmm0
00ea5ce7 movss xmm0 dword ptr [eax + 0x3e88]
00ea5cef movss dword ptr [esp + 0x28] xmm0
```

## Acceptance
The per-RVA result in [acceptance-t293.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t293.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-293` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
