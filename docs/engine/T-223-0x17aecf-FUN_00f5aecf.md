# FUN_00f5aecf (0x17aecf)

- Ticket: T-223
- RVA: `0x17aecf` / VA: `0xf5aecf` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 325 bytes, decoded 325 bytes, 74 instructions
- Body SHA256: `92e757821370baae33f805ea6b2072fa720c44d155e15258945803657ae95437`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-223-0x17aecf.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x17aecf.txt`

<!-- procedure-contracts: 0x17aecf -->

## Observed static contract
- Branches: calls_direct:2, calls_indirect:2, jumps_conditional:2, jumps_direct:1, returns:1
- Direct callees observed: 0xa1e32 (FUN_00e81e32), 0x72e4c (__security_check_cookie)
- Direct callers observed (0 total, sample): none observed
- Mnemonic profile (top): mov:12, movss:12, movaps:7, push:5, subss:5, and:4, movups:4, call:4, mulss:4, pop:3, xor:2, je:2
- SSE/FPU mnemonics observed: addss, movss, mulss, subss
- Stack/frame memory operands: 21
- Image immediates referenced (sample): 0x123c034, 0xf5af5f, 0xf5af65, 0xf5af65, 0x11fd1d4, 0xe81e32, 0xe52e4c

## Supported behavioral claims
This body a 74-instruction 16-byte-aligned SSE routine. It moves four consecutive xmmwords [esi+0x940/0x950/0x960/0x970] with movups to movaps locals and calls 0xa1e32 and 0x72e4c, with 12 movss and 7 movaps recorded. The scout census records 74 decoded instructions and the call edges.

These claims are static instruction-level observations over the full decoded body, retained
disassembly and scout census. Absolute data references are reported as image-base-relative
addresses; no quoted message or decoded parameter-name text is claimed unless the text itself
is present in the retained evidence. No claim is made about runtime behavior. The shared
helpers named above are identified only by their call edges; their own semantics are not
claimed here.

The twelve bodies form one directly evidenced SSE-field/vtable family of
BZCC 2.0.185. Two pairs are byte-level parallels with distinct VAs:
0x178ac4/0x17aa99 and 0x1790a0/0x17b0c5. 0x178ef8/0x17aecf are 16-byte-
aligned xmmword copiers, 0x17c507 is a 224-instruction high-fan-in body,
and 0x1800ed/0x18024c are vtable-slot dispatchers. All groupings rest on
observed call edges, operands and mnemonics
from the retained disassembly and scout census; no runtime game behavior is
claimed.

## Unknowns
- The internal structure layouts and exact argument types are not established from bytes
  alone; only observed operands and call targets are reported.
- No stack layout, calling-convention detail beyond observed operands, or return-value
  contract is inferred where the disassembly does not show it.
- Several absolute data references (jump tables, pointer tables) are not readable text;
  they remain as addresses only and carry no quoted message.
- No runtime observation, allocation-size semantic or GPU/runtime equivalence is claimed.

## Disassembly excerpt (first 32 instructions of 74)
```asm
00f5aecf push ebp
00f5aed0 mov ebp esp
00f5aed2 and esp 0xfffffff0
00f5aed5 sub esp 0x68
00f5aed8 mov eax dword ptr [0x123c034]
00f5aedd xor eax esp
00f5aedf mov dword ptr [esp + 0x64] eax
00f5aee3 push esi
00f5aee4 mov esi ecx
00f5aee6 push edi
00f5aee7 movups xmm0 xmmword ptr [esi + 0x940]
00f5aeee mov edi dword ptr [esi + 0x478]
00f5aef4 mov eax dword ptr [esi]
00f5aef6 movaps xmmword ptr [esp + 0x20] xmm0
00f5aefb movups xmm0 xmmword ptr [esi + 0x950]
00f5af02 movaps xmmword ptr [esp + 0x30] xmm0
00f5af07 movups xmm0 xmmword ptr [esi + 0x960]
00f5af0e movaps xmmword ptr [esp + 0x40] xmm0
00f5af13 movups xmm0 xmmword ptr [esi + 0x970]
00f5af1a movaps xmmword ptr [esp + 0x50] xmm0
00f5af1f shufps xmm0 xmm0 0x55
00f5af23 subss xmm0 dword ptr [edi + 0xbc]
00f5af2b movaps xmmword ptr [esp + 0x10] xmm0
00f5af30 movss dword ptr [esp + 0xc] xmm0
00f5af36 call dword ptr [eax + 0xe4]
00f5af3c test al al
00f5af3e je 0xf5af5f
00f5af40 cmp byte ptr [edi + 0x45b3] 0
00f5af47 movaps xmm0 xmmword ptr [esp + 0x10]
00f5af4c movaps xmm3 xmm0
00f5af4f je 0xf5af65
00f5af51 movss xmm3 dword ptr [edi + 0x3714]
```

## Acceptance
The per-RVA result in [T-223 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t223.json) binds this
page, the capture, the exact body and an independent instruction-level review.
`python tools/check_t223.py --record` reproduces the byte, decode, call and page checks; a
structural PASS is not a semantic acceptance. All twelve pages share one boundary gate run at
the batch boundary.

## Limits
No page in this family counts a GPU candidate as accepted semantics; every claim above is
static instruction-level evidence, and no runtime observation supports any statement here.
