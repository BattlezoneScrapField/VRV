# FUN_00f1fadc (0x13fadc)

- Ticket: T-174
- RVA: `0x13fadc` / VA: `0xf1fadc` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 363 bytes, decoded 363 bytes, 111 instructions
- Body SHA256: `7fa70b224cedb817878dde94bc8eebefe97459b091dd3425bcf5688e2cad3523`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-174-0x13fadc.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x13fadc.txt`

<!-- procedure-contracts: 0x13fadc -->

## Observed static contract
- Branches: calls_direct:3, calls_indirect:7, jumps_conditional:3, jumps_direct:0, returns:1
- Direct callees observed: 0x22f302 (FUN_0100f302), 0x15464c (FUN_00f3464c), 0x72e4c (__security_check_cookie)
- Direct callers observed (4 total, sample): 0x124a09 (FUN_00f0498e), 0x160b5f (FUN_00f40a80), 0x185aa8 (FUN_00f65a3c), 0x18ee1b (FUN_00f6edce)
- Mnemonic profile (top): mov:40, push:25, call:10, movss:6, xor:4, lea:4, add:4, cmp:3, pop:3, and:2, je:2, sub:1
- SSE/FPU mnemonics observed: movss
- Stack/frame memory operands: 26
- Image immediates referenced (sample): 0x123c034, 0x119cb58, 0x119cb64, 0x119cb64, 0xf1fb91, 0x11bf814, 0x100f302, 0xf1fb5f

## Supported behavioral claims
This body a 111-instruction cookie-framed field-clear and matrix routine (cookie xor esp at [esp + 0x44], unwind 0xe52e4c). It aligns esp to 0xfffffff0, reserves 0x48 bytes, saves esi = ecx and the [ebp + 8] object in ecx, then calls virtual [+0x34] with 0x119cb58, 4 and &[esi + 0x754]; calls virtual [+0x5c] with 0x119cb64, 4 and &[esi + 0x844] and zeroes that dword; then calls virtual [+0x5c] with 0x119cb64, 4 and &[esi + 0x750] and zeroes that too. It loops from offset 0x758 to 0x778 in steps of 4, and for each byte at [esi + ecx + 0x798] that is nonzero it calls virtual [+0x34] with 0x11bf814 and 4 and then 0x100f302. It computes bit 6 of [esi + 0x2e8] inverted into a stack local via shr 6 / not / and 1, calls virtual [+0x3c] with 0x119cb70 and 4. When the local is nonzero it copies floats [esi + 0x130], [+0x134], [+0x138] into a 12-byte stack block and calls virtual [+0x24], then copies a 16-byte xmm block from [esi + 0xd0] and calls virtual [+0x18]. It calls 0xf3464c and returns via the cookie unwind with ret 4. The scout census records 3 distinct direct call targets and 4 callers.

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

## Disassembly excerpt (first 32 instructions of 111)
```asm
00f1fadc push ebp
00f1fadd mov ebp esp
00f1fadf and esp 0xfffffff0
00f1fae2 sub esp 0x48
00f1fae5 mov eax dword ptr [0x123c034]
00f1faea xor eax esp
00f1faec mov dword ptr [esp + 0x44] eax
00f1faf0 push esi
00f1faf1 mov esi ecx
00f1faf3 mov ecx dword ptr [ebp + 8]
00f1faf6 push edi
00f1faf7 push 0x119cb58
00f1fafc push 4
00f1fafe mov eax dword ptr [ecx]
00f1fb00 lea edi [esi + 0x754]
00f1fb06 push edi
00f1fb07 mov dword ptr [esp + 0x20] esi
00f1fb0b mov dword ptr [esp + 0x1c] ecx
00f1fb0f call dword ptr [eax + 0x34]
00f1fb12 mov ecx dword ptr [esp + 0x10]
00f1fb16 add esi 0x844
00f1fb1c push 0x119cb64
00f1fb21 push 4
00f1fb23 push esi
00f1fb24 mov eax dword ptr [ecx]
00f1fb26 call dword ptr [eax + 0x5c]
00f1fb29 mov ecx dword ptr [esp + 0x10]
00f1fb2d xor eax eax
00f1fb2f mov dword ptr [esi] eax
00f1fb31 mov esi dword ptr [esp + 0x14]
00f1fb35 push 0x119cb64
00f1fb3a mov dword ptr [esp + 0x1c] eax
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
