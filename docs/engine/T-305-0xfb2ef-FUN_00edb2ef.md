# FUN_00edb2ef (0xfb2ef)

- Ticket: T-305
- RVA: `0xfb2ef` / VA: `0xedb2ef`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 325 bytes, decoded 325 bytes, 83 instructions
- Body SHA256: `5a1fb383797983c69789b18a215c71a71c8312fb08237d6bd7f70b0be2433838`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-305-0xfb2ef.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xfb2ef.txt`

<!-- procedure-contracts: 0xfb2ef -->

## Observed static contract
- Direct callees observed: 0x2c5e30 (FUN_010a5e30), 0x2c6010 (FUN_010a6010), 0xfb8bf (FUN_00edb8bf), 0x11ddd1 (FUN_00efddd1), 0x1b9e70 (FUN_00f99e70), 0x1b7386 (FUN_00f97386), 0xfb88c (FUN_00edb88c), 0x1ba92e (FUN_00f9a92e)
- Direct callers observed (1 total): 0x118573 (FUN_00ef7c7b)
- Branch census: `{"calls_direct": 13, "jumps_conditional": 7, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: movss:26, call:13, mov:9, cmp:6, je:6, push:5, xorps:4, xor:3, sub:2, jmp:1, movaps:1, mulss:1
- SSE/FPU mnemonics: movss, mulss
- Stack memory operands: 18
- Image immediates referenced: 0xedb32f, 0xedb32f, 0xedb32f, 0xedb3ab, 0x12581e4, 0x12581e8, 0x12581ec, 0x12581f0

## Supported behavioral claims
This body a 83-instruction body over 325 retained bytes with 1 observed direct callers. Mnemonic profile: movss:26, call:13, mov:9, cmp:6, je:6, push:5, xorps:4, xor:3. Branch census: {"calls_direct": 13, "jumps_conditional": 7, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x2c5e30 (FUN_010a5e30), 0x2c6010 (FUN_010a6010), 0xfb8bf (FUN_00edb8bf), 0x11ddd1 (FUN_00efddd1), 0x1b9e70 (FUN_00f99e70), 0x1b7386 (FUN_00f97386). Direct callers (sample): 0x118573 (FUN_00ef7c7b). SSE/FPU mnemonics: movss, mulss. These are static observations from the retained linear decode of 0xfb2ef; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 83 instructions)
```asm
00edb2ef push ebp
00edb2f0 mov ebp esp
00edb2f2 mov eax dword ptr [0x12fae50]
00edb2f7 sub esp 0x1c
00edb2fa push esi
00edb2fb mov esi ecx
00edb2fd cmp eax 1
00edb300 je 0xedb32f
00edb302 cmp eax 2
00edb305 je 0xedb32f
00edb307 cmp eax 3
00edb30a je 0xedb32f
00edb30c xorps xmm0 xmm0
00edb30f movss dword ptr [ebp - 0x10] xmm0
00edb314 movss dword ptr [ebp - 0x14] xmm0
00edb319 movss dword ptr [ebp - 0x18] xmm0
00edb31e movss dword ptr [ebp - 4] xmm0
00edb323 movss dword ptr [ebp - 8] xmm0
00edb328 movss dword ptr [ebp - 0xc] xmm0
00edb32d jmp 0xedb3ab
00edb32f movss xmm0 dword ptr [0x12581e4]
00edb337 xorps xmm2 xmm2
00edb33a movss dword ptr [ebp - 0xc] xmm0
00edb33f xorps xmm1 xmm1
00edb342 movss xmm0 dword ptr [0x12581e8]
00edb34a movss dword ptr [ebp - 8] xmm0
00edb34f movss xmm0 dword ptr [0x12581ec]
00edb357 movss dword ptr [ebp - 4] xmm0
00edb35c movss xmm0 dword ptr [0x12581f0]
00edb364 movss dword ptr [ebp - 0x18] xmm0
00edb369 movss xmm0 dword ptr [0x12581f4]
00edb371 movss dword ptr [ebp - 0x14] xmm0
```

## Acceptance
The per-RVA result in [acceptance-t305.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t305.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-305` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
