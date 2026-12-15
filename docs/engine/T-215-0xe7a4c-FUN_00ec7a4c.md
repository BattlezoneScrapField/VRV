# FUN_00ec7a4c (0xe7a4c)

- Ticket: T-215
- RVA: `0xe7a4c` / VA: `0xec7a4c` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 312 bytes, decoded 312 bytes, 82 instructions
- Body SHA256: `4e6ab6d6d902b26e308b4a7619ccc014ec1129c12e6f21e58fc5531e1756ca18`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-215-0xe7a4c.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xe7a4c.txt`

<!-- procedure-contracts: 0xe7a4c -->

## Observed static contract
- Branches: calls_direct:9, calls_indirect:0, jumps_conditional:6, jumps_direct:0, returns:1
- Direct callees observed: 0xabb1 (FUN_00deabb1), 0xc8c33 (FUN_00ea8c33), 0xe6069 (FUN_00ec6069), 0xa5dbd (FUN_00e85dbd), 0x140a1d (FUN_00f20a1d), 0x25c529 (FUN_0103c529), 0x25c5ff (FUN_0103c5ff), 0xfedf (FUN_00defedf)
- Direct callers observed (24 total, sample): 0xa79e0 (FUN_00e877bb), 0xa89d9 (FUN_00e887f7), 0xaab57 (FUN_00e8a92d), 0xabe34 (FUN_00e8bd3b), 0xabfd2 (FUN_00e8bd3b), 0xadb81 (unnamed)
- Mnemonic profile (top): mov:21, movss:17, call:9, push:5, je:5, test:3, add:2, cmp:2, and:2, lea:2, subss:2, mulss:2
- SSE/FPU mnemonics observed: addss, comiss, movss, mulss, subss
- Stack/frame memory operands: 4
- Image immediates referenced (sample): 0xdeabb1, 0xea8c33, 0xec7af2, 0xec7af2, 0xec6069, 0xec7aea, 0xe85dbd, 0xec7aea

## Supported behavioral claims
This body a 82-instruction SSE routine. It resolves [edi+0x14] through 0xdeabb1, loads [eax+0x34] with movss and advances eax by 0x30, then calls 0xea8c33, the in-family 0xec6069, 0xe85dbd, 0xf20a1d, 0x103c529, 0x103c5ff, 0xdefedf and 0xec3e4f; 17 movss operations are recorded. The scout census records 82 decoded instructions and the nine call edges.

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

## Disassembly excerpt (first 32 instructions of 82)
```asm
00ec7a4c push ebp
00ec7a4d mov ebp esp
00ec7a4f sub esp 0x10
00ec7a52 push esi
00ec7a53 push edi
00ec7a54 mov edi ecx
00ec7a56 mov ecx dword ptr [edi + 0x14]
00ec7a59 call 0xdeabb1
00ec7a5e movss xmm1 dword ptr [eax + 0x34]
00ec7a63 add eax 0x30
00ec7a66 xor edx edx
00ec7a68 movss dword ptr [ebp - 8] xmm1
00ec7a6d movss xmm2 dword ptr [eax]
00ec7a71 movss xmm0 dword ptr [eax + 8]
00ec7a76 movss dword ptr [edi + 0x34] xmm2
00ec7a7b movss dword ptr [edi + 0x38] xmm1
00ec7a80 movss dword ptr [edi + 0x3c] xmm0
00ec7a85 mov ecx dword ptr [edi + 0x14]
00ec7a88 movss dword ptr [ebp - 0xc] xmm2
00ec7a8d movss dword ptr [ebp - 4] xmm0
00ec7a92 mov dword ptr [edi + 0x94] edx
00ec7a98 mov dword ptr [edi + 0x130] edx
00ec7a9e call 0xea8c33
00ec7aa3 test al al
00ec7aa5 je 0xec7af2
00ec7aa7 cmp dword ptr [ecx + 0x590] edx
00ec7aad je 0xec7af2
00ec7aaf push edx
00ec7ab0 mov ecx edi
00ec7ab2 call 0xec6069
00ec7ab7 mov byte ptr [edi + 0x14c] al
00ec7abd test al al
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
