# FUN_00e8ebc2 (0xaebc2)

- Ticket: T-318
- RVA: `0xaebc2` / VA: `0xe8ebc2`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 310 bytes, decoded 310 bytes, 87 instructions
- Body SHA256: `91c1031a6d7200c853b6a8890dc3ee8efa8995d4c1723611930a4bca52f4e390`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-318-0xaebc2.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xaebc2.txt`

<!-- procedure-contracts: 0xaebc2 -->

## Observed static contract
- Direct callees observed: 0xd95b (FUN_00ded95b), 0x217b9b (FUN_00ff7b9b), 0xda9c (FUN_00deda9c), 0xda9c (FUN_00deda9c), 0x72e4c (__security_check_cookie)
- Direct callers observed (2 total): 0xaea25 (FUN_00e8e9c4), 0xb125b (FUN_00e90e04)
- Branch census: `{"calls_direct": 5, "calls_indirect": 2, "jumps_conditional": 4, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: push:24, mov:9, call:7, lea:5, add:5, movzx:4, movss:4, cvtps2pd:4, movsd:4, pop:4, xor:3, cmp:3
- SSE/FPU mnemonics: cvtps2pd, movsd, movss
- Stack memory operands: 14
- Image immediates referenced: 0x123c034, 0x1187260, 0xded95b, 0x1187270, 0x11338cc, 0xe8ec34, 0x1187440, 0xff7b9b

## Supported behavioral claims
This body a 87-instruction body over 310 retained bytes with 2 observed direct callers. Mnemonic profile: push:24, mov:9, call:7, lea:5, add:5, movzx:4, movss:4, cvtps2pd:4. Branch census: {"calls_direct": 5, "calls_indirect": 2, "jumps_conditional": 4, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0xd95b (FUN_00ded95b), 0x217b9b (FUN_00ff7b9b), 0xda9c (FUN_00deda9c), 0xda9c (FUN_00deda9c), 0x72e4c (__security_check_cookie). Direct callers (sample): 0xaea25 (FUN_00e8e9c4), 0xb125b (FUN_00e90e04). SSE/FPU mnemonics: cvtps2pd, movsd, movss. These are static observations from the retained linear decode of 0xaebc2; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 87 instructions)
```asm
00e8ebc2 push ebp
00e8ebc3 mov ebp esp
00e8ebc5 and esp 0xfffffff8
00e8ebc8 sub esp 0x118
00e8ebce mov eax dword ptr [0x123c034]
00e8ebd3 xor eax esp
00e8ebd5 mov dword ptr [esp + 0x114] eax
00e8ebdc mov eax dword ptr [0x1868bac]
00e8ebe1 push esi
00e8ebe2 push edi
00e8ebe3 push 0xb6434e8
00e8ebe8 mov dword ptr [0x1263dec] eax
00e8ebed lea eax [esp + 0x14]
00e8ebf1 push 0x1187260
00e8ebf6 push eax
00e8ebf7 call 0xded95b
00e8ebfc add esp 0xc
00e8ebff lea eax [esp + 0x10]
00e8ec03 push 0x1187270
00e8ec08 push eax
00e8ec09 lea eax [esp + 0x14]
00e8ec0d push eax
00e8ec0e call dword ptr [0x11338cc]
00e8ec14 add esp 0xc
00e8ec17 test eax eax
00e8ec19 je 0xe8ec34
00e8ec1b lea eax [esp + 0x10]
00e8ec1f push eax
00e8ec20 push 0x1187440
00e8ec25 push 1
00e8ec27 call 0xff7b9b
00e8ec2c add esp 0xc
```

## Acceptance
The per-RVA result in [acceptance-t318.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t318.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-318` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
