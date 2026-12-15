# FUN_00ec50eb (0xe50eb)

- Ticket: T-180
- RVA: `0xe50eb` / VA: `0xec50eb` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 151 bytes, decoded 151 bytes, 43 instructions
- Body SHA256: `0b21f124710d4a002542f6e4a86dbac1b720c063452642588e6edd4848fa30d0`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-180-0xe50eb.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xe50eb.txt`

<!-- procedure-contracts: 0xe50eb -->

## Observed static contract
- Branches: calls_direct:2, calls_indirect:1, jumps_conditional:5, jumps_direct:1, returns:1
- Direct callees observed: 0x1568dc (FUN_00f368dc), 0x1346e8 (FUN_00f146e8)
- Direct callers observed (8 total, sample): 0xc468f (FUN_00ea4547), 0xcb3b4 (FUN_00eab253), 0xcf35a (FUN_00eaf062), 0xdc6a1 (FUN_00ebc5cb), 0xe69c4 (FUN_00ec6978), 0xeb0f5 (FUN_00ecaf59)
- Mnemonic profile (top): mov:7, movss:7, comiss:5, jbe:5, push:4, pop:4, call:3, addss:2, movaps:2, xorps:2, jmp:1, ret:1
- SSE/FPU mnemonics observed: addss, comiss, movss
- Stack/frame memory operands: 0
- Image immediates referenced (sample): 0x11fd04c, 0xec517f, 0x11ff180, 0xec517f, 0xec517f, 0xec517f, 0xec517f, 0xf368dc

## Supported behavioral claims
This body a 43-instruction float-bounds gate. It compares [esi + 0x78] against [0x11fd04c] and two sums of [esi + 0xe4] with [esi + 0xe8] or [esi + 0xec] against [esi + 0x70] and [esi + 0x74] using comiss with sign-flip constant [0x11ff180]. On all bounds passing it calls 0xf368dc with [esi + 0xb4], a virtual [eax + 0x16c], then 0xf146e8 and tail-jumps to 0xf14769; otherwise it returns. The scout census records 2 direct call sites and no observed callers.

These claims are static instruction-level observations over the full decoded body, retained
disassembly and scout census. No literal string is quoted: the absolute data references in
this family did not resolve to readable NUL-terminated text in this capture, so every claim
rests on decoded operands, call targets and mnemonics only. No claim is made about behavior
at runtime. The shared helpers named above are only identified by their call edges; their
own semantics are not claimed here.

The twelve bodies form a directly observed interface-action object and selection-mask family. Five small wrappers 0xe4c8f, 0xe4cd4, 0xe4d1f, 0xe5918 and 0xe595c allocate 0x158-byte objects through 0x110c613 with distinct class pointers, zero them via 0xe5458d and call their own constructors. Two initializers 0xe6ab8 and 0xe6bc0 share 0xe81910, 0xdf1409 and 0xec3ee5, with 0xe6bc0 adding field copies from [ebx + 0x478]. The dispatcher 0xe4f28 calls the in-set helpers 0xe595c, 0xe4d1f and 0xe5918 and performs virtual dispatch; 0xe50eb applies float bounds with comiss before virtual calls. The selection routines 0xe5d58, 0xe882e and 0xe9679 walk mask arrays at [object + 0xac] bounded by [object + 0xa8], resolving entries with 0xf14818 and 0xf146cb and reporting through virtuals. All groupings rest on observed call edges, operands and mnemonics from the retained disassembly and scout census, with no runtime game behavior claimed.

## Unknowns
- The internal structure layouts and exact argument types are not established from bytes
  alone; only observed operands and call targets are reported.
- No stack layout, calling-convention detail beyond observed operands, or return-value
  contract is inferred where the disassembly does not show it.
- The absolute data references could not be read as text; no message or file tag is claimed.
- No runtime observation, allocation-size semantic or GPU/runtime equivalence is claimed.

## Disassembly excerpt (first 32 instructions of 43)
```asm
00ec50eb push esi
00ec50ec mov esi ecx
00ec50ee push edi
00ec50ef mov ecx dword ptr [esi + 0x14]
00ec50f2 movss xmm0 dword ptr [esi + 0x78]
00ec50f7 comiss xmm0 dword ptr [0x11fd04c]
00ec50fe mov edi dword ptr [ecx + 0x4b8]
00ec5104 jbe 0xec517f
00ec5106 movss xmm1 dword ptr [esi + 0xe8]
00ec510e movss xmm3 dword ptr [esi + 0xe4]
00ec5116 movss xmm4 dword ptr [0x11ff180]
00ec511e addss xmm1 xmm3
00ec5122 movss xmm2 dword ptr [esi + 0x70]
00ec5127 movaps xmm0 xmm1
00ec512a xorps xmm0 xmm4
00ec512d comiss xmm2 xmm0
00ec5130 jbe 0xec517f
00ec5132 comiss xmm1 xmm2
00ec5135 jbe 0xec517f
00ec5137 movss xmm1 dword ptr [esi + 0xec]
00ec513f movss xmm2 dword ptr [esi + 0x74]
00ec5144 addss xmm1 xmm3
00ec5148 movaps xmm0 xmm1
00ec514b xorps xmm0 xmm4
00ec514e comiss xmm2 xmm0
00ec5151 jbe 0xec517f
00ec5153 comiss xmm1 xmm2
00ec5156 jbe 0xec517f
00ec5158 push dword ptr [esi + 0xb4]
00ec515e call 0xf368dc
00ec5163 mov ecx dword ptr [esi + 0x14]
00ec5166 mov eax dword ptr [ecx]
```

## Acceptance
The per-RVA result in [T-180 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t180.json) binds this
page, the capture, the exact body and an independent instruction-level review.
`python tools/check_t180.py --record` reproduces the byte, decode, call and page checks; a
structural PASS is not a semantic acceptance. All twelve pages share one boundary gate run at
the batch boundary.

## Limits
No page in this family counts a GPU candidate as accepted semantics; every claim above is
static instruction-level evidence, and no runtime observation supports any statement here.
