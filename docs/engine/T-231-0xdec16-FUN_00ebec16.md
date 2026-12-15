# FUN_00ebec16 (0xdec16)

- Ticket: T-231
- RVA: `0xdec16` / VA: `0xebec16` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 234 bytes, decoded 234 bytes, 55 instructions
- Body SHA256: `09bbd21d6575d7a4334c6f8c26d176d6f3df3b697cb226eb72aa4d9676eef236`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-231-0xdec16.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xdec16.txt`

<!-- procedure-contracts: 0xdec16 -->

## Observed static contract
- Branches: calls_direct:6, calls_indirect:0, jumps_conditional:2, jumps_direct:0, returns:1
- Direct callees observed: 0xabb1 (FUN_00deabb1), 0x222262 (FUN_01002262), 0x3372a0 (FUN_011172a0), 0x33727f (FUN_0111727f), 0x271b54 (FUN_01051b54), 0xded00 (FUN_00ebed00)
- Direct callers observed (2 total, sample): 0xdea36 (FUN_00ebe97d), 0xdea74 (FUN_00ebe97d)
- Mnemonic profile (top): movss:16, mov:7, call:6, push:5, movaps:3, addss:3, pop:3, lea:2, mulss:2, sub:1, cmp:1, jne:1
- SSE/FPU mnemonics observed: addss, movss, mulss
- Stack/frame memory operands: 14
- Image immediates referenced (sample): 0xebecfc, 0xdeabb1, 0x11fd554, 0x1002262, 0x11172a0, 0x111727f, 0x11fd604, 0x11fd604

## Supported behavioral claims
This body a 55-instruction routine with two callers. It compares the byte [edi+0x164] to zero, calls the resolver 0xdeabb1, loads the global 0x11fd554 into xmm0, stores a float local and calls 0x1002262, 0x11172a0 and other helpers. The scout census records 55 decoded instructions, 16 movss and the six call edges.

These claims are static instruction-level observations over the full decoded body, retained
disassembly and scout census. Absolute data references are reported as image-base-relative
addresses; no quoted message or decoded parameter-name text is claimed unless the text itself
is present in the retained evidence. No claim is made about runtime behavior. The shared
helpers named above are identified only by their call edges; their own semantics are not
claimed here.

The twelve bodies form one directly evidenced SSE resolver/vtable family of
BZCC 2.0.185. Several bodies call the shared resolver 0xdeabb1 and load float
fields from resolved objects; others are vtable dispatchers or float helpers
(0xdeee3 squares a float from [edx]). All groupings rest on observed call
edges, operands and mnemonics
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

## Disassembly excerpt (first 32 instructions of 55)
```asm
00ebec16 push ebp
00ebec17 mov ebp esp
00ebec19 sub esp 0x18
00ebec1c push esi
00ebec1d push edi
00ebec1e mov edi ecx
00ebec20 cmp byte ptr [edi + 0x164] 0
00ebec27 jne 0xebecfc
00ebec2d mov ecx dword ptr [edi + 0xb4]
00ebec33 call 0xdeabb1
00ebec38 movss xmm0 dword ptr [0x11fd554]
00ebec40 mov esi eax
00ebec42 call 0x1002262
00ebec47 movss dword ptr [ebp - 4] xmm0
00ebec4c call 0x11172a0
00ebec51 movss dword ptr [ebp - 8] xmm0
00ebec56 movss xmm0 dword ptr [ebp - 4]
00ebec5b call 0x111727f
00ebec60 movss xmm1 dword ptr [ebp - 8]
00ebec65 lea ecx [ebp - 0x10]
00ebec68 mulss xmm1 dword ptr [0x11fd604]
00ebec70 movaps xmm3 xmm0
00ebec73 xor edx edx
00ebec75 mov dword ptr [ebp - 0x10] 0x447a0000
00ebec7c mulss xmm3 dword ptr [0x11fd604]
00ebec84 push 0
00ebec86 addss xmm1 dword ptr [esi + 0x38]
00ebec8b addss xmm3 dword ptr [esi + 0x30]
00ebec90 movss dword ptr [ebp - 0xc] xmm1
00ebec95 movaps xmm2 xmm1
00ebec98 movss xmm1 dword ptr [0x11fd6d0]
00ebeca0 movaps xmm0 xmm3
```

## Acceptance
The per-RVA result in [T-231 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t231.json) binds this
page, the capture, the exact body and an independent instruction-level review.
`python tools/check_t231.py --record` reproduces the byte, decode, call and page checks; a
structural PASS is not a semantic acceptance. All twelve pages share one boundary gate run at
the batch boundary.

## Limits
No page in this family counts a GPU candidate as accepted semantics; every claim above is
static instruction-level evidence, and no runtime observation supports any statement here.
