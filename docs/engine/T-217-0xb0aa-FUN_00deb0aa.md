# FUN_00deb0aa (0xb0aa)

- Ticket: T-217
- RVA: `0xb0aa` / VA: `0xdeb0aa` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 47 bytes, decoded 47 bytes, 19 instructions
- Body SHA256: `95498243a5b19d53071753ec7cd37835df715eda4ae2976c05f634bfd9e09f2b`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-217-0xb0aa.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xb0aa.txt`

<!-- procedure-contracts: 0xb0aa -->

## Observed static contract
- Branches: calls_direct:1, calls_indirect:0, jumps_conditional:1, jumps_direct:0, returns:1
- Direct callees observed: 0x72e5d (FUN_00e52e5d)
- Direct callers observed (1 total, sample): 0xb0e7 (_Allocate<8,std::_Default_allocate_traits,0>)
- Mnemonic profile (top): mov:4, push:2, lea:2, pop:2, or:1, cmp:1, cmovbe:1, call:1, test:1, je:1, and:1, ret:1
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 1
- Image immediates referenced (sample): 0xe52e5d, 0xdeb0d3, 0x1133858

## Supported behavioral claims
This body a 19-instruction allocation/alignment helper. It reads [ebp+8], computes [arg+0x23] with lea, uses cmovbe with edx=-1, calls the shared allocator 0xe52e5d, then rounds the returned pointer up with lea+and 0xffffffe0 and writes it to [eax-4]. On null it tail-jumps through [0x1133858]. The scout census records 19 decoded instructions and the one direct call edge.

These claims are static instruction-level observations over the full decoded body, retained
disassembly and scout census. Absolute data references are reported as image-base-relative
addresses; no quoted message or decoded parameter-name text is claimed unless the text itself
is present in the retained evidence. No claim is made about runtime behavior. The shared
helpers named above are identified only by their call edges; their own semantics are not
claimed here.

The twelve bodies form one directly evidenced SEH-scope/allocation helper
family of BZCC 2.0.185. Ten bodies (0x8f70..0x9d80) are 124-instruction
fs:[0]-framed routines with distinct scope-table and data VAs but a common set
of indirect slots and shared helpers 0xe52e5d/0xe52e8d. 0xb0aa is a 19-instruction
allocator/aligner using 0xe52e5d and [0x1133858]; 0xc962 is a 31-instruction
helper with 54 callers. All groupings rest on observed call edges, operands and
mnemonics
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

## Disassembly excerpt (first 32 instructions of 19)
```asm
00deb0aa push ebp
00deb0ab mov ebp esp
00deb0ad mov eax dword ptr [ebp + 8]
00deb0b0 or edx 0xffffffff
00deb0b3 lea ecx [eax + 0x23]
00deb0b6 cmp ecx eax
00deb0b8 cmovbe ecx edx
00deb0bb push ecx
00deb0bc call 0xe52e5d
00deb0c1 pop ecx
00deb0c2 mov ecx eax
00deb0c4 test ecx ecx
00deb0c6 je 0xdeb0d3
00deb0c8 lea eax [ecx + 0x23]
00deb0cb and eax 0xffffffe0
00deb0ce mov dword ptr [eax - 4] ecx
00deb0d1 pop ebp
00deb0d2 ret
00deb0d3 jmp dword ptr [0x1133858]
```

## Acceptance
The per-RVA result in [T-217 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t217.json) binds this
page, the capture, the exact body and an independent instruction-level review.
`python tools/check_t217.py --record` reproduces the byte, decode, call and page checks; a
structural PASS is not a semantic acceptance. All twelve pages share one boundary gate run at
the batch boundary.

## Limits
No page in this family counts a GPU candidate as accepted semantics; every claim above is
static instruction-level evidence, and no runtime observation supports any statement here.
