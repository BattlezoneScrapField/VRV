# FUN_00fe9fbd (0x209fbd)

- Ticket: T-164
- RVA: `0x209fbd` / VA: `0xfe9fbd` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 217 bytes, decoded 217 bytes, 60 instructions
- Body SHA256: `1a8bfcd8a127e0b1a51c92451f4d7cf63e0a275eb61b52d5b6f03d417128fa18`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-164-0x209fbd.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x209fbd.txt`

<!-- procedure-contracts: 0x209fbd -->

## Observed static contract
- Branches: calls_direct:11, calls_indirect:1, jumps_conditional:3, jumps_direct:0, returns:1
- Direct callees observed: 0x0x73a29 (__EH_prolog3_GS), 0x0x7458d (memset), 0x0x15779 (FUN_00df5779), 0x0x20ab23 (FUN_00feab23), 0x0x1204d (FUN_00df204d), 0x0x27668 (FUN_00e07668), 0x0x15fc1 (FUN_00df5fc1), 0x0x120ed (FUN_00df20ed)
- Direct callers observed (2 total, sample): 0x0x1d0108 (FUN_00fb0094), 0x0x1e1251 (FUN_00fc0dfc)
- Mnemonic profile (top): mov:15, call:12, lea:10, push:7, and:3, cmp:3, pop:2, je:2, xor:1, test:1, cmovae:1, add:1
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 22
- Image immediates referenced (sample): 0x1126fc2, 0xe53a29, 0xe5458d, 0xdf5779, 0xfeab23, 0xfea06f, 0xdf204d, 0xfea03a

## Supported behavioral claims
This body a 60-instruction record-list serializer. It reserves 0xd8 via `push 0xd8` / `mov eax 0x1126fc2` / `call 0xe53a29`, saves esi=ecx and reads arg [ebp+8]. It zero-fills a 0xb0-byte local via 0xe5458d and calls 0xdf5779, then 0xfeab23 which returns a start/end pointer pair at [eax]/[eax+4]. `cmp esi eax` / `je 0xfea06f` skips when the range is empty. A loop at 0xfea014 steps by 0x18, builds a temporary string via 0xdf204d and 0xdf5fc1 (with `cmovae` for a 0x10-byte inline buffer), appends a separator byte 0x3b via 0xe07668 into [ebp-0xcc], and finalizes each element with 0xdf20ed. It then calls 0xdf5ccc, 0xdf5749 and the import slot dword ptr [0x113334c], restores via 0xe539d3 and ret 4.

These claims are static instruction-level observations over the full decoded body, retained
disassembly and scout census. No literal string is quoted: the absolute data references in
this family did not resolve to readable NUL-terminated text in this capture, so every claim
rests on decoded operands, call targets and mnemonics only. No claim is made about behavior
at runtime. The shared helpers named above are only identified by their call edges; their
own semantics are not claimed here.

The twelve bodies share a directly observed lazy-construction and catalog-building spine.
The guarded factories (0x207695, 0x2089b6, 0x20b477) test globals 0x12a2400, 0x12a2408
and 0x12a2410, probe 0xfe8a1a at byte [eax+4] and allocate either of two sizes through
0xe52e5d and 0xe5458d. The constructors (0x2075f5, 0x208eae) and catalog builders
(0x207f31, 0x208839, 0x208748) stamp vtables into sub-records and register through import
slots dword ptr [0x1133078], [0x1133d50] and [0x1133d5c], with virtual calls through
`call dword ptr [edx+0x40]` and `[edx+4]`; no callee is statically named for these slots.
The remaining members dispatch registration (0x207711), strip quote bytes 0x22/0x93/0x94
(0x209d61), serialize record lists through a 0x18-byte stride (0x209fbd) and index a
0x70-stride table through globals 0x16bb540/0x16bb53c (0x20af12). No float or SSE
instruction appears in this family; all groupings rest on observed call edges, operands
and mnemonics, with no runtime game behavior claimed.

## Unknowns
- The internal structure layouts and exact argument types are not established from bytes
  alone; only observed operands and call targets are reported.
- No stack layout, calling-convention detail beyond observed operands, or return-value
  contract is inferred where the disassembly does not show it.
- The absolute data references could not be read as text; no message or file tag is claimed.
- No runtime observation, allocation-size semantic or GPU/runtime equivalence is claimed.

## Disassembly excerpt (first 32 instructions of 60)
```asm
00fe9fbd push 0xd8
00fe9fc2 mov eax 0x1126fc2
00fe9fc7 call 0xe53a29
00fe9fcc mov esi ecx
00fe9fce mov edi dword ptr [ebp + 8]
00fe9fd1 lea eax [ebp - 0xdc]
00fe9fd7 push 0xb0
00fe9fdc push 0
00fe9fde push eax
00fe9fdf mov dword ptr [ebp - 0xe4] edi
00fe9fe5 mov dword ptr [ebp - 0xe0] edi
00fe9feb call 0xe5458d
00fe9ff0 pop ecx
00fe9ff1 lea ecx [ebp - 0xdc]
00fe9ff7 call 0xdf5779
00fe9ffc and dword ptr [ebp - 4] 0
00fea000 mov ecx esi
00fea002 call 0xfeab23
00fea007 xor bl bl
00fea009 mov esi dword ptr [eax]
00fea00b mov eax dword ptr [eax + 4]
00fea00e cmp esi eax
00fea010 je 0xfea06f
00fea012 mov edi eax
00fea014 and dword ptr [ebp - 0x1c] 0
00fea018 lea ecx [ebp - 0x2c]
00fea01b and dword ptr [ebp - 0x18] 0
00fea01f push esi
00fea020 call 0xdf204d
00fea025 mov byte ptr [ebp - 4] 1
00fea029 test bl bl
00fea02b je 0xfea03a
```

## Acceptance
The per-RVA result in [T-164 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t164.json) binds this
page, the capture, the exact body and an independent instruction-level review.
`python tools/check_t164.py --record` reproduces the byte, decode, call and page checks; a
structural PASS is not a semantic acceptance. All twelve pages share one boundary gate run at
the batch boundary.

## Limits
No page in this family counts a GPU candidate as accepted semantics; every claim above is
static instruction-level evidence, and no runtime observation supports any statement here.
