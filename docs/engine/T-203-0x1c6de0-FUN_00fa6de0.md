# FUN_00fa6de0 (0x1c6de0)

- Ticket: T-203
- RVA: `0x1c6de0` / VA: `0xfa6de0` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 549 bytes, decoded 549 bytes, 137 instructions
- Body SHA256: `5c0e78c60e5c87b9ac6c2494a979f1c7b8dc4959a1e95077886218ea842878c8`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-203-0x1c6de0.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1c6de0.txt`

<!-- procedure-contracts: 0x1c6de0 -->

## Observed static contract
- Branches: calls_direct:15, calls_indirect:4, jumps_conditional:23, jumps_direct:2, returns:1
- Direct callees observed: 0x1c7005 (FUN_00fa7005), 0x1d2b41 (FUN_00fb2b41), 0x3207a2 (FUN_011007a2), 0x3335b6 (FUN_011135b6), 0x3341a8 (FUN_011141a8), 0x1cce1e (FUN_00face1e), 0x3335b6 (FUN_011135b6), 0x3341a8 (FUN_011141a8)
- Direct callers observed (2 total, sample): 0x1d0a83 (FUN_00fb096a), 0x1d0bbd (FUN_00fb096a)
- Mnemonic profile (top): mov:33, cmp:19, call:19, je:17, push:13, test:8, pop:6, jne:4, cmovae:4, and:3, add:2, xor:2
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 0
- Image immediates referenced (sample): 0xfa7002, 0xfa7005, 0xfb2b41, 0xfa6e31, 0xfa6e31, 0xfa6e31, 0x11007a2, 0xfa6e63

## Supported behavioral claims
This body a 137-instruction dispatcher gated on the global [0x129a978]. It calls the in-family routine 0xfa7005 and 0xfb2b41, reads the globals [0xb673b20]/[0xb673b24], compares [edx+0x7d] with [0x12a8e18]+0x78, and reaches 0x11135b6, 0x11141a8, 0xface1e, 0xfb7f79, 0xfad8b5 and 0xfac29f. The scout census records 137 decoded instructions and 19 call sites.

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

## Disassembly excerpt (first 32 instructions of 137)
```asm
00fa6de0 cmp dword ptr [0x129a978] 0
00fa6de7 push esi
00fa6de8 push edi
00fa6de9 mov edi ecx
00fa6deb je 0xfa7002
00fa6df1 call 0xfa7005
00fa6df6 call 0xfb2b41
00fa6dfb mov ecx dword ptr [0xb673b20]
00fa6e01 test ecx ecx
00fa6e03 je 0xfa6e31
00fa6e05 mov edx dword ptr [0xb673b24]
00fa6e0b test edx edx
00fa6e0d je 0xfa6e31
00fa6e0f mov eax dword ptr [0x12a8e18]
00fa6e14 add edx 0x7d
00fa6e17 cmp edx dword ptr [eax + 0x78]
00fa6e1a jae 0xfa6e31
00fa6e1c push 0
00fa6e1e call 0x11007a2
00fa6e23 and dword ptr [0xb673b20] 0
00fa6e2a and dword ptr [0xb673b24] 0
00fa6e31 mov ecx dword ptr [0x129a9b4]
00fa6e37 test ecx ecx
00fa6e39 je 0xfa6e63
00fa6e3b mov edx dword ptr [0x129a580]
00fa6e41 test edx edx
00fa6e43 je 0xfa6e63
00fa6e45 mov eax edi
00fa6e47 sub eax edx
00fa6e49 cmp eax 0x2ee
00fa6e4e jbe 0xfa6e63
00fa6e50 mov eax dword ptr [ecx]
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
