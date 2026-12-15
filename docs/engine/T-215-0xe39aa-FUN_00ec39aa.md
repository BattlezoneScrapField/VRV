# FUN_00ec39aa (0xe39aa)

- Ticket: T-215
- RVA: `0xe39aa` / VA: `0xec39aa` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 262 bytes, decoded 262 bytes, 68 instructions
- Body SHA256: `6d588efc59f9236aa171f98bff1f87bb89c09a41e160770999ff099629ab5aa4`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-215-0xe39aa.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xe39aa.txt`

<!-- procedure-contracts: 0xe39aa -->

## Observed static contract
- Branches: calls_direct:5, calls_indirect:1, jumps_conditional:3, jumps_direct:0, returns:1
- Direct callees observed: 0x222cc5 (FUN_01002cc5), 0xabb1 (FUN_00deabb1), 0xe5182 (FUN_00ec5182), 0xabb1 (FUN_00deabb1), 0xabb1 (FUN_00deabb1)
- Direct callers observed (1 total, sample): 0xebca4 (FUN_00ecbb1f)
- Mnemonic profile (top): mov:11, movss:9, push:8, call:6, pop:5, addss:4, mulss:4, subss:3, comiss:2, and:2, add:1, ja:1
- SSE/FPU mnemonics observed: addss, comiss, cvtps2pd, minss, movsd, movss, mulss, subss
- Stack/frame memory operands: 5
- Image immediates referenced (sample): 0x1002cc5, 0xdeabb1, 0xec5182, 0x11fd824, 0xec3a09, 0x11fd27c, 0xec3a36, 0xdeabb1

## Supported behavioral claims
This body a 68-instruction SSE routine. It reads the global [0x12a8e18], calls 0x1002cc5, reads [edi+0xb4] and [edi+0x14], and calls the shared resolver 0xdeabb1 three times plus the in-family 0xec5182. Nine movss and four addss operations are recorded. The scout census records 68 decoded instructions and the six call edges.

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

## Disassembly excerpt (first 32 instructions of 68)
```asm
00ec39aa push ebp
00ec39ab mov ebp esp
00ec39ad push ecx
00ec39ae push ebx
00ec39af push edi
00ec39b0 mov edi ecx
00ec39b2 mov ecx dword ptr [0x12a8e18]
00ec39b8 call 0x1002cc5
00ec39bd mov ecx dword ptr [edi + 0xb4]
00ec39c3 mov ebx dword ptr [edi + 0x14]
00ec39c6 movss dword ptr [ebp - 4] xmm0
00ec39cb call 0xdeabb1
00ec39d0 add eax 0x30
00ec39d3 mov ecx edi
00ec39d5 push eax
00ec39d6 call 0xec5182
00ec39db movss xmm1 dword ptr [edi + 0x74]
00ec39e0 movss xmm0 dword ptr [0x11fd824]
00ec39e8 addss xmm1 xmm1
00ec39ec mulss xmm1 dword ptr [ebp - 4]
00ec39f1 addss xmm1 dword ptr [edi + 0x100]
00ec39f9 comiss xmm0 xmm1
00ec39fc ja 0xec3a09
00ec39fe movaps xmm0 xmm1
00ec3a01 minss xmm0 dword ptr [0x11fd27c]
00ec3a09 movss dword ptr [edi + 0x100] xmm0
00ec3a11 and dword ptr [ebx + 0x71c] 0
00ec3a18 movss dword ptr [ebx + 0x714] xmm0
00ec3a20 mov eax dword ptr [edi + 0x14]
00ec3a23 mov eax dword ptr [eax + 0x2ec]
00ec3a29 dec eax
00ec3a2a sub eax 1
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
