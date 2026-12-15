# FUN_00ebd45d (0xdd45d)

- Ticket: T-231
- RVA: `0xdd45d` / VA: `0xebd45d` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 775 bytes, decoded 775 bytes, 183 instructions
- Body SHA256: `e109f0eaeee374a0c5169d71fe2b95b602e825f5a94fdba0f07b358944c2219e`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-231-0xdd45d.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xdd45d.txt`

<!-- procedure-contracts: 0xdd45d -->

## Observed static contract
- Branches: calls_direct:12, calls_indirect:3, jumps_conditional:16, jumps_direct:4, returns:1
- Direct callees observed: 0x74530 (__alloca_probe), 0xabb1 (FUN_00deabb1), 0x156c88 (FUN_00f36c88), 0xa614c (FUN_00e8614c), 0xca1e (FUN_00deca1e), 0xca1e (FUN_00deca1e), 0xabb1 (FUN_00deabb1), 0xa611e (FUN_00e8611e)
- Direct callers observed (0 total, sample): none observed
- Mnemonic profile (top): mov:40, movss:24, mulss:17, call:15, subss:13, push:8, test:8, comiss:7, ja:6, jne:6, movaps:6, and:4
- SSE/FPU mnemonics observed: addss, comiss, maxss, minss, movss, mulss, subss
- Stack/frame memory operands: 26
- Image immediates referenced (sample): 0xe54530, 0x123c034, 0xdeabb1, 0x11fd638, 0xebd745, 0x11fd5c0, 0xebd745, 0xebd745

## Supported behavioral claims
This body a 183-instruction 8-byte-aligned SSE routine. It calls 0xe54530 with eax=0x4024, invokes the resolver 0xdeabb1, compares [ecx+0x36c] to the global 0x11fd638 with comiss, loads [edi+0x30] and the global 0x11fd5c0 with movss, and has a wide addss/comiss/maxss/minss/movss/mulss/subss profile with 24 movss and 17 mulss. The scout census records 183 decoded instructions and the observed call edges.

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

## Disassembly excerpt (first 32 instructions of 183)
```asm
00ebd45d push ebp
00ebd45e mov ebp esp
00ebd460 and esp 0xfffffff8
00ebd463 mov eax 0x4024
00ebd468 call 0xe54530
00ebd46d mov eax dword ptr [0x123c034]
00ebd472 xor eax esp
00ebd474 mov dword ptr [esp + 0x4020] eax
00ebd47b push ebx
00ebd47c mov ebx ecx
00ebd47e push esi
00ebd47f push edi
00ebd480 mov ecx dword ptr [ebx + 0x14]
00ebd483 call 0xdeabb1
00ebd488 mov ecx dword ptr [ebx + 0x14]
00ebd48b mov edi eax
00ebd48d movss xmm0 dword ptr [ecx + 0x36c]
00ebd495 comiss xmm0 dword ptr [0x11fd638]
00ebd49c ja 0xebd745
00ebd4a2 movss xmm0 dword ptr [edi + 0x30]
00ebd4a7 subss xmm0 dword ptr [0x12facc0]
00ebd4af movss xmm1 dword ptr [0x11fd5c0]
00ebd4b7 comiss xmm1 xmm0
00ebd4ba ja 0xebd745
00ebd4c0 movss xmm0 dword ptr [0x12facbc]
00ebd4c8 subss xmm0 dword ptr [edi + 0x30]
00ebd4cd comiss xmm1 xmm0
00ebd4d0 ja 0xebd745
00ebd4d6 movss xmm0 dword ptr [edi + 0x38]
00ebd4db subss xmm0 dword ptr [0x12facb8]
00ebd4e3 comiss xmm1 xmm0
00ebd4e6 ja 0xebd745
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
