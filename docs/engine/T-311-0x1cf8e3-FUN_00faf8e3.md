# FUN_00faf8e3 (0x1cf8e3)

- Ticket: T-311
- RVA: `0x1cf8e3` / VA: `0xfaf8e3`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 251 bytes, decoded 251 bytes, 70 instructions
- Body SHA256: `2c4694e8b1169c310dd7ea2f02da723581960fba1fa2d96d0bb5b46763f17a7f`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-311-0x1cf8e3.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1cf8e3.txt`

<!-- procedure-contracts: 0x1cf8e3 -->

## Observed static contract
- Direct callees observed: 0x1c6297 (FUN_00fa6297), 0x1c81a4 (FUN_00fa81a4), 0x1d7f79 (FUN_00fb7f79), 0x33344a (FUN_0111344a), 0x3341a8 (FUN_011141a8), 0x1d27a9 (FUN_00fb27a9), 0x1ea3f3 (FUN_00fca3f3), 0x1cec70 (FUN_00faec70)
- Direct callers observed (6 total): 0x1c34b7 (FUN_00fa334f), 0x1c4abe (FUN_00fa4269), 0x1c7d25 (unnamed), 0x1d0f32 (FUN_00fb0ed6), 0x1d1671 (FUN_00fb159d), 0x1e9c43 (FUN_00fc9a00)
- Branch census: `{"calls_direct": 16, "calls_indirect": 2, "jumps_conditional": 4, "returns": 1}`
- Mnemonic profile: mov:20, call:18, push:13, pop:5, xor:3, test:2, je:2, add:2, cmp:2, jl:2, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xfa6297, 0xfa81a4, 0x125703c, 0xfb7f79, 0x111344a, 0x1185e00, 0x11141a8, 0xfb27a9

## Supported behavioral claims
This body a 70-instruction body over 251 retained bytes with 6 observed direct callers. Mnemonic profile: mov:20, call:18, push:13, pop:5, xor:3, test:2, je:2, add:2. Branch census: {"calls_direct": 16, "calls_indirect": 2, "jumps_conditional": 4, "returns": 1}. Resolved callees (sample): 0x1c6297 (FUN_00fa6297), 0x1c81a4 (FUN_00fa81a4), 0x1d7f79 (FUN_00fb7f79), 0x33344a (FUN_0111344a), 0x3341a8 (FUN_011141a8), 0x1d27a9 (FUN_00fb27a9). Direct callers (sample): 0x1c34b7 (FUN_00fa334f), 0x1c4abe (FUN_00fa4269), 0x1c7d25 (unnamed), 0x1d0f32 (FUN_00fb0ed6), 0x1d1671 (FUN_00fb159d), 0x1e9c43 (FUN_00fc9a00). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1cf8e3; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 70 instructions)
```asm
00faf8e3 push ecx
00faf8e4 push ebx
00faf8e5 push esi
00faf8e6 call 0xfa6297
00faf8eb call 0xfa81a4
00faf8f0 push 4
00faf8f2 pop ecx
00faf8f3 mov byte ptr [0x125703c] 1
00faf8fa call 0xfb7f79
00faf8ff push 0xa67172f8
00faf904 call 0x111344a
00faf909 pop ecx
00faf90a mov edx 0x1185e00
00faf90f mov ecx eax
00faf911 call 0x11141a8
00faf916 xor cl cl
00faf918 call 0xfb27a9
00faf91d call 0xfca3f3
00faf922 xor cl cl
00faf924 call 0xfaec70
00faf929 mov ecx dword ptr [0x12a21a0]
00faf92f mov byte ptr [0xb673b1b] 1
00faf936 call 0xfc56f2
00faf93b mov ecx dword ptr [0x12a21a0]
00faf941 push 2
00faf943 call 0xfc57ba
00faf948 mov esi 0x11b12e0
00faf94d xor ebx ebx
00faf94f push ebx
00faf950 push dword ptr [esi]
00faf952 call 0x1106e78
00faf957 test eax eax
```

## Acceptance
The per-RVA result in [acceptance-t311.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t311.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-311` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
