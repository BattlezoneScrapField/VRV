# FUN_00debd77 (0xbd77)

- Ticket: T-209
- RVA: `0xbd77` / VA: `0xdebd77` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 346 bytes, decoded 346 bytes, 132 instructions
- Body SHA256: `c85a807b97359efbcb28a08229a4d61586414f55bba29910226d76cef8700cf8`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-209-0xbd77.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xbd77.txt`

<!-- procedure-contracts: 0xbd77 -->

## Observed static contract
- Branches: calls_direct:4, calls_indirect:0, jumps_conditional:22, jumps_direct:10, returns:1
- Direct callees observed: 0x73a60 (__EH_prolog3_catch), 0xbb3d (FUN_00debb3d), 0xbc6c (FUN_00debc6c), 0x739be (__EH_epilog3)
- Direct callers observed (1 total, sample): 0xbf97 (FUN_00debee3)
- Mnemonic profile (top): mov:45, push:23, cmp:22, jmp:10, je:9, jne:7, jae:5, call:4, and:1, jbe:1, cmovne:1, test:1
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 22
- Image immediates referenced (sample): 0x1119251, 0xe53a60, 0xdebdae, 0xdebb3d, 0xdebec7, 0xdebdca, 0xdebead, 0xdebd9f

## Supported behavioral claims
This body a 132-instruction SEH-framed catch routine. It allocates via 0xe53a60 with 0x1c, tests [ebx+4] against zero, calls 0xdebb3d and the in-family 0xdebc6c, and closes with __EH_epilog3. The scout census records 132 decoded instructions and the four call edges.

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

## Disassembly excerpt (first 32 instructions of 132)
```asm
00debd77 push 0x1c
00debd79 mov eax 0x1119251
00debd7e call 0xe53a60
00debd83 mov ebx ecx
00debd85 mov edx dword ptr [ebp + 0x14]
00debd88 and dword ptr [ebp - 4] 0
00debd8c cmp dword ptr [ebx + 4] 0
00debd90 mov edi dword ptr [ebp + 8]
00debd93 mov dword ptr [ebp - 0x18] edx
00debd96 mov dword ptr [ebp - 0x24] edx
00debd99 jne 0xdebdae
00debd9b push edx
00debd9c push ecx
00debd9d push dword ptr [ebx]
00debd9f push 1
00debda1 push edi
00debda2 mov ecx ebx
00debda4 call 0xdebb3d
00debda9 jmp 0xdebec7
00debdae mov esi dword ptr [ebx]
00debdb0 mov ecx dword ptr [ebp + 0xc]
00debdb3 cmp ecx dword ptr [esi]
00debdb5 jne 0xdebdca
00debdb7 mov esi dword ptr [ebp + 0x10]
00debdba mov eax dword ptr [esi]
00debdbc cmp eax dword ptr [ecx + 0x10]
00debdbf jae 0xdebead
00debdc5 push edx
00debdc6 push ecx
00debdc7 push ecx
00debdc8 jmp 0xdebd9f
00debdca cmp ecx esi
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
