# FUN_00dedfcd (0xdfcd)

- Ticket: T-209
- RVA: `0xdfcd` / VA: `0xdedfcd` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 107 bytes, decoded 107 bytes, 32 instructions
- Body SHA256: `14e0a0fabc2415f77823e0ef1d76b342a86049d061b4a3a8b41c97b8c88b9b3f`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-209-0xdfcd.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xdfcd.txt`

<!-- procedure-contracts: 0xdfcd -->

## Observed static contract
- Branches: calls_direct:1, calls_indirect:0, jumps_conditional:3, jumps_direct:2, returns:1
- Direct callees observed: 0xb4bb (FUN_00deb4bb)
- Direct callers observed (1 total, sample): 0xdf94 (FUN_00dede96)
- Mnemonic profile (top): mov:5, push:2, movd:2, cvtdq2pd:2, shr:2, addsd:2, cvtpd2ps:2, cmp:2, jae:2, jmp:2, pop:2, divss:1
- SSE/FPU mnemonics observed: addsd, comiss, divss
- Stack/frame memory operands: 0
- Image immediates referenced (sample): 0x11ff0c0, 0x11ff0c0, 0xdee036, 0xdee01e, 0xdee028, 0xdee028, 0xdeb4bb, 0xdedd79

## Supported behavioral claims
This body a 32-instruction SSE conversion helper. It loads [esi+8] and [esi+0x1c], uses movd/cvtdq2pd, shr 0x1f, addsd with [eax*8+0x11ff0c0] and cvtpd2ps, and calls 0xdeb4bb. The scout census records 32 decoded instructions, two movd/two cvtdq2pd and the one call edge; no message text is quoted.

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

## Disassembly excerpt (first 32 instructions of 32)
```asm
00dedfcd push esi
00dedfce mov esi ecx
00dedfd0 mov eax dword ptr [esi + 8]
00dedfd3 mov edx dword ptr [esi + 0x1c]
00dedfd6 movd xmm0 eax
00dedfda cvtdq2pd xmm0 xmm0
00dedfde shr eax 0x1f
00dedfe1 addsd xmm0 qword ptr [eax*8 + 0x11ff0c0]
00dedfea mov eax edx
00dedfec shr eax 0x1f
00dedfef cvtpd2ps xmm1 xmm0
00dedff3 movd xmm0 edx
00dedff7 cvtdq2pd xmm0 xmm0
00dedffb addsd xmm0 qword ptr [eax*8 + 0x11ff0c0]
00dee004 cvtpd2ps xmm0 xmm0
00dee008 divss xmm1 xmm0
00dee00c comiss xmm1 dword ptr [esi]
00dee00f jbe 0xdee036
00dee011 cmp edx 0x200
00dee017 jae 0xdee01e
00dee019 shl edx 3
00dee01c jmp 0xdee028
00dee01e cmp edx 0x1fffffff
00dee024 jae 0xdee028
00dee026 add edx edx
00dee028 push edx
00dee029 call 0xdeb4bb
00dee02e mov ecx esi
00dee030 pop esi
00dee031 jmp 0xdedd79
00dee036 pop esi
00dee037 ret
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
