# FUN_00f2ed2e (0x14ed2e)

- Ticket: T-232
- RVA: `0x14ed2e` / VA: `0xf2ed2e` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 182 bytes, decoded 182 bytes, 42 instructions
- Body SHA256: `7d87c5d993946038156180eb6715e544eff30e6197d051b0527e55580c2b76bf`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-232-0x14ed2e.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x14ed2e.txt`

<!-- procedure-contracts: 0x14ed2e -->

## Observed static contract
- Branches: calls_direct:3, calls_indirect:1, jumps_conditional:1, jumps_direct:0, returns:1
- Direct callees observed: 0x2b75e0 (FUN_010975e0), 0x156c88 (FUN_00f36c88), 0x1f04eb (FUN_00fd04eb)
- Direct callers observed (3 total, sample): 0xd54db (FlagRecover), 0x14e9a7 (FUN_00f2e8e2), 0x14e9f9 (FUN_00f2e8e2)
- Mnemonic profile (top): mov:10, movups:8, and:4, call:4, push:3, or:3, xor:2, pop:2, movss:1, test:1, je:1, movzx:1
- SSE/FPU mnemonics observed: movss
- Stack/frame memory operands: 0
- Image immediates referenced (sample): 0x11fd27c, 0x10975e0, 0xf36c88, 0xf2ed98, 0x1000000, 0xfd04eb

## Supported behavioral claims
This body a 42-instruction 8-byte-aligned routine with three callers. It loads the global 0x11fd27c into xmm1, uses eight movups and four and instructions, calls 0x10975e0, 0xf36c88 and 0xfd04eb, and calls through [eax+0xa4]. The scout census records 42 decoded instructions and the observed call edges.

These claims are static instruction-level observations over the full decoded body, retained
disassembly and scout census. Absolute data references are reported as image-base-relative
addresses; no quoted message or decoded parameter-name text is claimed unless the text itself
is present in the retained evidence. No claim is made about runtime behavior. The shared
helpers named above are identified only by their call edges; their own semantics are not
claimed here.

The twelve bodies form one directly evidenced dispatch/helper family of
BZCC 2.0.185. Two 10-instruction thunks (0x151604, 0x151673) are identical
forwarders to 0x15cd81; 0x1549ec is an SSE divide/clamp helper; 0x15259d is
a 20-caller SEH dispatcher; several bodies call 0xf36c88. All groupings rest
on observed call edges, operands and mnemonics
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

## Disassembly excerpt (first 32 instructions of 42)
```asm
00f2ed2e push ebp
00f2ed2f mov ebp esp
00f2ed31 and esp 0xfffffff8
00f2ed34 push ecx
00f2ed35 movss xmm1 dword ptr [0x11fd27c]
00f2ed3d push esi
00f2ed3e mov esi ecx
00f2ed40 or dword ptr [esi + 0xfc] 5
00f2ed47 movups xmm0 xmmword ptr [esi + 0x740]
00f2ed4e movups xmmword ptr [esi + 0x50] xmm0
00f2ed52 movups xmm0 xmmword ptr [esi + 0x750]
00f2ed59 movups xmmword ptr [esi + 0x60] xmm0
00f2ed5d movups xmm0 xmmword ptr [esi + 0x760]
00f2ed64 movups xmmword ptr [esi + 0x70] xmm0
00f2ed68 movups xmm0 xmmword ptr [esi + 0x770]
00f2ed6f movups xmmword ptr [esi + 0x80] xmm0
00f2ed76 call 0x10975e0
00f2ed7b mov ecx dword ptr [esi + 0x780]
00f2ed81 or dword ptr [esi + 0xfc] 5
00f2ed88 call 0xf36c88
00f2ed8d test eax eax
00f2ed8f je 0xf2ed98
00f2ed91 and dword ptr [eax + 0x74c] 0
00f2ed98 mov eax dword ptr [esi + 0x478]
00f2ed9e or dword ptr [esi + 0x2e8] 0x1000
00f2eda8 and dword ptr [esi + 0x780] 0
00f2edaf mov ecx dword ptr [esi + 0x2e8]
00f2edb5 movzx eax byte ptr [eax + 0x16db]
00f2edbc shl eax 0x18
00f2edbf xor eax ecx
00f2edc1 and eax 0x1000000
00f2edc6 xor eax ecx
```

## Acceptance
The per-RVA result in [T-232 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t232.json) binds this
page, the capture, the exact body and an independent instruction-level review.
`python tools/check_t232.py --record` reproduces the byte, decode, call and page checks; a
structural PASS is not a semantic acceptance. All twelve pages share one boundary gate run at
the batch boundary.

## Limits
No page in this family counts a GPU candidate as accepted semantics; every claim above is
static instruction-level evidence, and no runtime observation supports any statement here.
