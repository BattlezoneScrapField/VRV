# FUN_00fa8bed (0x1c8bed)

- Ticket: T-203
- RVA: `0x1c8bed` / VA: `0xfa8bed` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 130 bytes, decoded 130 bytes, 49 instructions
- Body SHA256: `34583ab407c7e6e46088bd97b52139e29d1e9e0763cff300b7aeae91d534747d`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-203-0x1c8bed.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1c8bed.txt`

<!-- procedure-contracts: 0x1c8bed -->

## Observed static contract
- Branches: calls_direct:2, calls_indirect:4, jumps_conditional:7, jumps_direct:2, returns:1
- Direct callees observed: 0x326e78 (FUN_01106e78), 0x326e78 (FUN_01106e78)
- Direct callers observed (3 total, sample): 0x1c8517 (FUN_00fa835c), 0x1c8bd3 (FUN_00fa8531), 0x1c958d (FUN_00fa8c86)
- Mnemonic profile (top): push:9, mov:6, call:6, cmp:5, test:4, je:4, pop:3, sete:2, jmp:2, add:2, jl:2, xor:1
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 0
- Image immediates referenced (sample): 0xfa8c6b, 0x11b1210, 0x1106e78, 0xfa8c28, 0xfa8c25, 0xfa8c28, 0x11b1240, 0xfa8c0a

## Supported behavioral claims
This body a 49-instruction small helper. It compares the global [0x129b324] with 1 and [0x129b378] with 0xa, sets bl from the equality test, pushes the pointer [0x11b1210] to 0x1106e78 and calls 0x1106e78 twice. The scout census records 49 decoded instructions, the two global comparisons and the two call edges.

These claims are static instruction-level observations over the full decoded body, retained
disassembly and scout census. Absolute data references are reported as image-base-relative
addresses; no quoted message or decoded parameter-name text is claimed unless the text itself
is present in the retained evidence. No claim is made about runtime behavior. The shared
helpers named above are identified only by their call edges; their own semantics are not
claimed here.

The twelve bodies form one directly evidenced string/state registry and
global-initialization family of BZCC 2.0.185. The shared string-lookup routine
0x1106e78 is called by 0x1c7005, 0x1c81a4, 0x1c835c, 0x1c8bed, 0x1ca22e,
0x1cbaef and the bulk initializer 0x1cbe85, which stores results into the
global slots [0x129aa00]/[0x129a988]/[0x129a9a4] and adjacent addresses using
the pointers 0x11afce0/0x11af870/0x11afcf8/0x11afd24. 0x1c7005 reaches the
in-family helpers 0xfa81a4 and 0xfac29f; 0x1c81a4 reaches 0xfaa22e; 0x1c835c
reaches 0xfa8bed; and 0x1cbde1 calls 0xfa65ca and 0xfabe85. The 0x10f8exx
helper cluster is shared by 0x1c65ca and 0x1c9fba. All groupings rest on
observed call edges, operands and mnemonics from the retained disassembly and
scout census; no runtime game behavior is claimed.

## Unknowns
- The internal structure layouts and exact argument types are not established from bytes
  alone; only observed operands and call targets are reported.
- No stack layout, calling-convention detail beyond observed operands, or return-value
  contract is inferred where the disassembly does not show it.
- Several absolute data references (jump tables, pointer tables) are not readable text;
  they remain as addresses only and carry no quoted message.
- No runtime observation, allocation-size semantic or GPU/runtime equivalence is claimed.

## Disassembly excerpt (first 32 instructions of 49)
```asm
00fa8bed push ebx
00fa8bee push esi
00fa8bef push edi
00fa8bf0 xor edi edi
00fa8bf2 inc edi
00fa8bf3 cmp dword ptr [0x129b324] edi
00fa8bf9 jne 0xfa8c6b
00fa8bfb cmp dword ptr [0x129b378] 0xa
00fa8c02 mov esi 0x11b1210
00fa8c07 sete bl
00fa8c0a push 0
00fa8c0c push dword ptr [esi]
00fa8c0e call 0x1106e78
00fa8c13 test eax eax
00fa8c15 je 0xfa8c28
00fa8c17 mov edx dword ptr [eax]
00fa8c19 mov ecx eax
00fa8c1b push edi
00fa8c1c test bl bl
00fa8c1e je 0xfa8c25
00fa8c20 call dword ptr [edx + 0x34]
00fa8c23 jmp 0xfa8c28
00fa8c25 call dword ptr [edx + 0x38]
00fa8c28 add esi 4
00fa8c2b cmp esi 0x11b1240
00fa8c31 jl 0xfa8c0a
00fa8c33 cmp dword ptr [0x129b35c] 0
00fa8c3a mov esi 0x11b11e0
00fa8c3f sete bl
00fa8c42 push 0
00fa8c44 push dword ptr [esi]
00fa8c46 call 0x1106e78
```

## Acceptance
The per-RVA result in [T-203 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t203.json) binds this
page, the capture, the exact body and an independent instruction-level review.
`python tools/check_t203.py --record` reproduces the byte, decode, call and page checks; a
structural PASS is not a semantic acceptance. All twelve pages share one boundary gate run at
the batch boundary.

## Limits
No page in this family counts a GPU candidate as accepted semantics; every claim above is
static instruction-level evidence, and no runtime observation supports any statement here.
