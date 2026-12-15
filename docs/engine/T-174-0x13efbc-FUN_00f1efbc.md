# FUN_00f1efbc (0x13efbc)

- Ticket: T-174
- RVA: `0x13efbc` / VA: `0xf1efbc` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 670 bytes, decoded 670 bytes, 231 instructions
- Body SHA256: `2b6eb4e039c8f83b5fff0b954911c13ac6f7ebe94e3c4cef86d1ab28cad04656`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-174-0x13efbc.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x13efbc.txt`

<!-- procedure-contracts: 0x13efbc -->

## Observed static contract
- Branches: calls_direct:12, calls_indirect:20, jumps_conditional:10, jumps_direct:1, returns:1
- Direct callees observed: 0x24c5ba (FUN_0102c5ba), 0x25b9f2 (FUN_0103b9f2), 0x24c644 (FUN_0102c644), 0x1778bb (FUN_00f578bb), 0xc82c2 (FUN_00ea82c2), 0x1f3412 (FUN_00fd3412), 0x21ab93 (FUN_00ffab93), 0x21acc5 (FUN_00ffacc5)
- Direct callers observed (7 total, sample): 0x124beb (FUN_00f04b40), 0x16054c (FUN_00f40376), 0x163c9d (FUN_00f43bf6), 0x16c809 (FUN_00f4c720), 0x185330 (FUN_00f65251), 0x189bd4 (FUN_00f69a95)
- Mnemonic profile (top): push:76, mov:63, call:32, lea:22, pop:7, cmp:6, je:5, jne:5, test:4, sub:2, xor:2, and:2
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 10
- Image immediates referenced (sample): 0x123c034, 0x119ca44, 0xf1f1f3, 0xf1f012, 0x119ca50, 0x1199108, 0x1187778, 0x119ca54

## Supported behavioral claims
This body a 231-instruction cookie-framed field-binding routine (cookie [0x123c034] xor ebp at [ebp - 4], unwind 0xe52e4c). It reserves 0x10 bytes, saves esi = [ebp + 8] and edi = ecx, then issues a long sequence of virtual calls through [esi vtable]: [+0x3c] with 0x119ca44 and &[edi + 0x594], a conditional [+0x38] with 0x119ca50 when [esi + 8] equals 3, [+8] with 0x1199108 and &[edi + 0x590], [+0x3c] with 0x1187778 and a 2-bit qualifier taken from [edi + 0x46c] shr 8, further [+0x3c] calls for 0x119ca54/0x119ca60/0x119ca6c, then 0x102c5ba, 0x103b9f2 and 0x102c644 with edx = edi. More virtual calls bind 0x119ca78/0x119ca84 and 0x119ca8c, with globals [0x1263da4], [0x123d730] and [0x123d72c] gating counter increments at 0x12a2fe4/0x12a2fa4 and a 0x1198cc4 trace. It calls 0xf578bb, 0xea82c2, 0xfd3412 and 0xffab93, loops five times over 0x119b748 values at [edi + 0x7f4], calls 0xf36c88 on [edi + 0x808], and binds further fields 0x119cab8, 0x1185e00, 0x119cac4, 0x119cad0, 0x119cadc, 0x119cae4, 0x119caec and 0x119caf4. It ends with 0xffadf7, 0xf332cd and the cookie unwind, returning with ret 4. The scout census records 23 distinct direct call targets and 7 callers.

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

## Disassembly excerpt (first 32 instructions of 231)
```asm
00f1efbc push ebp
00f1efbd mov ebp esp
00f1efbf sub esp 0x10
00f1efc2 mov eax dword ptr [0x123c034]
00f1efc7 xor eax ebp
00f1efc9 mov dword ptr [ebp - 4] eax
00f1efcc push ebx
00f1efcd push esi
00f1efce mov esi dword ptr [ebp + 8]
00f1efd1 push edi
00f1efd2 push 0x119ca44
00f1efd7 mov edi ecx
00f1efd9 mov ecx esi
00f1efdb mov edx dword ptr [esi]
00f1efdd push 4
00f1efdf pop ebx
00f1efe0 push ebx
00f1efe1 lea eax [edi + 0x594]
00f1efe7 mov dword ptr [ebp - 0x10] edi
00f1efea push eax
00f1efeb call dword ptr [edx + 0x3c]
00f1efee cmp dword ptr [esi + 8] 0
00f1eff2 je 0xf1f1f3
00f1eff8 cmp dword ptr [esi + 8] 3
00f1effc jne 0xf1f012
00f1effe mov edx dword ptr [esi]
00f1f000 lea eax [edi + 0x82c]
00f1f006 push 0x119ca50
00f1f00b push ebx
00f1f00c push eax
00f1f00d mov ecx esi
00f1f00f call dword ptr [edx + 0x38]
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
