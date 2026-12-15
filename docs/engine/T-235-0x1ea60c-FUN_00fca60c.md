# FUN_00fca60c (0x1ea60c)

- Ticket: T-235
- RVA: `0x1ea60c` / VA: `0xfca60c` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 201 bytes, decoded 201 bytes, 55 instructions
- Body SHA256: `32b6e13040ac4097011b8a34ae444d7348f576172580205acce8e1ab49d999a1`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-235-0x1ea60c.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1ea60c.txt`

<!-- procedure-contracts: 0x1ea60c -->

## Observed static contract
- Branches: calls_direct:8, calls_indirect:2, jumps_conditional:2, jumps_direct:1, returns:1
- Direct callees observed: 0x73a29 (__EH_prolog3_GS), 0x1c1e4d (FUN_00fa1e4d), 0x1e5ca7 (FUN_00fc5ca7), 0x207695 (FUN_00fe7695), 0x2145a1 (FUN_00ff45a1), 0x1e9717 (FUN_00fc9717), 0x120ed (FUN_00df20ed), 0x739d3 (FUN_00e539d3)
- Direct callers observed (2 total, sample): 0x1cd8a2 (FUN_00fad859), 0x1ea5f8 (FUN_00fca4b8)
- Mnemonic profile (top): mov:19, call:10, push:8, pop:3, lea:3, cmp:2, jne:2, test:2, xor:1, add:1, sete:1, jmp:1
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 10
- Image immediates referenced (sample): 0x11250ee, 0xe53a29, 0x1133958, 0xfa1e4d, 0xfc5ca7, 0xfe7695, 0xfca6a4, 0xff45a1

## Supported behavioral claims
This body a 55-instruction scope-framed routine with two callers. It allocates 0x1c bytes with scope-table VA 0x11250ee, pushes -1, calls through [0x1133958], then 0x1c1e4d, 0x5ca7, 0x207695 and 0x2145a1, sets al=1 and closes with 0xe539d3. The scout census records 55 decoded instructions and the 10 call sites.

These claims are static instruction-level observations over the full decoded body, retained
disassembly and scout census. Absolute data references are reported as image-base-relative
addresses; no quoted message or decoded parameter-name text is claimed unless the text itself
is present in the retained evidence. No claim is made about runtime behavior. The shared
helpers named above are identified only by their call edges; their own semantics are not
claimed here.

The twelve bodies form one directly evidenced scope-dispatcher/global-state
family of BZCC 2.0.185. Eight are scope-framed with distinct scope-table VAs;
0x1e9494 and 0x1eabf9 write overlapping global sets including [0x12a229c];
0x1e8d82 and 0x1e9119 are large call-heavy dispatchers. All groupings rest on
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

## Disassembly excerpt (first 32 instructions of 55)
```asm
00fca60c push 0x1c
00fca60e mov eax 0x11250ee
00fca613 call 0xe53a29
00fca618 push -1
00fca61a push 0xb674488
00fca61f mov byte ptr [0x12a1a7e] 1
00fca626 xor ebx ebx
00fca628 push 0x102
00fca62d mov byte ptr [0x12a229a] 1
00fca634 push 0xb6745a8
00fca639 mov byte ptr [0x12a21a9] bl
00fca63f call dword ptr [0x1133958]
00fca645 mov ecx dword ptr [0x129a574]
00fca64b add esp 0x10
00fca64e call 0xfa1e4d
00fca653 mov esi dword ptr [0x12a21a0]
00fca659 mov ecx esi
00fca65b call 0xfc5ca7
00fca660 call 0xfe7695
00fca665 mov ecx eax
00fca667 mov edx dword ptr [eax]
00fca669 call dword ptr [edx + 4]
00fca66c push 0xf
00fca66e pop ecx
00fca66f mov dword ptr [ebp - 0x18] ebx
00fca672 mov dword ptr [ebp - 0x14] ecx
00fca675 mov byte ptr [ebp - 0x28] bl
00fca678 mov dword ptr [ebp - 4] ebx
00fca67b mov eax dword ptr [0x12a2ec0]
00fca680 cmp byte ptr [eax + 0xda] bl
00fca686 jne 0xfca6a4
00fca688 push dword ptr [esi + 0x60c]
```

## Acceptance
The per-RVA result in [T-235 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t235.json) binds this
page, the capture, the exact body and an independent instruction-level review.
`python tools/check_t235.py --record` reproduces the byte, decode, call and page checks; a
structural PASS is not a semantic acceptance. All twelve pages share one boundary gate run at
the batch boundary.

## Limits
No page in this family counts a GPU candidate as accepted semantics; every claim above is
static instruction-level evidence, and no runtime observation supports any statement here.
