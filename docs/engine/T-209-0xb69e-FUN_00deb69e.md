# FUN_00deb69e (0xb69e)

- Ticket: T-209
- RVA: `0xb69e` / VA: `0xdeb69e` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 93 bytes, decoded 93 bytes, 39 instructions
- Body SHA256: `daf2aaa08b1d01f0e12ce59fd2510e70337f4e1bb5ed6a1040556304ead57d49`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-209-0xb69e.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xb69e.txt`

<!-- procedure-contracts: 0xb69e -->

## Observed static contract
- Branches: calls_direct:2, calls_indirect:1, jumps_conditional:1, jumps_direct:0, returns:1
- Direct callees observed: 0xb9d9 (FUN_00deb9d9), 0xb814 (FUN_00deb814)
- Direct callers observed (5 total, sample): 0xa125a (FUN_00e811b6), 0xa12ea (FUN_00e8126f), 0xa13aa (FUN_00e812fd), 0xa13fa (FUN_00e813bd), 0x1bc1b1 (unnamed)
- Mnemonic profile (top): mov:15, push:11, pop:4, call:3, sub:1, cmp:1, jae:1, inc:1, add:1, ret:1
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 3
- Image immediates referenced (sample): 0xdeb9d9, 0xdeb6d4, 0x1185d8c, 0x1133360, 0xdeb814

## Supported behavioral claims
This body a 39-instruction routine. It reads [esi+4] into eax, dereferences [eax] into edi and [edi+4] into ebx, pushes the argument [ebp+0xc], and calls the in-family 0xdeb9d9 and 0xdeb814 with a jae range gate. The scout census records 39 decoded instructions and the two call edges.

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

## Disassembly excerpt (first 32 instructions of 39)
```asm
00deb69e push ebp
00deb69f mov ebp esp
00deb6a1 push ebx
00deb6a2 push esi
00deb6a3 mov esi ecx
00deb6a5 push edi
00deb6a6 push dword ptr [ebp + 0xc]
00deb6a9 mov eax dword ptr [esi + 4]
00deb6ac mov edi dword ptr [eax]
00deb6ae mov ebx dword ptr [edi + 4]
00deb6b1 push ebx
00deb6b2 push edi
00deb6b3 call 0xdeb9d9
00deb6b8 mov edx eax
00deb6ba mov ecx 0xffffffe
00deb6bf mov eax dword ptr [esi + 8]
00deb6c2 sub ecx eax
00deb6c4 cmp ecx 1
00deb6c7 jae 0xdeb6d4
00deb6c9 push 0x1185d8c
00deb6ce call dword ptr [0x1133360]
00deb6d4 inc eax
00deb6d5 mov ecx esi
00deb6d7 mov dword ptr [esi + 8] eax
00deb6da mov dword ptr [edi + 4] edx
00deb6dd mov dword ptr [ebx] edx
00deb6df mov eax dword ptr [esi + 4]
00deb6e2 mov eax dword ptr [eax]
00deb6e4 push eax
00deb6e5 add eax 8
00deb6e8 push eax
00deb6e9 push dword ptr [ebp + 8]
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
