# FUN_00debc6c (0xbc6c)

- Ticket: T-209
- RVA: `0xbc6c` / VA: `0xdebc6c` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 249 bytes, decoded 249 bytes, 98 instructions
- Body SHA256: `d8e96dd2216b965d09dcb8508c29847a5f3e0ea1159de5a17aa815b8988eccfd`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-209-0xbc6c.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xbc6c.txt`

<!-- procedure-contracts: 0xbc6c -->

## Observed static contract
- Branches: calls_direct:5, calls_indirect:0, jumps_conditional:13, jumps_direct:5, returns:1
- Direct callees observed: 0x73a60 (__EH_prolog3_catch), 0xbb3d (FUN_00debb3d), 0xbb3d (FUN_00debb3d), 0xb26e (FUN_00deb26e), 0x739be (__EH_epilog3)
- Direct callers observed (1 total, sample): 0xbebe (FUN_00debd77)
- Mnemonic profile (top): mov:42, push:13, cmp:12, je:6, call:5, jne:5, jmp:5, jae:2, lea:2, pop:2, and:1, setb:1
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 15
- Image immediates referenced (sample): 0x1119236, 0xe53a60, 0xdebcb9, 0xdebcb0, 0xdebcb3, 0xdebc9f, 0xdebd29, 0xdebce2

## Supported behavioral claims
This body a 98-instruction SEH-framed catch routine. It allocates via 0xe53a60 with 0x14, clears the local [ebp-4], calls 0xdebb3d twice and the shared resolver 0xdeb26e, and closes with __EH_epilog3. The scout census records 98 decoded instructions and the five call edges.

These claims are static instruction-level observations over the full decoded body, retained
disassembly and scout census. Absolute data references are reported as image-base-relative
addresses; no quoted message or decoded parameter-name text is claimed unless the text itself
is present in the retained evidence. No claim is made about runtime behavior. The shared
helpers named above are identified only by their call edges; their own semantics are not
claimed here.

The twelve bodies form one directly evidenced SEH-constructor and numeric
conversion family of BZCC 2.0.185. The shared record helper 0xdeb4bb is called
by 0xb467, 0xb949, 0xdbc0 and 0xdcf9; 0xdeb7f0 is shared by 0xb467, 0xb9d9,
0xdcf9, 0xe05b and 0xe07d. 0xb467 and 0xdcf9 are structurally identical SEH
constructors, as are the record-copy helpers 0xb9d9, 0xe05b and 0xe07d.
0xb949 and 0xdfcd use movd/cvtdq2pd/addsd for integer-to-float conversion and
0xdbc0 uses divss/mulss/addss. 0xbc6c and 0xbd77 are SEH catch frames.
All groupings rest on observed call edges, operands and mnemonics from the
retained disassembly and scout census; no runtime game behavior is claimed.

## Unknowns
- The internal structure layouts and exact argument types are not established from bytes
  alone; only observed operands and call targets are reported.
- No stack layout, calling-convention detail beyond observed operands, or return-value
  contract is inferred where the disassembly does not show it.
- Several absolute data references (jump tables, pointer tables) are not readable text;
  they remain as addresses only and carry no quoted message.
- No runtime observation, allocation-size semantic or GPU/runtime equivalence is claimed.

## Disassembly excerpt (first 32 instructions of 98)
```asm
00debc6c push 0x14
00debc6e mov eax 0x1119236
00debc73 call 0xe53a60
00debc78 mov eax ecx
00debc7a mov dword ptr [ebp - 0x1c] eax
00debc7d and dword ptr [ebp - 4] 0
00debc81 mov dl 1
00debc83 mov ecx dword ptr [eax]
00debc85 mov ebx dword ptr [ebp + 0x14]
00debc88 mov edi dword ptr [ebp + 8]
00debc8b mov dword ptr [ebp - 0x20] ebx
00debc8e mov eax dword ptr [ecx + 4]
00debc91 mov byte ptr [ebp - 0x18] dl
00debc94 cmp byte ptr [eax + 0xd] 0
00debc98 jne 0xdebcb9
00debc9a mov ecx dword ptr [ebp + 0x10]
00debc9d mov esi dword ptr [ecx]
00debc9f cmp esi dword ptr [eax + 0x10]
00debca2 mov ecx eax
00debca4 setb dl
00debca7 mov byte ptr [ebp - 0x18] dl
00debcaa jae 0xdebcb0
00debcac mov eax dword ptr [eax]
00debcae jmp 0xdebcb3
00debcb0 mov eax dword ptr [eax + 8]
00debcb3 cmp byte ptr [eax + 0xd] 0
00debcb7 je 0xdebc9f
00debcb9 mov esi ecx
00debcbb test dl dl
00debcbd je 0xdebd29
00debcbf mov edx dword ptr [ebp - 0x1c]
00debcc2 mov eax dword ptr [edx]
```

## Acceptance
The per-RVA result in [T-209 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t209.json) binds this
page, the capture, the exact body and an independent instruction-level review.
`python tools/check_t209.py --record` reproduces the byte, decode, call and page checks; a
structural PASS is not a semantic acceptance. All twelve pages share one boundary gate run at
the batch boundary.

## Limits
No page in this family counts a GPU candidate as accepted semantics; every claim above is
static instruction-level evidence, and no runtime observation supports any statement here.
