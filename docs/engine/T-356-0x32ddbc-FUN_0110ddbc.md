# FUN_0110ddbc (0x32ddbc)

- Ticket: T-356
- RVA: `0x32ddbc` / VA: `0x110ddbc` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 155 bytes, decoded 155 bytes, 54 instructions
- Body SHA256: `9da2843137b9f51526b489641cd63f007ae5e04624ba0a9c655ba3f95c82155d`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-356-0x32ddbc.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x32ddbc.txt`

<!-- procedure-contracts: 0x32ddbc -->

## Observed static contract
- Branches: calls_direct:4, calls_indirect:1, jumps_conditional:4, jumps_direct:0, returns:1
- Direct callees observed: 0x33250b (FUN_0111250b), 0x33250b (FUN_0111250b), 0xb0d9 (_Allocate<8,std::_Default_allocate_traits,0>), 0x5ac55 (FUN_00e3ac55)
- Direct callers observed (14 total, sample): 0x2c9239 (FUN_010a8fa0), 0x32debe (FUN_0110de81), 0x32df4d (FUN_0110df28), 0x350a87 (FUN_01130a77), 0x351ad9 (FUN_01131ab0), 0x351b79 (FUN_01131b50)
- Mnemonic profile (top): mov:13, push:11, call:5, pop:5, cmp:3, sub:3, and:2, je:2, add:2, cdq:2, idiv:2, test:1
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 0
- Image immediates referenced (sample): 0x110dddc, 0x111250b, 0x110de0b, 0x111250b, 0x110ddef, 0x110de53, 0xdeb0d9, 0x11335fc

## Supported behavioral claims
This body a 54-instruction routine with 14 callers. It has 13 mov, 11 push, 5 call, 5 pop, 3 cmp, 3 sub, 2 and, 2 je; the census records 4 direct calls, 1 indirect calls, 4 conditional jumps, 1 returns. Resolved callees include 0x33250b (FUN_0111250b), 0x33250b (FUN_0111250b), 0xb0d9 (_Allocate<8,std::_Default_allocate_traits,0>), 0x5ac55 (FUN_00e3ac55). The scout census records 54 decoded instructions over 155 body bytes.

These claims are static instruction-level observations over the full decoded body, retained
disassembly and scout census. Absolute data references are reported as image-base-relative
addresses; no quoted message or decoded parameter-name text is claimed unless the text itself
is present in the retained evidence. No claim is made about runtime behavior. The shared
helpers named above are identified only by their call edges; their own semantics are not
claimed here.

Observed in-family call edges include 0x32e538 reaches 0x32d53a, 0x32f7af reaches 0x32d53a, 0x330031 reaches 0x32d53a, 0x3303f4 reaches 0x32d53a, 0x330640 reaches 0x32d53a. 0x330640 is the largest body at 372 instructions; 0x32c613 has the most callers (533). All groupings rest on observed call edges, operands and mnemonics from the retained disassembly and scout census; no runtime game behavior is claimed.

## Unknowns
- The internal structure layouts and exact argument types are not established from bytes
  alone; only observed operands and call targets are reported.
- No stack layout, calling-convention detail beyond observed operands, or return-value
  contract is inferred where the disassembly does not show it.
- Several absolute data references (jump tables, pointer tables) are not readable text;
  they remain as addresses only and carry no quoted message.
- No runtime observation, allocation-size semantic or GPU/runtime equivalence is claimed.

## Disassembly excerpt (first 32 instructions of 54)
```asm
0110ddbc and dword ptr [0x1494a58] 0
0110ddc3 mov ecx dword ptr [0x1494a5c]
0110ddc9 push ebx
0110ddca push esi
0110ddcb push edi
0110ddcc test ecx ecx
0110ddce je 0x110dddc
0110ddd0 call 0x111250b
0110ddd5 and dword ptr [0x1494a5c] 0
0110dddc mov esi dword ptr [0x186a55c]
0110dde2 mov edi dword ptr [0x186a560]
0110dde8 push 0xc
0110ddea pop ebx
0110ddeb cmp esi edi
0110dded je 0x110de0b
0110ddef mov ecx dword ptr [esi + 8]
0110ddf2 call 0x111250b
0110ddf7 add esi ebx
0110ddf9 cmp esi edi
0110ddfb jne 0x110ddef
0110ddfd mov esi dword ptr [0x186a55c]
0110de03 mov edi esi
0110de05 mov dword ptr [0x186a560] edi
0110de0b mov eax dword ptr [0x186a564]
0110de10 sub eax esi
0110de12 cdq
0110de13 idiv ebx
0110de15 cmp eax 0x10
0110de18 jae 0x110de53
0110de1a sub edi esi
0110de1c mov eax edi
0110de1e cdq
```

## Acceptance
The per-RVA result in [T-356 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t356.json) binds this
page, the capture, the exact body and an author self-review.
`python tools/check_t356.py --record` reproduces the byte, decode, call and page checks; a
structural PASS is not a semantic acceptance, and an independent review remains required.
All twelve pages share one boundary gate run at the batch boundary.

## Limits
No page in this family counts a GPU candidate as accepted semantics; every claim above is
static instruction-level evidence, and no runtime observation supports any statement here.
