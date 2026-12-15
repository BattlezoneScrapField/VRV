# FUN_0103deea (0x25deea)

- Ticket: T-276
- RVA: `0x25deea` / VA: `0x103deea`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 455 bytes, decoded 455 bytes, 109 instructions
- Body SHA256: `5167cd0f45dc33c39ab67517ed1c6ec42a38d0fd1550d387f01e4a963e924fc2`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-276-0x25deea.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x25deea.txt`

<!-- procedure-contracts: 0x25deea -->

## Observed static contract
- Direct callees observed: 0x2eb1eb (FUN_010cb1eb), 0x217b9b (FUN_00ff7b9b), 0x15f25 (FUN_00df5f25), 0x164c72 (FUN_00f44c72), 0x2cb560 (FUN_010ab560), 0x2cc180 (FUN_010ac180), 0x1dbe0 (FUN_00dfdbe0), 0x2cbf90 (FUN_010abf90)
- Direct callers observed (6 total): 0x6d29c (FUN_00e4c6a2), 0x6d815 (FUN_00e4c6a2), 0x6e235 (FUN_00e4c6a2), 0x6fcfe (FUN_00e4c6a2), 0x708e4 (FUN_00e4c6a2), 0x2660f8 (FUN_01045e80)
- Branch census: `{"calls_direct": 10, "calls_indirect": 1, "jumps_conditional": 6, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:27, movss:18, push:13, call:11, xor:6, mulss:5, pop:4, add:4, je:3, test:3, lea:3, cmp:2
- SSE/FPU mnemonics: comiss, movss, mulss
- Stack memory operands: 10
- Image immediates referenced: 0x123c034, 0x11fd04c, 0x103df49, 0x103df49, 0x11fd27c, 0x10cb1eb, 0x103df50, 0x11c4858

## Supported behavioral claims
This body a 109-instruction body over 455 retained bytes with 6 observed direct callers. Mnemonic profile: mov:27, movss:18, push:13, call:11, xor:6, mulss:5, pop:4, add:4. Branch census: {"calls_direct": 10, "calls_indirect": 1, "jumps_conditional": 6, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x2eb1eb (FUN_010cb1eb), 0x217b9b (FUN_00ff7b9b), 0x15f25 (FUN_00df5f25), 0x164c72 (FUN_00f44c72), 0x2cb560 (FUN_010ab560), 0x2cc180 (FUN_010ac180). Direct callers (sample): 0x6d29c (FUN_00e4c6a2), 0x6d815 (FUN_00e4c6a2), 0x6e235 (FUN_00e4c6a2), 0x6fcfe (FUN_00e4c6a2), 0x708e4 (FUN_00e4c6a2), 0x2660f8 (FUN_01045e80). SSE/FPU mnemonics: comiss, movss, mulss. These are static observations from the retained linear decode of 0x25deea; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 109 instructions)
```asm
0103deea push ebp
0103deeb mov ebp esp
0103deed sub esp 0x2c
0103def0 mov eax dword ptr [0x123c034]
0103def5 xor eax ebp
0103def7 mov dword ptr [ebp - 4] eax
0103defa movss xmm0 dword ptr [0x629f58c]
0103df02 comiss xmm0 dword ptr [0x11fd04c]
0103df09 push ebx
0103df0a push esi
0103df0b push edi
0103df0c jbe 0x103df49
0103df0e cmp byte ptr [0x629f590] 0
0103df15 je 0x103df49
0103df17 movss xmm3 dword ptr [0x11fd27c]
0103df1f mov esi 0x629f590
0103df24 push esi
0103df25 xor dl dl
0103df27 xor cl cl
0103df29 call 0x10cb1eb
0103df2e mov dword ptr [0x629f580] eax
0103df33 pop ecx
0103df34 test eax eax
0103df36 jne 0x103df50
0103df38 push esi
0103df39 push 0x11c4858
0103df3e push eax
0103df3f call 0xff7b9b
0103df44 add esp 0xc
0103df47 jmp 0x103df50
0103df49 and dword ptr [0x629f580] 0
0103df50 xor eax eax
```

## Acceptance
The per-RVA result in [acceptance-t276.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t276.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-276` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
