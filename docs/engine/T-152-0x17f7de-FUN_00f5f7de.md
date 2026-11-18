# FUN_00f5f7de (0x17f7de)

- Ticket: T-152
- RVA: `0x17f7de` / VA: `0xf5f7de` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 696 bytes, decoded 696 bytes, 175 instructions
- Body SHA256: `d5ed6596a2c374309a15b940759d7d71f4a8f67c65bd5028663255e56cc0440b`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-152-0x17f7de.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x17f7de.txt`

<!-- procedure-contracts: 0x17f7de -->

## Observed static contract
- Branches: calls_direct:16, calls_indirect:0, jumps_conditional:2, jumps_direct:0, returns:1
- Direct callees observed: 0x0x173e08 (FUN_00f53e08), 0x0x7458d (memset), 0x0x16b0a5 (FUN_00f4b0a5), 0x0x16b0a5 (FUN_00f4b0a5), 0x0x16b0a5 (FUN_00f4b0a5), 0x0x16b0a5 (FUN_00f4b0a5), 0x0x16b0a5 (FUN_00f4b0a5), 0x0x16b0a5 (FUN_00f4b0a5)
- Direct callers observed (1 total, sample): 0x0x17f7c6 (unnamed)
- Mnemonic profile (top): push:40, mov:38, movss:30, pop:23, call:16, lea:14, add:4, cmp:2, maxss:2, jl:1, jle:1, and:1
- SSE/FPU mnemonics observed: addss, maxss, movss
- Stack/frame memory operands: 18
- Image immediates referenced (sample): 0xf53e08, 0x11a5528, 0xe5458d, 0xf4b0a5, 0xf4b0a5, 0xf4b0a5, 0xf4b0a5, 0xf4b0a5

## Supported behavioral claims
This body constructs the 0x2b90-offset subtype: EH prologue, memset of a 0x38-byte block, a source-float copy from 0x2b94 and a series of hashed ODF float parameter reads through 0x16b0a5.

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

## Disassembly excerpt (first 32 instructions of 175)
```asm
00f5f7de push ebp
00f5f7df mov ebp esp
00f5f7e1 push ecx
00f5f7e2 push ebx
00f5f7e3 push esi
00f5f7e4 push edi
00f5f7e5 push dword ptr [ebp + 0xc]
00f5f7e8 mov edi dword ptr [ebp + 8]
00f5f7eb mov ebx ecx
00f5f7ed push edi
00f5f7ee mov dword ptr [ebp - 4] ebx
00f5f7f1 call 0xf53e08
00f5f7f6 push 0x38
00f5f7f8 lea esi [ebx + 0x2b90]
00f5f7fe mov dword ptr [ebx] 0x11a5528
00f5f804 push 0
00f5f806 push esi
00f5f807 call 0xe5458d
00f5f80c movss xmm0 dword ptr [edi + 0x2b94]
00f5f814 lea eax [ebx + 0x2b94]
00f5f81a pop ecx
00f5f81b pop ecx
00f5f81c mov ecx dword ptr [ebx + 0xac]
00f5f822 mov edx 0x889777f5
00f5f827 movss dword ptr [esp] xmm0
00f5f82c push eax
00f5f82d push 0x7d7cbf92
00f5f832 call 0xf4b0a5
00f5f837 movss xmm0 dword ptr [edi + 0x2ba0]
00f5f83f lea eax [ebx + 0x2ba0]
00f5f845 pop ecx
00f5f846 pop ecx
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
