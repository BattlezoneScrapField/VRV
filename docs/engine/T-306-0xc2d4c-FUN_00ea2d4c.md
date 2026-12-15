# FUN_00ea2d4c (0xc2d4c)

- Ticket: T-306
- RVA: `0xc2d4c` / VA: `0xea2d4c`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 317 bytes, decoded 317 bytes, 82 instructions
- Body SHA256: `1c4747825b5692243ae9ffb8fe51442f88a5b56acebfbe165a44193fb215eb44`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-306-0xc2d4c.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xc2d4c.txt`

<!-- procedure-contracts: 0xc2d4c -->

## Observed static contract
- Direct callees observed: 0xabb1 (FUN_00deabb1), 0xabb1 (FUN_00deabb1), 0xabb1 (FUN_00deabb1), 0xe5634 (FUN_00ec5634)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 4, "jumps_conditional": 1, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mulss:14, movss:12, mov:11, push:8, movaps:8, subss:5, call:4, addss:3, lea:3, sub:2, add:2, pop:2
- SSE/FPU mnemonics: addss, cvttss2si, movss, mulss, subss
- Stack memory operands: 14
- Image immediates referenced: 0x11fd520, 0x11fd1d4, 0xea2d91, 0xea2e84, 0xdeabb1, 0xdeabb1, 0x11fd330, 0x11fd1d4

## Supported behavioral claims
This body a 82-instruction body over 317 retained bytes with 0 observed direct callers. Mnemonic profile: mulss:14, movss:12, mov:11, push:8, movaps:8, subss:5, call:4, addss:3. Branch census: {"calls_direct": 4, "jumps_conditional": 1, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0xabb1 (FUN_00deabb1), 0xabb1 (FUN_00deabb1), 0xabb1 (FUN_00deabb1), 0xe5634 (FUN_00ec5634). Direct callers (sample): none observed. SSE/FPU mnemonics: addss, cvttss2si, movss, mulss, subss. These are static observations from the retained linear decode of 0xc2d4c; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 82 instructions)
```asm
00ea2d4c push ebp
00ea2d4d mov ebp esp
00ea2d4f mov edx dword ptr [0x12a8e18]
00ea2d55 sub esp 0x1c
00ea2d58 movss xmm0 dword ptr [edx + 0xc8]
00ea2d60 mulss xmm0 dword ptr [0x11fd520]
00ea2d68 push edi
00ea2d69 mov edi ecx
00ea2d6b addss xmm0 dword ptr [0x11fd1d4]
00ea2d73 cvttss2si eax xmm0
00ea2d77 add eax dword ptr [edi + 0x178]
00ea2d7d cmp dword ptr [edx + 0x60] eax
00ea2d80 jle 0xea2d91
00ea2d82 mov dword ptr [edi + 0x12c] 0x13
00ea2d8c jmp 0xea2e84
00ea2d91 mov ecx dword ptr [edi + 0x14]
00ea2d94 push esi
00ea2d95 call 0xdeabb1
00ea2d9a mov ecx dword ptr [edi + 0xb4]
00ea2da0 lea esi [eax + 0x30]
00ea2da3 call 0xdeabb1
00ea2da8 movss xmm2 dword ptr [0x11fd330]
00ea2db0 movaps xmm1 xmm2
00ea2db3 movss xmm6 dword ptr [eax + 0x30]
00ea2db8 movss xmm5 dword ptr [eax + 0x34]
00ea2dbd subss xmm6 dword ptr [esi]
00ea2dc1 subss xmm5 dword ptr [esi + 4]
00ea2dc6 movss xmm4 dword ptr [eax + 0x38]
00ea2dcb mov eax 0x5f375a86
00ea2dd0 subss xmm4 dword ptr [esi + 8]
00ea2dd5 movaps xmm0 xmm6
00ea2dd8 movss dword ptr [ebp - 0x1c] xmm6
```

## Acceptance
The per-RVA result in [acceptance-t306.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t306.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-306` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
