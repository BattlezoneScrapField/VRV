# FUN_00f5eaf0 (0x17eaf0)

- Ticket: T-152
- RVA: `0x17eaf0` / VA: `0xf5eaf0` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 880 bytes, decoded 880 bytes, 215 instructions
- Body SHA256: `89238afeffceb85b307b3d5f0c84a359558ea19a38f00cde6399731f1a05af36`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-152-0x17eaf0.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x17eaf0.txt`

<!-- procedure-contracts: 0x17eaf0 -->

## Observed static contract
- Branches: calls_direct:27, calls_indirect:0, jumps_conditional:1, jumps_direct:0, returns:1
- Direct callees observed: 0x0x739f5 (__EH_prolog3), 0x0x1613a3 (FUN_00f413a3), 0x0x7458d (memset), 0x0x16b0a5 (FUN_00f4b0a5), 0x0x16b0a5 (FUN_00f4b0a5), 0x0x16b0a5 (FUN_00f4b0a5), 0x0x16b0a5 (FUN_00f4b0a5), 0x0x16b0a5 (FUN_00f4b0a5)
- Direct callers observed (1 total, sample): 0x0x17ead8 (unnamed)
- Mnemonic profile (top): push:68, mov:53, call:27, lea:22, movss:18, pop:10, add:7, movzx:6, and:1, test:1, je:1, ret:1
- SSE/FPU mnemonics observed: movss
- Stack/frame memory operands: 13
- Image immediates referenced (sample): 0x112302c, 0xe539f5, 0xf413a3, 0x11a5280, 0xe5458d, 0xf4b0a5, 0xf4b0a5, 0xf4b0a5

## Supported behavioral claims
This body the large constructor for the subtype at offset 0x4510, whose per-type table begins at 0x11a5280 with the `undefquat` / `Contact_Region` names; it memsets a 0xb8-byte block and reads hashed ODF float parameters via 0x16b0a5 and 0x16ac31.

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

## Disassembly excerpt (first 32 instructions of 215)
```asm
00f5eaf0 push 4
00f5eaf2 mov eax 0x112302c
00f5eaf7 call 0xe539f5
00f5eafc mov edi ecx
00f5eafe mov dword ptr [ebp - 0x10] edi
00f5eb01 push dword ptr [ebp + 0xc]
00f5eb04 mov ebx dword ptr [ebp + 8]
00f5eb07 push ebx
00f5eb08 call 0xf413a3
00f5eb0d and dword ptr [ebp - 4] 0
00f5eb11 lea esi [edi + 0x4510]
00f5eb17 push 0xb8
00f5eb1c push 0
00f5eb1e push esi
00f5eb1f mov dword ptr [edi] 0x11a5280
00f5eb25 call 0xe5458d
00f5eb2a movss xmm0 dword ptr [ebx + 0x4510]
00f5eb32 pop ecx
00f5eb33 pop ecx
00f5eb34 mov ecx dword ptr [edi + 0xac]
00f5eb3a movss dword ptr [esp] xmm0
00f5eb3f push esi
00f5eb40 mov esi 0x76d56b2b
00f5eb45 push 0x99d7426a
00f5eb4a mov edx esi
00f5eb4c call 0xf4b0a5
00f5eb51 movss xmm0 dword ptr [ebx + 0x4514]
00f5eb59 lea eax [edi + 0x4514]
00f5eb5f pop ecx
00f5eb60 pop ecx
00f5eb61 mov ecx dword ptr [edi + 0xac]
00f5eb67 mov edx esi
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
