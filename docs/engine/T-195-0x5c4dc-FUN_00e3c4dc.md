# FUN_00e3c4dc (0x5c4dc)

- Ticket: T-195
- RVA: `0x5c4dc` / VA: `0xe3c4dc` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 119 bytes, decoded 119 bytes, 37 instructions
- Body SHA256: `b795e31956ba9179911c8ce5868e808ed907e9c52985ac83b33bf7b71094bd97`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-195-0x5c4dc.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x5c4dc.txt`

<!-- procedure-contracts: 0x5c4dc -->

## Observed static contract
- Branches: calls_direct:8, calls_indirect:1, jumps_conditional:4, jumps_direct:0, returns:0
- Direct callees observed: 0x5e478 (FUN_00e3e478), 0x5d564 (FUN_00e3d564), 0x5d43d (FUN_00e3d43d), 0x5d4b5 (FUN_00e3d4b5), 0x61626 (FUN_00e41626), 0x62363 (FUN_00e42363), 0x5d37f (FUN_00e3d37f), 0x5b265 (FUN_00e3b265)
- Direct callers observed (1 total, sample): 0x1c0c73 (FUN_00fa0c68)
- Mnemonic profile (top): mov:9, call:9, push:5, cmp:3, je:3, lea:2, pop:2, jne:1, test:1, add:1, jmp:1
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 0
- Image immediates referenced (sample): 0xe3e478, 0xe3c506, 0xe3c506, 0x1185e00, 0xe3c52e, 0x11fce34, 0xe3d564, 0xe3c52e

## Supported behavioral claims
This body a 37-instruction object dispatcher. It calls 0xe3e478, tests [esi+8] against zero and [esi+0x7fc] against zero, then pushes [esi+0x808], the constant 0x1185e00 and esi and makes an indirect call through eax. The scout census records 37 decoded instructions, both null gates and the indirect call.

These claims are static instruction-level observations over the full decoded body, retained
disassembly and scout census. Absolute data references are reported as image-base-relative
addresses; no quoted message or decoded parameter-name text is claimed unless the text itself
is present in the retained evidence. No claim is made about runtime behavior. The shared
helpers named above are identified only by their call edges; their own semantics are not
claimed here.

The twelve bodies form one directly evidenced mode-dispatch and argument-copy
family of BZCC 2.0.185. Most members open with a stack cookie [0x123c034] and
read the object argument to test a mode: 0x5c013 mode 1 on [esi+0x20], 0x5e7cc,
0x5e916, 0x5e9d8 and 0x5f280 mode 2 on [object+0x24], and 0x5c22d checks
[edi+0x928] against 3. On a matched mode they load the adjacent field
[object+0x20] and continue with further calls. 0x5bdfe and 0x5cb22 copy 24 bytes
from the stack argument area with three movsd stores. 0x5c2f2 is gated on the
global byte [0x123d8e0] and calls through the indirect pointer [0x12593a0];
0x5c4dc dispatches through an object vtable entry at [esi+0x7fc]; 0x5c5d1 walks
the global list [0x129a56c]; 0x5c67b is a null-check routine. All groupings rest
on observed call edges, operands and mnemonics from the retained disassembly and
scout census; no runtime game behavior is claimed.

## Unknowns
- The internal structure layouts and exact argument types are not established from bytes
  alone; only observed operands and call targets are reported.
- No stack layout, calling-convention detail beyond observed operands, or return-value
  contract is inferred where the disassembly does not show it.
- Several absolute data references (jump tables, pointer tables) are not readable text;
  they remain as addresses only and carry no quoted message.
- No runtime observation, allocation-size semantic or GPU/runtime equivalence is claimed.

## Disassembly excerpt (first 32 instructions of 37)
```asm
00e3c4dc push esi
00e3c4dd push edi
00e3c4de mov esi ecx
00e3c4e0 call 0xe3e478
00e3c4e5 cmp dword ptr [esi + 8] 0
00e3c4e9 jne 0xe3c506
00e3c4eb mov eax dword ptr [esi + 0x7fc]
00e3c4f1 test eax eax
00e3c4f3 je 0xe3c506
00e3c4f5 push dword ptr [esi + 0x808]
00e3c4fb push 0x1185e00
00e3c500 push esi
00e3c501 call eax
00e3c503 add esp 0xc
00e3c506 cmp dword ptr [esi] 0
00e3c509 je 0xe3c52e
00e3c50b lea edi [esi + 0x1c]
00e3c50e mov edx 0x11fce34
00e3c513 mov ecx edi
00e3c515 call 0xe3d564
00e3c51a cmp dword ptr [edi + 4] 3
00e3c51e je 0xe3c52e
00e3c520 mov ecx edi
00e3c522 call 0xe3d43d
00e3c527 mov ecx edi
00e3c529 call 0xe3d4b5
00e3c52e mov ecx esi
00e3c530 call 0xe41626
00e3c535 mov ecx esi
00e3c537 call 0xe42363
00e3c53c lea ecx [esi + 0x1c]
00e3c53f call 0xe3d37f
```

## Acceptance
The per-RVA result in [T-195 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t195.json) binds this
page, the capture, the exact body and an independent instruction-level review.
`python tools/check_t195.py --record` reproduces the byte, decode, call and page checks; a
structural PASS is not a semantic acceptance. All twelve pages share one boundary gate run at
the batch boundary.

## Limits
No page in this family counts a GPU candidate as accepted semantics; every claim above is
static instruction-level evidence, and no runtime observation supports any statement here.
