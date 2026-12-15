# FUN_00dee07d (0xe07d)

- Ticket: T-209
- RVA: `0xe07d` / VA: `0xdee07d` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 32 bytes, decoded 32 bytes, 12 instructions
- Body SHA256: `97fc7980c48c908c03729911b7a95211b8e0f66aeebf06aee717d5ca59c3b139`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-209-0xe07d.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xe07d.txt`

<!-- procedure-contracts: 0xe07d -->

## Observed static contract
- Branches: calls_direct:1, calls_indirect:0, jumps_conditional:0, jumps_direct:0, returns:1
- Direct callees observed: 0xb7f0 (FUN_00deb7f0)
- Direct callers observed (1 total, sample): 0xdcb5 (FUN_00dedc6d)
- Mnemonic profile (top): mov:6, push:3, call:1, pop:1, ret:1
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 3
- Image immediates referenced (sample): 0xdeb7f0

## Supported behavioral claims
This body a 12-instruction record-copy helper parallel to 0xe05b. It pushes [ebp+8] and [ebp+0xc] to 0xdeb7f0, dereferences [ecx] twice and stores the result into [eax+8], then writes zero to the byte [eax+0xc] and returns with ret 0x14. The scout census records 12 decoded instructions and the one call edge.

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

## Disassembly excerpt (first 32 instructions of 12)
```asm
00dee07d push ebp
00dee07e mov ebp esp
00dee080 push dword ptr [ebp + 0xc]
00dee083 push dword ptr [ebp + 8]
00dee086 call 0xdeb7f0
00dee08b mov ecx dword ptr [ebp + 0x14]
00dee08e mov ecx dword ptr [ecx]
00dee090 mov ecx dword ptr [ecx]
00dee092 mov dword ptr [eax + 8] ecx
00dee095 mov byte ptr [eax + 0xc] 0
00dee099 pop ebp
00dee09a ret 0x14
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
