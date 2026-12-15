# FUN_00deb4bb (0xb4bb)

- Ticket: T-209
- RVA: `0xb4bb` / VA: `0xdeb4bb` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 87 bytes, decoded 87 bytes, 37 instructions
- Body SHA256: `ab8bba9c4c8172f615f28ee2b9f34a4e8df8cfe389d203a7a0ca4802e8b545ec`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-209-0xb4bb.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xb4bb.txt`

<!-- procedure-contracts: 0xb4bb -->

## Observed static contract
- Branches: calls_direct:3, calls_indirect:0, jumps_conditional:2, jumps_direct:0, returns:1
- Direct callees observed: 0xb605 (FUN_00deb605), 0xb522 (FUN_00deb522), 0xae90 (FUN_00deae90)
- Direct callers observed (54 total, sample): 0x4344 (unnamed), 0x5d13 (unnamed), 0x6808 (unnamed), 0x6f61 (unnamed), 0xb4ae (FUN_00deb467), 0xb9aa (FUN_00deb949)
- Mnemonic profile (top): mov:11, push:8, lea:3, call:3, pop:3, cmp:2, add:1, sub:1, sar:1, jbe:1, ja:1, leave:1
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 4
- Image immediates referenced (sample): 0xdeb4e8, 0xdeb50d, 0xdeb605, 0xdeb522, 0xdeae90

## Supported behavioral claims
This body a 37-instruction shared record helper and a seed of this family. It doubles the argument [ebp+8], forms edi=[ebx+0xc], subtracts [edi] from [edi+8] for a length/count, and calls 0xdeb605, 0xdeb522 and 0xdeae90. The scout census records 37 decoded instructions and the three call edges; this helper is called by 0xb467, 0xb949, 0xdbc0 and 0xdcf9.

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

## Disassembly excerpt (first 32 instructions of 37)
```asm
00deb4bb push ebp
00deb4bc mov ebp esp
00deb4be push ecx
00deb4bf push ebx
00deb4c0 push esi
00deb4c1 mov esi dword ptr [ebp + 8]
00deb4c4 mov ebx ecx
00deb4c6 push edi
00deb4c7 add esi esi
00deb4c9 lea edi [ebx + 0xc]
00deb4cc mov eax dword ptr [edi + 8]
00deb4cf sub eax dword ptr [edi]
00deb4d1 sar eax 2
00deb4d4 cmp esi eax
00deb4d6 jbe 0xdeb4e8
00deb4d8 cmp esi 0x3fffffff
00deb4de ja 0xdeb50d
00deb4e0 push esi
00deb4e1 mov ecx edi
00deb4e3 call 0xdeb605
00deb4e8 mov eax dword ptr [ebx + 4]
00deb4eb mov ecx edi
00deb4ed mov dword ptr [ebp - 4] eax
00deb4f0 lea eax [ebp - 4]
00deb4f3 push eax
00deb4f4 push esi
00deb4f5 call 0xdeb522
00deb4fa mov ecx dword ptr [ebp + 8]
00deb4fd pop edi
00deb4fe pop esi
00deb4ff mov dword ptr [ebx + 0x1c] ecx
00deb502 lea eax [ecx - 1]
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
