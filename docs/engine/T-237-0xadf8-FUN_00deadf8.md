# FUN_00deadf8 (0xadf8)

- Ticket: T-237
- RVA: `0xadf8` / VA: `0xdeadf8` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 37 bytes, decoded 37 bytes, 15 instructions
- Body SHA256: `2c0dc6934ef6c2cd12c863673c075127dcb1d67c22131e544c31ee7d601d37f0`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-237-0xadf8.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xadf8.txt`

<!-- procedure-contracts: 0xadf8 -->

## Observed static contract
- Branches: calls_direct:1, calls_indirect:0, jumps_conditional:1, jumps_direct:1, returns:1
- Direct callees observed: 0xaf4b (FUN_00deaf4b)
- Direct callers observed (28 total, sample): 0x42f39 (FUN_00e22eea), 0x42f4b (FUN_00e22eea), 0x42f7d (FUN_00e22eea), 0x43765 (FUN_00e235ef), 0x44657 (unnamed), 0x9fcd7 (FUN_00e7fc85)
- Mnemonic profile (top): mov:5, push:3, cmp:1, je:1, add:1, jmp:1, call:1, pop:1, ret:1
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 2
- Image immediates referenced (sample): 0xdeae10, 0xdeae19, 0xdeaf4b

## Supported behavioral claims
This body a 15-instruction routine with 28 callers. It compares [ecx+8] to [ecx+4], writes [ebp+8] into [edx] and increments [ecx+4] by 4 when space remains, otherwise calls 0xdeaf4b; returns ret 4. The scout census records 15 decoded instructions and the one call edge.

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

## Disassembly excerpt (first 32 instructions of 15)
```asm
00deadf8 push ebp
00deadf9 mov ebp esp
00deadfb mov edx dword ptr [ecx + 4]
00deadfe cmp dword ptr [ecx + 8] edx
00deae01 je 0xdeae10
00deae03 mov eax dword ptr [ebp + 8]
00deae06 mov eax dword ptr [eax]
00deae08 mov dword ptr [edx] eax
00deae0a add dword ptr [ecx + 4] 4
00deae0e jmp 0xdeae19
00deae10 push dword ptr [ebp + 8]
00deae13 push edx
00deae14 call 0xdeaf4b
00deae19 pop ebp
00deae1a ret 4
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
