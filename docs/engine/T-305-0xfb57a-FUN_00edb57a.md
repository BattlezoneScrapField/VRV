# FUN_00edb57a (0xfb57a)

- Ticket: T-305
- RVA: `0xfb57a` / VA: `0xedb57a`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 336 bytes, decoded 336 bytes, 83 instructions
- Body SHA256: `9dd06761400c418728e56da275a8a10a28ccb1f189ba1ca8f9b8d127f3ac79bc`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-305-0xfb57a.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xfb57a.txt`

<!-- procedure-contracts: 0xfb57a -->

## Observed static contract
- Direct callees observed: 0x2c5e30 (FUN_010a5e30), 0x2c6010 (FUN_010a6010), 0xfb8bf (FUN_00edb8bf), 0x11ddd1 (FUN_00efddd1), 0x1b9e70 (FUN_00f99e70), 0x1b7386 (FUN_00f97386), 0xfb88c (FUN_00edb88c), 0x1ba92e (FUN_00f9a92e)
- Direct callers observed (1 total): 0x114abf (FUN_00ef4430)
- Branch census: `{"calls_direct": 13, "jumps_conditional": 7, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: movss:26, call:13, mov:11, cmp:6, je:6, push:5, xorps:4, sub:2, jmp:1, movaps:1, mulss:1, test:1
- SSE/FPU mnemonics: movss, mulss
- Stack memory operands: 18
- Image immediates referenced: 0xedb5ba, 0xedb5ba, 0xedb5ba, 0xedb636, 0x12581e4, 0x12581e8, 0x12581ec, 0x12581f0

## Supported behavioral claims
This body a 83-instruction body over 336 retained bytes with 1 observed direct callers. Mnemonic profile: movss:26, call:13, mov:11, cmp:6, je:6, push:5, xorps:4, sub:2. Branch census: {"calls_direct": 13, "jumps_conditional": 7, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x2c5e30 (FUN_010a5e30), 0x2c6010 (FUN_010a6010), 0xfb8bf (FUN_00edb8bf), 0x11ddd1 (FUN_00efddd1), 0x1b9e70 (FUN_00f99e70), 0x1b7386 (FUN_00f97386). Direct callers (sample): 0x114abf (FUN_00ef4430). SSE/FPU mnemonics: movss, mulss. These are static observations from the retained linear decode of 0xfb57a; no runtime behavior is claimed.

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
00edb57a push ebp
00edb57b mov ebp esp
00edb57d mov eax dword ptr [0x12fae50]
00edb582 sub esp 0x1c
00edb585 push esi
00edb586 mov esi ecx
00edb588 cmp eax 1
00edb58b je 0xedb5ba
00edb58d cmp eax 2
00edb590 je 0xedb5ba
00edb592 cmp eax 3
00edb595 je 0xedb5ba
00edb597 xorps xmm0 xmm0
00edb59a movss dword ptr [ebp - 0x10] xmm0
00edb59f movss dword ptr [ebp - 0x14] xmm0
00edb5a4 movss dword ptr [ebp - 0x18] xmm0
00edb5a9 movss dword ptr [ebp - 4] xmm0
00edb5ae movss dword ptr [ebp - 8] xmm0
00edb5b3 movss dword ptr [ebp - 0xc] xmm0
00edb5b8 jmp 0xedb636
00edb5ba movss xmm0 dword ptr [0x12581e4]
00edb5c2 xorps xmm2 xmm2
00edb5c5 movss dword ptr [ebp - 0xc] xmm0
00edb5ca xorps xmm1 xmm1
00edb5cd movss xmm0 dword ptr [0x12581e8]
00edb5d5 movss dword ptr [ebp - 8] xmm0
00edb5da movss xmm0 dword ptr [0x12581ec]
00edb5e2 movss dword ptr [ebp - 4] xmm0
00edb5e7 movss xmm0 dword ptr [0x12581f0]
00edb5ef movss dword ptr [ebp - 0x18] xmm0
00edb5f4 movss xmm0 dword ptr [0x12581f4]
00edb5fc movss dword ptr [ebp - 0x14] xmm0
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
