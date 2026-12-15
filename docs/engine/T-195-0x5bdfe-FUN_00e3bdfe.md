# FUN_00e3bdfe (0x5bdfe)

- Ticket: T-195
- RVA: `0x5bdfe` / VA: `0xe3bdfe` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 445 bytes, decoded 445 bytes, 141 instructions
- Body SHA256: `8acd85b813ce7ec15bbe8596e54700598a6fb4ece8594b0535c9583502443f98`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-195-0x5bdfe.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x5bdfe.txt`

<!-- procedure-contracts: 0x5bdfe -->

## Observed static contract
- Branches: calls_direct:11, calls_indirect:4, jumps_conditional:11, jumps_direct:3, returns:1
- Direct callees observed: 0x5cb22 (FUN_00e3cb22), 0x5cc10 (FUN_00e3cc10), 0x5cc72 (FUN_00e3cc72), 0x5b265 (FUN_00e3b265), 0x5cbab (FUN_00e3cbab), 0x5bca8 (FUN_00e3bca8), 0x5cc72 (FUN_00e3cc72), 0x5b265 (FUN_00e3b265)
- Direct callers observed (2 total, sample): 0x1c2242 (FUN_00fa2174), 0x1c23c0 (FUN_00fa2174)
- Mnemonic profile (top): mov:47, push:19, call:15, movsd:10, lea:8, test:7, pop:6, xor:5, jne:5, cmp:4, je:4, jmp:3
- SSE/FPU mnemonics observed: movsd
- Stack/frame memory operands: 9
- Image immediates referenced (sample): 0x123c034, 0xe3be2b, 0xe3be85, 0x11335dc, 0xe3cb22, 0xe3be8c, 0xe3bfac, 0xe3b6cb

## Supported behavioral claims
This body a 141-instruction cookie-framed routine that copies 24 bytes from the stack argument area [ebp+8] into a local [ebp-0x14] with three movsd stores, using ebx=ecx and esi=[ebp+8] as sources. The scout census records 141 decoded instructions, the 24-byte copy and the observed call edges; no runtime meaning is assigned to the copied fields.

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

## Disassembly excerpt (first 32 instructions of 141)
```asm
00e3bdfe push ebp
00e3bdff mov ebp esp
00e3be01 sub esp 0x18
00e3be04 mov eax dword ptr [0x123c034]
00e3be09 xor eax ebp
00e3be0b mov dword ptr [ebp - 4] eax
00e3be0e push ebx
00e3be0f push esi
00e3be10 push edi
00e3be11 lea esi [ebp + 8]
00e3be14 mov ebx ecx
00e3be16 lea edi [ebp - 0x14]
00e3be19 movsd dword ptr es:[edi] dword ptr [esi]
00e3be1a push 2
00e3be1c movsd dword ptr es:[edi] dword ptr [esi]
00e3be1d movsd dword ptr es:[edi] dword ptr [esi]
00e3be1e movsd dword ptr es:[edi] dword ptr [esi]
00e3be1f xor edi edi
00e3be21 inc edi
00e3be22 pop esi
00e3be23 cmp ebx edi
00e3be25 je 0xe3be2b
00e3be27 cmp ebx esi
00e3be29 jne 0xe3be85
00e3be2b push 0x12
00e3be2d push 0
00e3be2f push 0xb6d7a10
00e3be34 call dword ptr [0x11335dc]
00e3be3a mov eax dword ptr [0xb6e1f3c]
00e3be3f mov edx ebx
00e3be41 push 0x10
00e3be43 pop ecx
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
