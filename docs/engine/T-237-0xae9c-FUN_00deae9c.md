# FUN_00deae9c (0xae9c)

- Ticket: T-237
- RVA: `0xae9c` / VA: `0xdeae9c` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 87 bytes, decoded 87 bytes, 38 instructions
- Body SHA256: `c73aa31564da75f7e73b00ef86cf2dd59c5231a53ef5c422a4530f22f11e65ed`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-237-0xae9c.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xae9c.txt`

<!-- procedure-contracts: 0xae9c -->

## Observed static contract
- Branches: calls_direct:2, calls_indirect:1, jumps_conditional:0, jumps_direct:0, returns:1
- Direct callees observed: 0xb0d9 (_Allocate<8,std::_Default_allocate_traits,0>), 0xaef3 (FUN_00deaef3)
- Direct callers observed (9 total, sample): 0xa0770 (FUN_00e8074b), 0xa0903 (FUN_00e8079d), 0x251354 (FUN_010312e6), 0x254568 (FUN_0103447e), 0x25af2b (FUN_0103af09), 0x25af48 (FUN_0103af09)
- Mnemonic profile (top): push:12, mov:10, call:3, pop:3, sub:2, or:1, shl:1, sar:1, cmp:1, cmova:1, add:1, leave:1
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 4
- Image immediates referenced (sample): 0xdeb0d9, 0x11335fc, 0xdeaef3

## Supported behavioral claims
This body a 38-instruction routine with nine callers. It computes a dword count from [eax+4] minus [eax], clamps a shifted argument against 0x3fffffff, calls 0xdeb0d9, performs a block copy through [0x11335fc] and calls 0xdeaef3, returning ret 4. The scout census records 38 decoded instructions and the three call edges.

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

## Disassembly excerpt (first 32 instructions of 38)
```asm
00deae9c push ebp
00deae9d mov ebp esp
00deae9f push ecx
00deaea0 mov eax ecx
00deaea2 or ecx 0xffffffff
00deaea5 push ebx
00deaea6 mov ebx dword ptr [ebp + 8]
00deaea9 push esi
00deaeaa push edi
00deaeab mov edi dword ptr [eax + 4]
00deaeae sub edi dword ptr [eax]
00deaeb0 mov dword ptr [ebp - 4] eax
00deaeb3 mov eax ebx
00deaeb5 shl eax 2
00deaeb8 sar edi 2
00deaebb cmp ebx 0x3fffffff
00deaec1 cmova eax ecx
00deaec4 push eax
00deaec5 call 0xdeb0d9
00deaeca mov esi eax
00deaecc mov eax dword ptr [ebp - 4]
00deaecf mov edx dword ptr [eax + 4]
00deaed2 sub edx dword ptr [eax]
00deaed4 push edx
00deaed5 push dword ptr [eax]
00deaed7 push esi
00deaed8 call dword ptr [0x11335fc]
00deaede mov ecx dword ptr [ebp - 4]
00deaee1 add esp 0x10
00deaee4 push ebx
00deaee5 push edi
00deaee6 push esi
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
