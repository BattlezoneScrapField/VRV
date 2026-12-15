# FUN_00deadcf (0xadcf)

- Ticket: T-237
- RVA: `0xadcf` / VA: `0xdeadcf` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 40 bytes, decoded 40 bytes, 14 instructions
- Body SHA256: `0c7b9560c43419600889b9293c5d0ffcd4028baa31e2fa5840d285f5ee50b7de`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-237-0xadcf.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xadcf.txt`

<!-- procedure-contracts: 0xadcf -->

## Observed static contract
- Branches: calls_direct:1, calls_indirect:0, jumps_conditional:2, jumps_direct:1, returns:1
- Direct callees observed: 0xae90 (FUN_00deae90)
- Direct callers observed (4 total, sample): 0x4373d (FUN_00e235ef), 0x2554c3 (FUN_01035307), 0x25882a (FUN_01038684), 0x282ca1 (unnamed)
- Mnemonic profile (top): mov:2, cmp:2, pop:2, push:1, sub:1, sar:1, jbe:1, ja:1, jmp:1, ret:1, call:1
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 2
- Image immediates referenced (sample): 0xdeadee, 0xdeadf2, 0xdeae9c, 0xdeae90

## Supported behavioral claims
This body a 14-instruction bounds probe with four callers. It computes [ecx+8] minus [ecx] shifted right two, compares [ebp+8] to that count and to 0x3fffffff, tail-jumps to 0xdeae9c when in range, calls 0xdeae90 on overflow and returns ret 4 otherwise. The scout census records 14 decoded instructions and the one call edge.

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

## Disassembly excerpt (first 32 instructions of 14)
```asm
00deadcf push ebp
00deadd0 mov ebp esp
00deadd2 mov eax dword ptr [ecx + 8]
00deadd5 sub eax dword ptr [ecx]
00deadd7 sar eax 2
00deadda cmp dword ptr [ebp + 8] eax
00deaddd jbe 0xdeadee
00deaddf cmp dword ptr [ebp + 8] 0x3fffffff
00deade6 ja 0xdeadf2
00deade8 pop ebp
00deade9 jmp 0xdeae9c
00deadee pop ebp
00deadef ret 4
00deadf2 call 0xdeae90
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
