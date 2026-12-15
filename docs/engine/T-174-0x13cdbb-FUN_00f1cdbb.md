# FUN_00f1cdbb (0x13cdbb)

- Ticket: T-174
- RVA: `0x13cdbb` / VA: `0xf1cdbb` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 826 bytes, decoded 826 bytes, 235 instructions
- Body SHA256: `e1b0ad3f58ab131babb0059d9e5f94b36c93b35d9a750b14f2f9e3d4cdadc664`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-174-0x13cdbb.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x13cdbb.txt`

<!-- procedure-contracts: 0x13cdbb -->

## Observed static contract
- Branches: calls_direct:25, calls_indirect:7, jumps_conditional:39, jumps_direct:5, returns:1
- Direct callees observed: 0x739f5 (__EH_prolog3), 0x197542 (FUN_00f77542), 0x156ad3 (FUN_00f36ad3), 0x156c88 (FUN_00f36c88), 0x1d39a1 (FUN_00fb39a1), 0x156c38 (FUN_00f36c38), 0x28b228 (FUN_0106b228), 0x222262 (FUN_01002262)
- Direct callers observed (4 total, sample): 0x140194 (FUN_00f200f9), 0x140535 (FUN_00f20282), 0x140596 (FUN_00f20282), 0x16b27b (FUN_00f4b1d8)
- Mnemonic profile (top): mov:41, call:32, push:28, je:21, test:21, cmp:20, jne:17, lea:10, pop:9, and:6, jmp:5, xor:4
- SSE/FPU mnemonics observed: comiss, movss
- Stack/frame memory operands: 23
- Image immediates referenced (sample): 0x1120fd9, 0xe539f5, 0xf1cdf7, 0xf1cdf7, 0xf1cdf7, 0xf77542, 0xf1ce60, 0xf36ad3

## Supported behavioral claims
This body a 235-instruction cookie-framed state-transition routine, the largest in this family. It allocates a 0x38-byte frame with 0xe539f5 and a return address 0x1120fd9, stores [ebx + 0x478] at [ebp - 0x14], and may call [vtable + 0xcc] and 0xf77542 depending on [ebx + 0x47c] and byte [esi + 0x33a7]. A dispatch on the [ebp + 8] argument compares against 2 and 1: the nonzero branch calls 0xf36ad3 and 0xf36c88, gates on both pointers and [vtable + 0xcc], calls [vtable + 0x21c] with 0x1f4 and, when [0x126c334] is zero and the two [+0x2e8] fields have no 0xc0 bits, calls 0xfb39a1 with both indices masked to 0xf. The case-1 branch zeroes six dwords at [ebx + 0x710] and [ebx + 0x454] with rep stosd and calls 0xf36c38 and 0x106b228. A long body tests bit 0x100 of [ebx + 0x2e8], globals [0x123d730] and [0x126c334], uses comiss against [edi + 0x2fc8], builds two 0x1198cc4 strings through 0xdf6406/0xfe5995/0xfe5629/0xdf20ed, calls 0xefde4d, [global + 0x34]/[+0x3c]/[+0x38], 0xfb3801, 0xfb39a1 and increments two 0x5b-strided counters at 0x12a2fe4 and 0x12a2fa4. A tail branch calls 0xf1c847 or 0xf428a8, clears [ebx + 0x47c] through a virtual call, releases two pointers with 0xe810e6, calls 0xe5458d and 0xe539be and returns with ret 4. The scout census records 20 distinct direct call targets and 4 callers, including the in-family caller 0x1400f9.

These claims are static instruction-level observations over the full decoded body, retained
disassembly and scout census. No literal string is quoted: the absolute data references in
this family did not resolve to readable NUL-terminated text in this capture, so every claim
rests on decoded operands, call targets and mnemonics only. No claim is made about behavior
at runtime. The shared helpers named above are only identified by their call edges; their
own semantics are not claimed here.

The twelve bodies form a directly observed object-entity lifecycle family. Most are stack-cookie-framed routines sharing the allocator 0xe5458d, the free 0xe52e4c and the matrix helpers 0x1097d70/0x10975e0: 0x13cb00 binds an object matrix and settles a virtual selection, 0x13e154 resets entity state including a 16-byte block at [+0x7d0], 0x13ef16 synchronizes matrix fields, 0x1418cb copies a matrix through 0xffe2c7/0x1116630, and 0x13efbc (231 instructions) binds a long list of named fields through virtual calls. A second cluster manages a 0x5b-strided byte array at [+0x798..0x778]: 0x13fadc clears and 0x13fc47 restores those fields, while 0x1419e5 (177 instructions) runs a five-iteration scalar-projective transform with mulss/addss chains. State transitions 0x13cdbb (235 instructions), 0x1400f9 and 0x140ae4 gate on flag bits such as 0xc0, 0x100 and 0x40 and contain a directly observed in-set call edge 0x1400f9 -> 0x13cdbb. Optional resources are handled by 0x13d61d. All groupings rest on observed call edges, operands and mnemonics from the retained disassembly and scout census, with no runtime game behavior claimed.

## Unknowns
- The internal structure layouts and exact argument types are not established from bytes
  alone; only observed operands and call targets are reported.
- No stack layout, calling-convention detail beyond observed operands, or return-value
  contract is inferred where the disassembly does not show it.
- The absolute data references could not be read as text; no message or file tag is claimed.
- No runtime observation, allocation-size semantic or GPU/runtime equivalence is claimed.

## Disassembly excerpt (first 32 instructions of 235)
```asm
00f1cdbb push 0x38
00f1cdbd mov eax 0x1120fd9
00f1cdc2 call 0xe539f5
00f1cdc7 mov ebx ecx
00f1cdc9 cmp dword ptr [ebx + 0x47c] 0
00f1cdd0 mov esi dword ptr [ebx + 0x478]
00f1cdd6 mov dword ptr [ebp - 0x14] esi
00f1cdd9 je 0xf1cdf7
00f1cddb mov eax dword ptr [ebx]
00f1cddd call dword ptr [eax + 0xcc]
00f1cde3 test al al
00f1cde5 je 0xf1cdf7
00f1cde7 cmp byte ptr [esi + 0x33a7] 0
00f1cdee je 0xf1cdf7
00f1cdf0 mov ecx ebx
00f1cdf2 call 0xf77542
00f1cdf7 push 2
00f1cdf9 pop eax
00f1cdfa cmp dword ptr [ebp + 8] eax
00f1cdfd je 0xf1ce60
00f1cdff mov ecx ebx
00f1ce01 call 0xf36ad3
00f1ce06 mov esi eax
00f1ce08 mov ecx esi
00f1ce0a call 0xf36c88
00f1ce0f mov edi eax
00f1ce11 test esi esi
00f1ce13 je 0xf1ce60
00f1ce15 test edi edi
00f1ce17 je 0xf1ce60
00f1ce19 mov edx dword ptr [edi]
00f1ce1b mov ecx edi
```

## Acceptance
The per-RVA result in [T-174 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t174.json) binds this
page, the capture, the exact body and an independent instruction-level review.
`python tools/check_t174.py --record` reproduces the byte, decode, call and page checks; a
structural PASS is not a semantic acceptance. All twelve pages share one boundary gate run at
the batch boundary.

## Limits
No page in this family counts a GPU candidate as accepted semantics; every claim above is
static instruction-level evidence, and no runtime observation supports any statement here.
