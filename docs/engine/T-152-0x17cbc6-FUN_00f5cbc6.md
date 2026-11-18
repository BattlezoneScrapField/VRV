# FUN_00f5cbc6 (0x17cbc6)

- Ticket: T-152
- RVA: `0x17cbc6` / VA: `0xf5cbc6` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 267 bytes, decoded 267 bytes, 78 instructions
- Body SHA256: `497e9e5e576e2400eaee0c9a304e2e7a652b3b21e55264fda381dc380b59ee73`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-152-0x17cbc6.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x17cbc6.txt`

<!-- procedure-contracts: 0x17cbc6 -->

## Observed static contract
- Branches: calls_direct:6, calls_indirect:0, jumps_conditional:2, jumps_direct:1, returns:1
- Direct callees observed: 0x0x1753f8 (FUN_00f553f8), 0x0x32dd81 (FUN_0110dd81), 0x0x16b0a5 (FUN_00f4b0a5), 0x0x16b0a5 (FUN_00f4b0a5), 0x0x16b0a5 (FUN_00f4b0a5), 0x0x16b0a5 (FUN_00f4b0a5)
- Direct callers observed (1 total, sample): 0x0x17cb67 (unnamed)
- Mnemonic profile (top): mov:21, push:18, movss:8, call:6, pop:5, add:4, lea:3, stosd:3, cmp:2, je:2, xor:1, cmove:1
- SSE/FPU mnemonics observed: movss
- Stack/frame memory operands: 12
- Image immediates referenced (sample): 0xf553f8, 0x11a4d04, 0xf5cc0f, 0x11a4cc4, 0x11a4cd8, 0xf5cc14, 0x11a4cec, 0x110dd81

## Supported behavioral claims
This body constructs the `teleportal` subtype: it selects the `n3d\teleportal.cpp` vtable family (pointers at 0x11a4cc4/0x11a4cd8/0x11a4cec) from the `OMMO`/`TRIK` tag at [this+0x20], zeroes the 0x27d0 float block, copies source floats, then reads four hashed ODF float parameters via 0x16b0a5, one of which conditionally overwrites the copied second float.

These claims are static instruction-level observations over the full decoded body, retained
disassembly and scout census. The hashed 32-bit immediates passed as ODF parameter keys are
recorded as values; no claim is made about the decoded parameter-name text unless that text is
itself present in the retained evidence. `0x16b0a5` is documented in
[ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) as the ODF parameter-block float accessor;
`0x16ac31`, `0x16aad6`, `0x16aa9f` and `0x16b037` are documented as the string-copy, integer,
long-integer and float parameter accessors respectively.

The family is one of object-type constructors: the per-type pointer stored at `[this+0]`, the
zeroed subobject block and the source-float copies are directly visible in the disassembly. The
family-level interpretation rests on the shared call graph (one common initializer per member,
one shared parameter-block float accessor) and on the per-type tables referenced by the larger
members. Nothing here is a claim about runtime game behavior.

## Unknowns
- The decoded text of hashed ODF parameter keys is not established from bytes alone.
- No stack layout, calling-convention detail beyond observed operands, or return-value contract
  is inferred where the disassembly does not show it.
- No runtime observation, allocation-size semantic or GPU/runtime equivalence is claimed.

## Disassembly excerpt (first 32 instructions of 78)
```asm
00f5cbc6 push ebp
00f5cbc7 mov ebp esp
00f5cbc9 push ecx
00f5cbca push ebx
00f5cbcb push esi
00f5cbcc push edi
00f5cbcd push dword ptr [ebp + 0xc]
00f5cbd0 mov esi ecx
00f5cbd2 push dword ptr [ebp + 8]
00f5cbd5 mov dword ptr [ebp - 4] esi
00f5cbd8 call 0xf553f8
00f5cbdd lea ebx [esi + 0x27d0]
00f5cbe3 mov dword ptr [esi] 0x11a4d04
00f5cbe9 mov edi ebx
00f5cbeb xor eax eax
00f5cbed stosd dword ptr es:[edi] eax
00f5cbee stosd dword ptr es:[edi] eax
00f5cbef stosd dword ptr es:[edi] eax
00f5cbf0 cmp dword ptr [esi + 0x20] 0x414d4d4f
00f5cbf7 je 0xf5cc0f
00f5cbf9 cmp dword ptr [esi + 0x20] 0x524b4954
00f5cc00 mov eax 0x11a4cc4
00f5cc05 mov ecx 0x11a4cd8
00f5cc0a cmove eax ecx
00f5cc0d jmp 0xf5cc14
00f5cc0f mov eax 0x11a4cec
00f5cc14 push 0
00f5cc16 push eax
00f5cc17 call 0x110dd81
00f5cc1c mov edi dword ptr [ebp + 8]
00f5cc1f add esp 4
00f5cc22 mov ecx dword ptr [esi + 0xac]
```

## Acceptance
The per-RVA result in [T-152 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t152.json) binds this
page, the capture, the exact body and an independent instruction-level review.
`python tools/check_t152.py --record` reproduces the byte, decode, call and page checks; a
structural PASS is not a semantic acceptance. All twelve pages share one boundary gate run at
the batch boundary.

## Limits
No page in this family counts a GPU candidate as accepted semantics; every claim above is
static instruction-level evidence, and no runtime observation supports any statement here.
