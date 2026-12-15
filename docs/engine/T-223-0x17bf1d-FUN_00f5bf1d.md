# FUN_00f5bf1d (0x17bf1d)

- Ticket: T-223
- RVA: `0x17bf1d` / VA: `0xf5bf1d` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 337 bytes, decoded 337 bytes, 79 instructions
- Body SHA256: `d4ac4ee9bffcbf9fc57e04a162288db248e0fcb9a126e196c184d6523ca36b87`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-223-0x17bf1d.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x17bf1d.txt`

<!-- procedure-contracts: 0x17bf1d -->

## Observed static contract
- Branches: calls_direct:6, calls_indirect:1, jumps_conditional:5, jumps_direct:0, returns:1
- Direct callees observed: 0xabb1 (FUN_00deabb1), 0x271b54 (FUN_01051b54), 0x21e35d (FUN_00ffe35d), 0x2b75e0 (FUN_010975e0), 0x2b7180 (FUN_01097180), 0x15495d (FUN_00f3495d)
- Direct callers observed (0 total, sample): none observed
- Mnemonic profile (top): movss:18, mov:10, call:7, push:6, cmp:5, lea:5, pop:5, movaps:4, movups:4, jne:3, mulss:3, subss:3
- SSE/FPU mnemonics observed: movss, mulss, subss
- Stack/frame memory operands: 19
- Image immediates referenced (sample): 0xf5c05e, 0xf5bf4a, 0xf5c05e, 0xf5c05e, 0xdeabb1, 0x1051b54, 0xffe35d, 0xf5c00f

## Supported behavioral claims
This body a 79-instruction 16-byte-aligned SSE routine. It compares the globals [0x12a2414] and [0x129aa0e] and [edi+8] against 0 and 1, calls the shared resolver 0xdeabb1, loads [eax+0x34]/[eax+0x38] with movss, and reaches 0x271b54, 0x21e35d, 0x2b75e0 and 0x2b7180. The scout census records 79 decoded instructions and the seven call edges.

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

## Disassembly excerpt (first 32 instructions of 79)
```asm
00f5bf1d push ebp
00f5bf1e mov ebp esp
00f5bf20 and esp 0xfffffff0
00f5bf23 sub esp 0x58
00f5bf26 cmp byte ptr [0x12a2414] 0
00f5bf2d push esi
00f5bf2e push edi
00f5bf2f mov edi dword ptr [ebp + 8]
00f5bf32 mov esi ecx
00f5bf34 je 0xf5c05e
00f5bf3a cmp dword ptr [edi + 8] 0
00f5bf3e je 0xf5bf4a
00f5bf40 cmp dword ptr [edi + 8] 1
00f5bf44 jne 0xf5c05e
00f5bf4a cmp byte ptr [0x129aa0e] 0
00f5bf51 jne 0xf5c05e
00f5bf57 call 0xdeabb1
00f5bf5c push 1
00f5bf5e lea edx [esp + 0x18]
00f5bf62 lea ecx [esp + 0x14]
00f5bf66 movss xmm2 dword ptr [eax + 0x38]
00f5bf6b movss xmm1 dword ptr [eax + 0x34]
00f5bf70 movss xmm0 dword ptr [eax + 0x30]
00f5bf75 call 0x1051b54
00f5bf7a or dword ptr [esi + 0xfc] 5
00f5bf81 lea eax [esi + 0x70]
00f5bf84 pop ecx
00f5bf85 push eax
00f5bf86 lea edx [esp + 0x18]
00f5bf8a lea ecx [esp + 0x24]
00f5bf8e call 0xffe35d
00f5bf93 mov eax dword ptr [esi + 0x478]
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
