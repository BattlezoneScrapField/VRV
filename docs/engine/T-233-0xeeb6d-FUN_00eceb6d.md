# FUN_00eceb6d (0xeeb6d)

- Ticket: T-233
- RVA: `0xeeb6d` / VA: `0xeceb6d` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 533 bytes, decoded 533 bytes, 133 instructions
- Body SHA256: `1abca67f4ca580d463bd3a70b233caff47e02352756c87ae9885501c779c5388`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-233-0xeeb6d.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xeeb6d.txt`

<!-- procedure-contracts: 0xeeb6d -->

## Observed static contract
- Branches: calls_direct:15, calls_indirect:1, jumps_conditional:14, jumps_direct:3, returns:1
- Direct callees observed: 0xeede9 (FUN_00ecede9), 0xf39c6 (FUN_00ed39c6), 0xeede9 (FUN_00ecede9), 0x32c88b (FUN_0110c88b), 0x1230d (FUN_00df230d), 0x109ec (FUN_00df09ec), 0x7458d (memset), 0x10a16 (FUN_00df0a16)
- Direct callers observed (0 total, sample): none observed
- Mnemonic profile (top): mov:33, push:24, call:16, cmp:10, je:8, lea:7, pop:6, jne:5, movss:4, xor:3, test:3, add:3
- SSE/FPU mnemonics observed: addss, comiss, movss
- Stack/frame memory operands: 12
- Image immediates referenced (sample): 0x123c034, 0x123d730, 0xeced6d, 0xecec36, 0xecebbf, 0xecebbf, 0xecede9, 0xececd9

## Supported behavioral claims
This body a 133-instruction 8-byte-aligned routine with a 0x9c-byte frame. It compares globals [0x123d730], [0x126ac64], [0x1263dd6], [0x126ac5c] and [0x14b4450] against ebx/bl, calls 0xeede9 twice, 0xf39c6, 0x32c88b and 0x1230d, with an addss/comiss/movss profile. The scout census records 133 decoded instructions and the 16 call sites.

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

## Disassembly excerpt (first 32 instructions of 133)
```asm
00eceb6d push ebp
00eceb6e mov ebp esp
00eceb70 and esp 0xfffffff8
00eceb73 sub esp 0x9c
00eceb79 mov eax dword ptr [0x123c034]
00eceb7e xor eax esp
00eceb80 mov dword ptr [esp + 0x98] eax
00eceb87 cmp dword ptr [0x123d730] 0
00eceb8e push ebx
00eceb8f push esi
00eceb90 push edi
00eceb91 jne 0xeced6d
00eceb97 xor ebx ebx
00eceb99 mov edi 0x14b4400
00eceb9e cmp byte ptr [0x126ac64] bl
00eceba4 je 0xecec36
00ecebaa cmp byte ptr [0x1263dd6] bl
00ecebb0 je 0xecebbf
00ecebb2 cmp dword ptr [0x126ac5c] ebx
00ecebb8 je 0xecebbf
00ecebba call 0xecede9
00ecebbf cmp dword ptr [0x14b4450] ebx
00ecebc5 je 0xececd9
00ecebcb mov eax dword ptr [0x14b444c]
00ecebd0 mov eax dword ptr [eax]
00ecebd2 mov esi dword ptr [eax + 8]
00ecebd5 test esi esi
00ecebd7 je 0xececd9
00ecebdd mov eax dword ptr [0x12a8e18]
00ecebe2 movss xmm0 dword ptr [esi + 0x10c]
00ecebea comiss xmm0 dword ptr [eax + 0xb0]
00ecebf1 ja 0xeced6d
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
