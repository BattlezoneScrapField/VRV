# FUN_00ec5c0f (0xe5c0f)

- Ticket: T-215
- RVA: `0xe5c0f` / VA: `0xec5c0f` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 197 bytes, decoded 197 bytes, 44 instructions
- Body SHA256: `559090ed2c292a697460c5737045192469d5767340f1046b0d2e701629113e1d`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-215-0xe5c0f.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xe5c0f.txt`

<!-- procedure-contracts: 0xe5c0f -->

## Observed static contract
- Branches: calls_direct:3, calls_indirect:0, jumps_conditional:1, jumps_direct:0, returns:1
- Direct callees observed: 0xabb1 (FUN_00deabb1), 0xe5182 (FUN_00ec5182), 0x222cc5 (FUN_01002cc5)
- Direct callers observed (1 total, sample): 0xabb41 (unnamed)
- Mnemonic profile (top): movss:11, mov:7, push:4, addss:4, call:3, mulss:3, pop:2, sub:1, lea:1, comiss:1, ja:1, movaps:1
- SSE/FPU mnemonics observed: addss, comiss, cvtdq2ps, minss, movss, mulss
- Stack/frame memory operands: 5
- Image immediates referenced (sample): 0xdeabb1, 0x11fd1d4, 0x11fd1d4, 0xec5182, 0x1002cc5, 0x11fd824, 0xec5cae, 0x11fd27c

## Supported behavioral claims
This body a 44-instruction SSE routine. It reads [edi+0xb4], [edi+0x14], calls the shared resolver 0xdeabb1, the in-family 0xec5182 and 0x1002cc5; 11 movss, four addss and three mulss operations are recorded. The scout census records 44 decoded instructions and the three call edges.

These claims are static instruction-level observations over the full decoded body, retained
disassembly and scout census. Absolute data references are reported as image-base-relative
addresses; no quoted message or decoded parameter-name text is claimed unless the text itself
is present in the retained evidence. No claim is made about runtime behavior. The shared
helpers named above are identified only by their call edges; their own semantics are not
claimed here.

The twelve bodies form one directly evidenced 3D-object state/appearance
family of BZCC 2.0.185. Every member resolves [object+0x14] through 0xdeabb1;
the field copiers 0xe6a84 and 0xe7a15 copy the three dwords at [resolved+0x30/
0x34/0x38] into different destination offsets. 0xe3777 and 0xe5182 are shared
float helpers reached by 0xe59c0, 0xe39aa and 0xe5c0f. 0xe48fa is the most
SSE-heavy body with 46 movss and 24 mulss, and 0xe7a4c reaches the in-family
0xe6069. All groupings rest on observed call edges, operands and mnemonics
from the retained disassembly and scout census; no runtime game behavior is
claimed.

## Unknowns
- The internal structure layouts and exact argument types are not established from bytes
  alone; only observed operands and call targets are reported.
- No stack layout, calling-convention detail beyond observed operands, or return-value
  contract is inferred where the disassembly does not show it.
- Several absolute data references (jump tables, pointer tables) are not readable text;
  they remain as addresses only and carry no quoted message.
- No runtime observation, allocation-size semantic or GPU/runtime equivalence is claimed.

## Disassembly excerpt (first 32 instructions of 44)
```asm
00ec5c0f push ebp
00ec5c10 mov ebp esp
00ec5c12 sub esp 0xc
00ec5c15 push esi
00ec5c16 push edi
00ec5c17 mov edi ecx
00ec5c19 mov ecx dword ptr [edi + 0xb4]
00ec5c1f mov esi dword ptr [edi + 0x14]
00ec5c22 call 0xdeabb1
00ec5c27 mov ecx dword ptr [edi + 0xb4]
00ec5c2d movss xmm0 dword ptr [eax + 0x34]
00ec5c32 movss dword ptr [ebp - 8] xmm0
00ec5c37 movss xmm0 dword ptr [ecx + 0x320]
00ec5c3f mulss xmm0 dword ptr [0x11fd1d4]
00ec5c47 addss xmm0 dword ptr [eax + 0x30]
00ec5c4c movss dword ptr [ebp - 0xc] xmm0
00ec5c51 movss xmm0 dword ptr [ecx + 0x328]
00ec5c59 mov ecx edi
00ec5c5b mulss xmm0 dword ptr [0x11fd1d4]
00ec5c63 addss xmm0 dword ptr [eax + 0x38]
00ec5c68 lea eax [ebp - 0xc]
00ec5c6b push eax
00ec5c6c movss dword ptr [ebp - 4] xmm0
00ec5c71 call 0xec5182
00ec5c76 movss xmm1 dword ptr [edi + 0x74]
00ec5c7b mov ecx dword ptr [0x12a8e18]
00ec5c81 call 0x1002cc5
00ec5c86 addss xmm1 xmm1
00ec5c8a mulss xmm0 xmm1
00ec5c8e movss xmm1 dword ptr [0x11fd824]
00ec5c96 addss xmm0 dword ptr [edi + 0x100]
00ec5c9e comiss xmm1 xmm0
```

## Acceptance
The per-RVA result in [T-215 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t215.json) binds this
page, the capture, the exact body and an independent instruction-level review.
`python tools/check_t215.py --record` reproduces the byte, decode, call and page checks; a
structural PASS is not a semantic acceptance. All twelve pages share one boundary gate run at
the batch boundary.

## Limits
No page in this family counts a GPU candidate as accepted semantics; every claim above is
static instruction-level evidence, and no runtime observation supports any statement here.
