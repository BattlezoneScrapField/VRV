# FUN_00deba79 (0xba79)

- Ticket: T-237
- RVA: `0xba79` / VA: `0xdeba79` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 27 bytes, decoded 27 bytes, 13 instructions
- Body SHA256: `0d007176aabd4ba92f9d8d40bdfeb632a4ced2e684ac163e6aded5148880941f`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-237-0xba79.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xba79.txt`

<!-- procedure-contracts: 0xba79 -->

## Observed static contract
- Branches: calls_direct:1, calls_indirect:0, jumps_conditional:0, jumps_direct:0, returns:1
- Direct callees observed: 0xb0d9 (_Allocate<8,std::_Default_allocate_traits,0>)
- Direct callers observed (2 total, sample): 0xba97 (FUN_00deba94), 0x30e04 (FUN_00e10e01)
- Mnemonic profile (top): mov:7, push:2, pop:2, call:1, ret:1
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 0
- Image immediates referenced (sample): 0xdeb0d9

## Supported behavioral claims
This body a 13-instruction constructor with two callers. It allocates 0x18 bytes via 0xdeb0d9, copies [esi] into [eax], [eax+4] and [eax+8], and returns after restoring esi. The scout census records 13 decoded instructions and the one call edge.

These claims are static instruction-level observations over the full decoded body, retained
disassembly and scout census. Absolute data references are reported as image-base-relative
addresses; no quoted message or decoded parameter-name text is claimed unless the text itself
is present in the retained evidence. No claim is made about runtime behavior. The shared
helpers named above are identified only by their call edges; their own semantics are not
claimed here.

The twelve bodies form one directly evidenced container bounds/allocator helper
family of BZCC 2.0.185. Every member resolves [object+0x14] through 0xdeabb1;
the field copiers 0xe6a84 and 0xe7a15 copy the three dwords at [resolved+0x30/
0x34/0x38] into different destination offsets. 0xe3777 and 0xe5182 are shared
float helpers reached by 0xe59c0, 0xe39aa and 0xe5c0f. 0xe48fa is the most
SSE-heavy body with 46 movss and 24 mulss, and 0xe7a4c reaches the in-family
0xe6069. All groupings rest on observed call edges, operands and mnemonics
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

## Disassembly excerpt (first 32 instructions of 13)
```asm
00deba79 push esi
00deba7a push 0x18
00deba7c mov esi ecx
00deba7e call 0xdeb0d9
00deba83 mov edx dword ptr [esi]
00deba85 pop ecx
00deba86 mov dword ptr [eax] edx
00deba88 mov edx dword ptr [esi]
00deba8a mov dword ptr [eax + 4] edx
00deba8d mov ecx dword ptr [esi]
00deba8f mov dword ptr [eax + 8] ecx
00deba92 pop esi
00deba93 ret
```

## Acceptance
The per-RVA result in [T-237 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t237.json) binds this
page, the capture, the exact body and an independent instruction-level review.
`python tools/check_t237.py --record` reproduces the byte, decode, call and page checks; a
structural PASS is not a semantic acceptance. All twelve pages share one boundary gate run at
the batch boundary.

## Limits
No page in this family counts a GPU candidate as accepted semantics; every claim above is
static instruction-level evidence, and no runtime observation supports any statement here.
