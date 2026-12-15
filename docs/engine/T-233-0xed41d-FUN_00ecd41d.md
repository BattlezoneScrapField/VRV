# FUN_00ecd41d (0xed41d)

- Ticket: T-233
- RVA: `0xed41d` / VA: `0xecd41d` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 537 bytes, decoded 537 bytes, 140 instructions
- Body SHA256: `9a92d5815f0c3021cfe2a64a652dcebcc7c56b2687e2254f569cecb98a205820`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-233-0xed41d.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xed41d.txt`

<!-- procedure-contracts: 0xed41d -->

## Observed static contract
- Branches: calls_direct:9, calls_indirect:2, jumps_conditional:18, jumps_direct:5, returns:1
- Direct callees observed: 0xedb20 (FUN_00ecdb20), 0xf36c4 (FUN_00ed36c4), 0xf3a43 (FUN_00ed3a43), 0xe692 (FUN_00dee692), 0x6502c (FUN_00e4502c), 0x32dd81 (FUN_0110dd81), 0xf3426 (FUN_00ed3426), 0xf5dd1 (FUN_00ed5dd1)
- Direct callers observed (1 total, sample): 0xf1aa7 (FUN_00ed1a4d)
- Mnemonic profile (top): mov:36, push:20, cmp:14, call:11, je:8, jne:6, pop:6, lea:6, jmp:5, test:5, add:4, xor:3
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 10
- Image immediates referenced (sample): 0x123c034, 0xecd44a, 0xecdb20, 0xecd628, 0xecd5a7, 0xecd628, 0xed36c4, 0xecd628

## Supported behavioral claims
This body a 140-instruction routine with a 0x110-byte frame and stack cookie. It compares byte [eax+0x8ca] and globals [0x188fe1f]/[0x126ab8c] to zero, calls the in-family 0xedb20 and 0xed36c4, tests al and reaches 0xf3a43, 0xe692 and 0x6502c, ending through 0xe52e4c. The scout census records 140 decoded instructions and the call edges.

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

## Disassembly excerpt (first 32 instructions of 140)
```asm
00ecd41d push ebp
00ecd41e mov ebp esp
00ecd420 sub esp 0x110
00ecd426 mov eax dword ptr [0x123c034]
00ecd42b xor eax ebp
00ecd42d mov dword ptr [ebp - 4] eax
00ecd430 mov eax dword ptr [0x12a2ec0]
00ecd435 push ebx
00ecd436 push edi
00ecd437 cmp byte ptr [eax + 0x8ca] 0
00ecd43e jne 0xecd44a
00ecd440 call 0xecdb20
00ecd445 jmp 0xecd628
00ecd44a cmp byte ptr [0x188fe1f] 0
00ecd451 je 0xecd5a7
00ecd457 cmp dword ptr [0x126ab8c] 0
00ecd45e jne 0xecd628
00ecd464 mov ecx 0x629fecc
00ecd469 call 0xed36c4
00ecd46e test al al
00ecd470 je 0xecd628
00ecd476 mov eax dword ptr [0x126ab84]
00ecd47b xor ebx ebx
00ecd47d inc eax
00ecd47e mov dword ptr [0x126ab84] eax
00ecd483 mov ecx dword ptr [eax*4 + 0xb6445d0]
00ecd48a mov dword ptr [0x123ce44] ecx
00ecd490 cmp ecx -1
00ecd493 jne 0xecd4a7
00ecd495 mov ecx dword ptr [0xb6445d0]
00ecd49b mov dword ptr [0x126ab84] ebx
00ecd4a1 mov dword ptr [0x123ce44] ecx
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
