# FUN_00dedbc0 (0xdbc0)

- Ticket: T-209
- RVA: `0xdbc0` / VA: `0xdedbc0` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 173 bytes, decoded 173 bytes, 52 instructions
- Body SHA256: `813b42ca355d07bfd1fb8cb00bad7ac9e1ef53ab4178ac4f6882bd21eca1f589`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-209-0xdbc0.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xdbc0.txt`

<!-- procedure-contracts: 0xdbc0 -->

## Observed static contract
- Branches: calls_direct:3, calls_indirect:1, jumps_conditional:6, jumps_direct:1, returns:1
- Direct callees observed: 0x73b10 (FUN_00e53b10), 0xb4bb (FUN_00deb4bb), 0xdd79 (FUN_00dedd79)
- Direct callers observed (4 total, sample): 0xb227c (FUN_00e9221f), 0xb22db (FUN_00e92292), 0xb3235 (FUN_00e931d8), 0xb3294 (FUN_00e9324b)
- Mnemonic profile (top): mov:7, push:6, cmp:5, call:4, jae:3, movss:2, mulss:2, pop:2, jbe:2, add:2, movd:2, cvtdq2pd:2
- SSE/FPU mnemonics observed: addsd, addss, comiss, divss, movss, mulss
- Stack/frame memory operands: 2
- Image immediates referenced (sample): 0x11fd27c, 0x11fd654, 0x11fd1d4, 0xe53b10, 0xdedc12, 0xdedc03, 0xdedbf9, 0xdedc12

## Supported behavioral claims
This body a 52-instruction float helper. It loads [0x11fd27c] with movss, divides it by [esi] with divss, multiplies by [0x11fd654] and adds [0x11fd1d4] with mulss/addss, then calls 0xe53b10, pushes 8 and calls the shared helpers 0xdeb4bb and 0xdedd79. The scout census records 52 decoded instructions, two movss/two mulss and the three call edges.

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

## Disassembly excerpt (first 32 instructions of 52)
```asm
00dedbc0 push ebp
00dedbc1 mov ebp esp
00dedbc3 push ecx
00dedbc4 movss xmm0 dword ptr [0x11fd27c]
00dedbcc push esi
00dedbcd mov esi ecx
00dedbcf divss xmm0 dword ptr [esi]
00dedbd3 movss dword ptr [ebp - 4] xmm0
00dedbd8 mulss xmm0 dword ptr [0x11fd654]
00dedbe0 addss xmm0 dword ptr [0x11fd1d4]
00dedbe8 call 0xe53b10
00dedbed push 8
00dedbef pop ecx
00dedbf0 mov edx 0xfffffff
00dedbf5 cmp eax ecx
00dedbf7 jbe 0xdedc12
00dedbf9 cmp ecx edx
00dedbfb jae 0xdedc03
00dedbfd add ecx ecx
00dedbff cmp ecx eax
00dedc01 jb 0xdedbf9
00dedc03 cmp ecx eax
00dedc05 jae 0xdedc12
00dedc07 push 0x11875bc
00dedc0c call dword ptr [0x113335c]
00dedc12 mov eax dword ptr [esi + 8]
00dedc15 movd xmm0 eax
00dedc19 cvtdq2pd xmm0 xmm0
00dedc1d shr eax 0x1f
00dedc20 addsd xmm0 qword ptr [eax*8 + 0x11ff0c0]
00dedc29 cvtpd2ps xmm1 xmm0
00dedc2d mulss xmm1 dword ptr [ebp - 4]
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
