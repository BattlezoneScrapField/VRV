# FUN_00fb8d1f (0x1d8d1f)

- Ticket: T-177
- RVA: `0x1d8d1f` / VA: `0xfb8d1f` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 314 bytes, decoded 314 bytes, 96 instructions
- Body SHA256: `83a26e2f24a29140e43df1c2d078f0422ddf1a37a30678fdbee37c14d4c82440`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-177-0x1d8d1f.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1d8d1f.txt`

<!-- procedure-contracts: 0x1d8d1f -->

## Observed static contract
- Branches: calls_direct:7, calls_indirect:0, jumps_conditional:8, jumps_direct:0, returns:1
- Direct callees observed: 0x1d6d91 (FUN_00fb6d91), 0xda9c (FUN_00deda9c), 0x1e0236 (FUN_00fc0236), 0x1e06f4 (FUN_00fc06f4), 0x1e07bc (FUN_00fc07bc), 0x1bc504 (FUN_00f9c504), 0x1bc5ae (FUN_00f9c5ae)
- Direct callers observed (2 total, sample): 0x1ed2db (FUN_00fcc91e), 0x1ed53b (FUN_00fcd2f9)
- Mnemonic profile (top): mov:34, push:14, add:12, call:7, cmp:7, je:3, pop:3, test:2, jl:2, sub:1, xor:1, and:1
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 19
- Image immediates referenced (sample): 0xfb6d91, 0xfb8d51, 0xfb8d51, 0x11b27a8, 0xdeda9c, 0xfb8e1e, 0xfb8df9, 0xfc0236

## Supported behavioral claims
This body a 96-instruction row-count updater. It calls the in-set lazy getter 0x1d6d91 and, when byte [0x129aa2b] is nonzero and the result is nonzero, calls 0xdeda9c with literals 0x11b27a8 and argument ebx. It masks ebx with 0x1ff and loops over count [0x129aa58] with source stride 0xf70 and destination stride 0x3e010. For cells whose byte [edx + [0x129aa54] + 0xc] is not 1 or 2, it multiplies the ring index by 0x1f0, calls 0x1e0236, updates dword [edx + ecx + 4] to the maximum of ebx and the existing value with cmovl, calls 0x1e06f4 and 0x1e07bc, then stores ebx into [esi + 0x234]. When byte [0x129aa0d] is zero it scans edi from 0 to 0x198000 in steps of 0xcc, calling 0x1bc504 and 0x1bc5ae on a true result. The scout census records 7 distinct direct call targets and no observed callers.

These claims are static instruction-level observations over the full decoded body, retained
disassembly and scout census. No literal string is quoted: the absolute data references in
this family did not resolve to readable NUL-terminated text in this capture, so every claim
rests on decoded operands, call targets and mnemonics only. No claim is made about behavior
at runtime. The shared helpers named above are only identified by their call edges; their
own semantics are not claimed here.

The twelve bodies form a directly observed grid/cell spatial tracking family. The shared layout uses 0xf70-byte cells, 0x3e010-byte rows and a 0x1ff ring index with 0x1f0-byte ring slots, reached through globals [0x129aa54] (cell base) and [0x129aa58] (cell count). Two lazy singleton getters 0x1d6c85 and 0x1d6d91 build import-backed objects guarded by [0xb673d33]/[0xb673f3c] and [0xb673d32]/[0xb673d34]; 0x1d8d1f calls 0x1d6d91. Flag helpers 0x1d51ca and 0x1d5851 toggle bit 0 of hash-lookup results, while 0x1d5bc9 and 0x1d33a7 update and serialize cell fields through the shared 0x1d8c57 packet writer. The 369-instruction serializer 0x1d790f writes name and ring-slot records, and 0x1d9c0d/0x1d9cb5/0x1da4f9 scan, filter and write cells, with in-set edges 0x1d8d1f -> 0x1d6d91 and 0x1d9cb5 -> 0x1d9c0d. All groupings rest on observed call edges, operands and mnemonics from the retained disassembly and scout census, with no runtime game behavior claimed.

## Unknowns
- The internal structure layouts and exact argument types are not established from bytes
  alone; only observed operands and call targets are reported.
- No stack layout, calling-convention detail beyond observed operands, or return-value
  contract is inferred where the disassembly does not show it.
- The absolute data references could not be read as text; no message or file tag is claimed.
- No runtime observation, allocation-size semantic or GPU/runtime equivalence is claimed.

## Disassembly excerpt (first 32 instructions of 96)
```asm
00fb8d1f push ebp
00fb8d20 mov ebp esp
00fb8d22 sub esp 0x10
00fb8d25 push ebx
00fb8d26 push esi
00fb8d27 mov esi ecx
00fb8d29 push edi
00fb8d2a mov dword ptr [ebp - 4] esi
00fb8d2d call 0xfb6d91
00fb8d32 cmp byte ptr [0x129aa2b] 0
00fb8d39 mov ebx dword ptr [ebp + 8]
00fb8d3c je 0xfb8d51
00fb8d3e test eax eax
00fb8d40 je 0xfb8d51
00fb8d42 push ebx
00fb8d43 push 0x11b27a8
00fb8d48 push eax
00fb8d49 call 0xdeda9c
00fb8d4e add esp 0xc
00fb8d51 xor edi edi
00fb8d53 mov eax ebx
00fb8d55 mov ecx edi
00fb8d57 and eax 0x1ff
00fb8d5c mov dword ptr [ebp - 0x10] eax
00fb8d5f mov dword ptr [ebp - 8] ecx
00fb8d62 cmp dword ptr [0x129aa58] ecx
00fb8d68 jle 0xfb8e1e
00fb8d6e mov esi edi
00fb8d70 mov dword ptr [ebp - 0xc] edi
00fb8d73 mov dword ptr [ebp + 8] esi
00fb8d76 mov edx edi
00fb8d78 mov eax dword ptr [0x129aa54]
```

## Acceptance
The per-RVA result in [T-177 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t177.json) binds this
page, the capture, the exact body and an independent instruction-level review.
`python tools/check_t177.py --record` reproduces the byte, decode, call and page checks; a
structural PASS is not a semantic acceptance. All twelve pages share one boundary gate run at
the batch boundary.

## Limits
No page in this family counts a GPU candidate as accepted semantics; every claim above is
static instruction-level evidence, and no runtime observation supports any statement here.
