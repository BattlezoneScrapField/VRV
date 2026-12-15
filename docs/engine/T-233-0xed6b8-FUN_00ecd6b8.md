# FUN_00ecd6b8 (0xed6b8)

- Ticket: T-233
- RVA: `0xed6b8` / VA: `0xecd6b8` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 419 bytes, decoded 419 bytes, 115 instructions
- Body SHA256: `3bdb5594547f3b26196e31488f9f02af1fa0b1c9b7550b85c4171e0bc437775c`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-233-0xed6b8.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xed6b8.txt`

<!-- procedure-contracts: 0xed6b8 -->

## Observed static contract
- Branches: calls_direct:10, calls_indirect:1, jumps_conditional:13, jumps_direct:4, returns:1
- Direct callees observed: 0xedb20 (FUN_00ecdb20), 0xf5d98 (FUN_00ed5d98), 0xd95b (FUN_00ded95b), 0x6502c (FUN_00e4502c), 0xf3a43 (FUN_00ed3a43), 0x32dd81 (FUN_0110dd81), 0xf3426 (FUN_00ed3426), 0x120d5 (FUN_00df20d5)
- Direct callers observed (2 total, sample): 0xffe4c (unnamed), 0x1193c0 (unnamed)
- Mnemonic profile (top): mov:23, push:20, call:11, cmp:7, test:7, pop:6, lea:6, jne:5, je:5, xor:4, jmp:4, add:3
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 10
- Image immediates referenced (sample): 0x123c034, 0xecd84d, 0xecd6f2, 0xecdb20, 0xecd84d, 0xed5d98, 0xecd74d, 0x123ce44

## Supported behavioral claims
This body a 115-instruction routine with two callers and a 0x118-byte frame. It compares globals [0x126ab88] and [0x635524c] to zero and byte [eax+0x8ca], calls 0xedb20 and 0xed5d98, compares edx to eax and reaches 0x6502c and 0xf3a43, ending through 0xe52e4c. The scout census records 115 decoded instructions and the 11 call sites.

These claims are static instruction-level observations over the full decoded body, retained
disassembly and scout census. Absolute data references are reported as image-base-relative
addresses; no quoted message or decoded parameter-name text is claimed unless the text itself
is present in the retained evidence. No claim is made about runtime behavior. The shared
helpers named above are identified only by their call edges; their own semantics are not
claimed here.

The twelve bodies form one directly evidenced global-state/string-helper
family of BZCC 2.0.185. 0xedbde is a 54-caller probe over [0x1263dd6];
0xed41d/0xed6b8/0xedb20 share local helper 0xed36c4; 0xeeb6d/0xeee3c share
0xeede9; several bodies call 0x32c613/0xe5458d. All groupings rest on observed
call edges, operands and mnemonics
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

## Disassembly excerpt (first 32 instructions of 115)
```asm
00ecd6b8 push ebp
00ecd6b9 mov ebp esp
00ecd6bb sub esp 0x118
00ecd6c1 mov eax dword ptr [0x123c034]
00ecd6c6 xor eax ebp
00ecd6c8 mov dword ptr [ebp - 4] eax
00ecd6cb cmp dword ptr [0x126ab88] 0
00ecd6d2 push ebx
00ecd6d3 push esi
00ecd6d4 jne 0xecd84d
00ecd6da mov eax dword ptr [0x12a2ec0]
00ecd6df cmp byte ptr [eax + 0x8ca] 0
00ecd6e6 jne 0xecd6f2
00ecd6e8 call 0xecdb20
00ecd6ed jmp 0xecd84d
00ecd6f2 and dword ptr [0x65edb94] 0
00ecd6f9 call 0xed5d98
00ecd6fe cmp byte ptr [0x635524c] 0
00ecd705 mov byte ptr [ebp - 0x110] 0
00ecd70c je 0xecd74d
00ecd70e mov eax dword ptr [0x14b42f0]
00ecd713 mov ecx dword ptr [0x14b42ec]
00ecd719 sub eax ecx
00ecd71b push 0x1c
00ecd71d cdq
00ecd71e pop esi
00ecd71f idiv esi
00ecd721 mov edx dword ptr [0x123ce44]
00ecd727 cmp edx eax
00ecd729 jae 0xecd767
00ecd72b imul eax edx 0x1c
00ecd72e add eax ecx
```

## Acceptance
The per-RVA result in [T-233 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t233.json) binds this
page, the capture, the exact body and an independent instruction-level review.
`python tools/check_t233.py --record` reproduces the byte, decode, call and page checks; a
structural PASS is not a semantic acceptance. All twelve pages share one boundary gate run at
the batch boundary.

## Limits
No page in this family counts a GPU candidate as accepted semantics; every claim above is
static instruction-level evidence, and no runtime observation supports any statement here.
