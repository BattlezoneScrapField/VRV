# FUN_00ede2a0 (0xfe2a0)

- Ticket: T-417
- RVA: `0xfe2a0` / VA: `0xede2a0`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 180 bytes, decoded 180 bytes, 54 instructions
- Body SHA256: `26286ff4aa708e994df6a936f1089d8db2aaeae99b84582dcb6dcd18a4d91a82`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-417-0xfe2a0.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xfe2a0.txt`

<!-- procedure-contracts: 0xfe2a0 -->

## Observed static contract
- Direct callees observed: 0x220592 (FUN_01000592), 0x333987 (FUN_01113987), 0xfe0aa (FUN_00ede0aa), 0xfe0aa (FUN_00ede0aa), 0xfe0aa (FUN_00ede0aa), 0xfe0aa (FUN_00ede0aa), 0xfe0aa (FUN_00ede0aa), 0xfe0aa (FUN_00ede0aa)
- Direct callers observed (2 total): 0xfe6e4 (FUN_00ede354), 0x100c9e (unnamed)
- Branch census: `{"calls_direct": 8, "jumps_conditional": 1, "jumps_direct": 1}`
- Mnemonic profile: mov:14, cmp:9, call:8, sbb:7, inc:7, push:3, pop:2, movzx:1, cmova:1, je:1, jmp:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0x1247370, 0x1000592, 0x1247370, 0xede2dc, 0x12472f0, 0x1113987, 0x1194618, 0xede0aa

## Supported behavioral claims
This body a 54-instruction body over 180 retained bytes with 2 observed direct callers. Mnemonic profile: mov:14, cmp:9, call:8, sbb:7, inc:7, push:3, pop:2, movzx:1, cmova:1, je:1, jmp:1. Branch census: {"calls_direct": 8, "jumps_conditional": 1, "jumps_direct": 1}. Resolved callees (sample): 0x220592 (FUN_01000592), 0x333987 (FUN_01113987), 0xfe0aa (FUN_00ede0aa), 0xfe0aa (FUN_00ede0aa), 0xfe0aa (FUN_00ede0aa), 0xfe0aa (FUN_00ede0aa). Direct callers (sample): 0xfe6e4 (FUN_00ede354), 0x100c9e (unnamed). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xfe2a0; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 54 instructions)
```asm
00ede2a0 mov edx dword ptr [0xb643568]
00ede2a6 mov ecx dword ptr [0xb64356c]
00ede2ac push ebx
00ede2ad mov bl byte ptr [0x1247370]
00ede2b3 call 0x1000592
00ede2b8 mov bh al
00ede2ba movzx ecx bl
00ede2bd push 8
00ede2bf cmp bl bh
00ede2c1 mov edx ecx
00ede2c3 pop eax
00ede2c4 cmova edx eax
00ede2c7 mov dword ptr [0x1247370] edx
00ede2cd cmp ecx edx
00ede2cf je 0xede2dc
00ede2d1 push edx
00ede2d2 mov ecx 0x12472f0
00ede2d7 call 0x1113987
00ede2dc cmp bh 7
00ede2df mov ecx 0x1194618
00ede2e4 sbb dl dl
00ede2e6 inc dl
00ede2e8 call 0xede0aa
00ede2ed cmp bh 6
00ede2f0 mov ecx 0x1194654
00ede2f5 sbb dl dl
00ede2f7 inc dl
00ede2f9 call 0xede0aa
00ede2fe cmp bh 5
00ede301 mov ecx 0x1194690
00ede306 sbb dl dl
00ede308 inc dl
```

## Acceptance
The per-RVA result in [acceptance-t417.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t417.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-417` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
