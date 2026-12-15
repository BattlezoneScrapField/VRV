# FUN_00e1b8cc (0x3b8cc)

- Ticket: T-330
- RVA: `0x3b8cc` / VA: `0xe1b8cc`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 139 bytes, decoded 139 bytes, 41 instructions
- Body SHA256: `110454d23bfcb0b9a8cfe4316f157fa9312cf951e272bb16c81e4ce943d169cc`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-330-0x3b8cc.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x3b8cc.txt`

<!-- procedure-contracts: 0x3b8cc -->

## Observed static contract
- Direct callees observed: 0x739f5 (__EH_prolog3), 0x3b957 (FUN_00e1b957), 0x1650f (FUN_00df650f), 0x3aa94 (FUN_00e1aa94), 0xb26e (FUN_00deb26e), 0x739be (__EH_epilog3)
- Direct callers observed (2 total): 0x3b88e (FUN_00e1b7fe), 0x3b8b6 (FUN_00e1b8a6)
- Branch census: `{"calls_direct": 6, "jumps_conditional": 3, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:17, call:6, push:5, cmp:3, jne:3, and:2, pop:2, jmp:1, lea:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 7
- Image immediates referenced: 0x11196c0, 0xe539f5, 0xe1b946, 0xe1b946, 0xe1b957, 0xe1b94d, 0xdf650f, 0xe1aa94

## Supported behavioral claims
This body a 41-instruction body over 139 retained bytes with 2 observed direct callers. Mnemonic profile: mov:17, call:6, push:5, cmp:3, jne:3, and:2, pop:2, jmp:1. Branch census: {"calls_direct": 6, "jumps_conditional": 3, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x739f5 (__EH_prolog3), 0x3b957 (FUN_00e1b957), 0x1650f (FUN_00df650f), 0x3aa94 (FUN_00e1aa94), 0xb26e (FUN_00deb26e), 0x739be (__EH_epilog3). Direct callers (sample): 0x3b88e (FUN_00e1b7fe), 0x3b8b6 (FUN_00e1b8a6). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x3b8cc; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 41 instructions)
```asm
00e1b8cc push 0
00e1b8ce mov eax 0x11196c0
00e1b8d3 call 0xe539f5
00e1b8d8 mov edi dword ptr [0x1855e24]
00e1b8de mov esi dword ptr [ebp + 0xc]
00e1b8e1 mov ebx dword ptr [ebp + 8]
00e1b8e4 cmp esi dword ptr [edi]
00e1b8e6 jne 0xe1b946
00e1b8e8 cmp dword ptr [ebp + 0x10] edi
00e1b8eb jne 0xe1b946
00e1b8ed and dword ptr [ebp - 4] 0
00e1b8f1 push dword ptr [edi + 4]
00e1b8f4 call 0xe1b957
00e1b8f9 mov ecx dword ptr [0x1855e24]
00e1b8ff mov dword ptr [ecx + 4] edi
00e1b902 mov ecx dword ptr [0x1855e24]
00e1b908 mov dword ptr [ecx] edi
00e1b90a mov ecx dword ptr [0x1855e24]
00e1b910 mov dword ptr [ecx + 8] edi
00e1b913 mov ecx dword ptr [0x1855e24]
00e1b919 and dword ptr [0x1855e28] 0
00e1b920 mov ecx dword ptr [ecx]
00e1b922 mov dword ptr [ebx] ecx
00e1b924 jmp 0xe1b94d
00e1b926 lea ecx [ebp + 0xc]
00e1b929 call 0xdf650f
00e1b92e push esi
00e1b92f mov ecx 0x1855e24
00e1b934 call 0xe1aa94
00e1b939 push 0x14
00e1b93b push eax
00e1b93c call 0xdeb26e
```

## Acceptance
The per-RVA result in [acceptance-t330.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t330.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-330` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
