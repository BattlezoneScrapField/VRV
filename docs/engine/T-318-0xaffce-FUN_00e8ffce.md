# FUN_00e8ffce (0xaffce)

- Ticket: T-318
- RVA: `0xaffce` / VA: `0xe8ffce`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 560 bytes, decoded 560 bytes, 149 instructions
- Body SHA256: `5f7b653d0b81056c8771845fa3a66ccf632a0f8cefe0d595e79765485fcd2f31`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-318-0xaffce.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xaffce.txt`

<!-- procedure-contracts: 0xaffce -->

## Observed static contract
- Direct callees observed: 0xd95b (FUN_00ded95b), 0x217b9b (FUN_00ff7b9b), 0xda9c (FUN_00deda9c), 0xda9c (FUN_00deda9c), 0xda9c (FUN_00deda9c), 0xda9c (FUN_00deda9c), 0xda9c (FUN_00deda9c), 0xda9c (FUN_00deda9c)
- Direct callers observed (2 total): 0xafe91 (FUN_00e8fe46), 0xb1116 (FUN_00e90e04)
- Branch census: `{"calls_direct": 19, "calls_indirect": 2, "jumps_conditional": 7, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: push:46, call:21, mov:19, lea:14, add:13, pop:5, jne:4, cmp:4, sub:3, xor:3, test:3, je:2
- SSE/FPU mnemonics: cvtps2pd, movsd, movss
- Stack memory operands: 28
- Image immediates referenced: 0x123c034, 0x1187260, 0xded95b, 0x1187270, 0x11338cc, 0xe90037, 0x1187274, 0xff7b9b

## Supported behavioral claims
This body a 149-instruction body over 560 retained bytes with 2 observed direct callers. Mnemonic profile: push:46, call:21, mov:19, lea:14, add:13, pop:5, jne:4, cmp:4. Branch census: {"calls_direct": 19, "calls_indirect": 2, "jumps_conditional": 7, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0xd95b (FUN_00ded95b), 0x217b9b (FUN_00ff7b9b), 0xda9c (FUN_00deda9c), 0xda9c (FUN_00deda9c), 0xda9c (FUN_00deda9c), 0xda9c (FUN_00deda9c). Direct callers (sample): 0xafe91 (FUN_00e8fe46), 0xb1116 (FUN_00e90e04). SSE/FPU mnemonics: cvtps2pd, movsd, movss. These are static observations from the retained linear decode of 0xaffce; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 149 instructions)
```asm
00e8ffce push ebp
00e8ffcf mov ebp esp
00e8ffd1 and esp 0xfffffff8
00e8ffd4 sub esp 0x114
00e8ffda mov eax dword ptr [0x123c034]
00e8ffdf xor eax esp
00e8ffe1 mov dword ptr [esp + 0x110] eax
00e8ffe8 push ebx
00e8ffe9 push esi
00e8ffea push edi
00e8ffeb push 0xb643468
00e8fff0 lea eax [esp + 0x14]
00e8fff4 push 0x1187260
00e8fff9 push eax
00e8fffa call 0xded95b
00e8ffff add esp 0xc
00e90002 lea eax [esp + 0x10]
00e90006 push 0x1187270
00e9000b push eax
00e9000c lea eax [esp + 0x14]
00e90010 push eax
00e90011 call dword ptr [0x11338cc]
00e90017 add esp 0xc
00e9001a test eax eax
00e9001c je 0xe90037
00e9001e lea eax [esp + 0x10]
00e90022 push eax
00e90023 push 0x1187274
00e90028 push 1
00e9002a call 0xff7b9b
00e9002f add esp 0xc
00e90032 jmp 0xe901e9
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
