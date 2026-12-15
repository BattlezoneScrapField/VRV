# FUN_00efacc0 (0x11acc0)

- Ticket: T-263
- RVA: `0x11acc0` / VA: `0xefacc0` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 233 bytes, decoded 233 bytes, 63 instructions
- Body SHA256: `e76e2a5bd8ba03f47993d76263e77355d616cd7c93ac3449cb98f262960c97b5`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-263-0x11acc0.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x11acc0.txt`

<!-- procedure-contracts: 0x11acc0 -->

## Observed static contract
- Branches: calls_direct:13, calls_indirect:0, jumps_conditional:4, jumps_direct:0, returns:1
- Direct callees observed: 0x222a6b (FUN_01002a6b), 0x1d4290 (FUN_00fb4290), 0x21f527 (FUN_00fff527), 0xfedb4 (FUN_00ededb4), 0x2dec60 (FUN_010bec60), 0xf97b6 (FUN_00ed97b6), 0x1f09e6 (FUN_00fd09e6), 0x14efd9 (FUN_00f2efd9)
- Direct callers observed (1 total, sample): 0x11a686 (unnamed)
- Mnemonic profile (top): mov:20, call:13, push:4, pop:4, xor:3, lea:3, sub:2, test:2, cmp:2, inc:2, and:1, js:1
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 5
- Image immediates referenced (sample): 0x123c034, 0x1002a6b, 0xfb4290, 0x123d71c, 0xefad1c, 0xefad1c, 0xfff527, 0xededb4

## Supported behavioral claims
This body a 63-instruction routine with 1 caller. It has 20 mov, 13 call, 4 push, 4 pop, 3 xor, 3 lea, 2 sub, 2 test; the census records 13 direct calls, 4 conditional jumps, 1 returns. Resolved callees include 0x222a6b (FUN_01002a6b), 0x1d4290 (FUN_00fb4290), 0x21f527 (FUN_00fff527), 0xfedb4 (FUN_00ededb4), 0x2dec60 (FUN_010bec60), 0xf97b6 (FUN_00ed97b6) and others. The scout census records 63 decoded instructions over 233 body bytes.

These claims are static instruction-level observations over the full decoded body, retained
disassembly and scout census. Absolute data references are reported as image-base-relative
addresses; no quoted message or decoded parameter-name text is claimed unless the text itself
is present in the retained evidence. No claim is made about runtime behavior. The shared
helpers named above are identified only by their call edges; their own semantics are not
claimed here.

0x118a0c is the largest body at 201 instructions; 0x118a0c has the most callers (2). All groupings rest on observed call edges, operands and mnemonics from the retained disassembly and scout census; no runtime game behavior is claimed.

## Unknowns
- The internal structure layouts and exact argument types are not established from bytes
  alone; only observed operands and call targets are reported.
- No stack layout, calling-convention detail beyond observed operands, or return-value
  contract is inferred where the disassembly does not show it.
- Several absolute data references (jump tables, pointer tables) are not readable text;
  they remain as addresses only and carry no quoted message.
- No runtime observation, allocation-size semantic or GPU/runtime equivalence is claimed.

## Disassembly excerpt (first 32 instructions of 63)
```asm
00efacc0 push ebp
00efacc1 mov ebp esp
00efacc3 and esp 0xfffffff8
00efacc6 sub esp 0x34
00efacc9 mov eax dword ptr [0x123c034]
00efacce xor eax esp
00efacd0 mov dword ptr [esp + 0x30] eax
00efacd4 mov ecx dword ptr [0x12a8e18]
00efacda push ebx
00efacdb push esi
00efacdc push edi
00efacdd call 0x1002a6b
00eface2 mov eax dword ptr [0x12a8e18]
00eface7 mov edi dword ptr [eax + 0x78]
00efacea mov ecx edi
00efacec call 0xfb4290
00efacf1 mov ecx dword ptr [0x123d71c]
00efacf7 test ecx ecx
00efacf9 js 0xefad1c
00efacfb mov eax dword ptr [0x12a8e18]
00efad00 cmp dword ptr [eax + 0x60] ecx
00efad03 jle 0xefad1c
00efad05 mov ecx dword ptr [0x12a2ec0]
00efad0b call 0xfff527
00efad10 call 0xededb4
00efad15 or dword ptr [0x123d71c] 0xffffffff
00efad1c xor ebx ebx
00efad1e lea ecx [esp + 0x10]
00efad22 inc dword ptr [0x126c380]
00efad28 mov byte ptr [0x123d6d6] bl
00efad2e call 0x10bec60
00efad33 call 0xed97b6
```

## Acceptance
The per-RVA result in [T-263 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t263.json) binds this
page, the capture, the exact body and an independent instruction-level review.
`python tools/check_t263.py --record` reproduces the byte, decode, call and page checks; a
structural PASS is not a semantic acceptance. All twelve pages share one boundary gate run at
the batch boundary.

## Limits
No page in this family counts a GPU candidate as accepted semantics; every claim above is
static instruction-level evidence, and no runtime observation supports any statement here.
