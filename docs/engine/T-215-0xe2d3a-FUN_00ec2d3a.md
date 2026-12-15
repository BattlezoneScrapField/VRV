# FUN_00ec2d3a (0xe2d3a)

- Ticket: T-215
- RVA: `0xe2d3a` / VA: `0xec2d3a` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 453 bytes, decoded 453 bytes, 115 instructions
- Body SHA256: `5bcaf32c1058b46539a8eea36c3900ec1257d262eaee2835a7efb0ec6ef4111a`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-215-0xe2d3a.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xe2d3a.txt`

<!-- procedure-contracts: 0xe2d3a -->

## Observed static contract
- Branches: calls_direct:8, calls_indirect:1, jumps_conditional:8, jumps_direct:6, returns:1
- Direct callees observed: 0xe8aff (FUN_00ec8aff), 0xe7be5 (FUN_00ec7be5), 0xa26a1 (FUN_00e826a1), 0xabb1 (FUN_00deabb1), 0xabb1 (FUN_00deabb1), 0xa1c16 (FUN_00e81c16), 0xabb1 (FUN_00deabb1), 0xe7a4c (FUN_00ec7a4c)
- Direct callers observed (3 total, sample): 0xe2ff0 (unnamed), 0xe3011 (FUN_00ec2ff6), 0xe3031 (unnamed)
- Mnemonic profile (top): mov:35, movss:18, call:9, push:7, mulss:6, jmp:6, addss:5, sub:3, je:3, jne:3, pop:3, cmp:2
- SSE/FPU mnemonics observed: addss, comiss, cvttss2si, divss, movss, mulss, subss
- Stack/frame memory operands: 7
- Image immediates referenced (sample): 0xec2dd7, 0xec2dbf, 0xec2efa, 0xec2db0, 0x11fd580, 0xec2db0, 0xec8aff, 0xec2efa

## Supported behavioral claims
This body a 115-instruction SSE routine. It subtracts ecx from the argument [ebp+8], uses 18 movss and six mulss operations, and calls 0xec8aff, the in-family 0xec7be5, 0xe826a1, the shared resolver 0xdeabb1 three times, 0xe81c16 and the in-family 0xec7a4c. The scout census records 115 decoded instructions and the nine call edges.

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

## Disassembly excerpt (first 32 instructions of 115)
```asm
00ec2d3a push ebp
00ec2d3b mov ebp esp
00ec2d3d push ecx
00ec2d3e push ecx
00ec2d3f mov eax dword ptr [ebp + 8]
00ec2d42 push esi
00ec2d43 mov esi ecx
00ec2d45 xor ecx ecx
00ec2d47 sub eax ecx
00ec2d49 je 0xec2dd7
00ec2d4f sub eax 1
00ec2d52 je 0xec2dbf
00ec2d54 sub eax 1
00ec2d57 jne 0xec2efa
00ec2d5d mov eax dword ptr [0x12a8e18]
00ec2d62 mov eax dword ptr [eax + 0x60]
00ec2d65 cmp eax dword ptr [esi + 0xd4]
00ec2d6b jg 0xec2db0
00ec2d6d mov eax dword ptr [esi + 0x14]
00ec2d70 movss xmm0 dword ptr [eax + 0x80]
00ec2d78 movss xmm1 dword ptr [eax + 0x88]
00ec2d80 subss xmm0 dword ptr [esi + 0x1c]
00ec2d85 subss xmm1 dword ptr [esi + 0x24]
00ec2d8a mulss xmm0 xmm0
00ec2d8e mulss xmm1 xmm1
00ec2d92 addss xmm1 xmm0
00ec2d96 movss xmm0 dword ptr [0x11fd580]
00ec2d9e comiss xmm0 xmm1
00ec2da1 ja 0xec2db0
00ec2da3 push ecx
00ec2da4 mov ecx esi
00ec2da6 call 0xec8aff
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
