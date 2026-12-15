# FUN_00fb24ae (0x1d24ae)

- Ticket: T-242
- RVA: `0x1d24ae` / VA: `0xfb24ae` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 309 bytes, decoded 309 bytes, 87 instructions
- Body SHA256: `b0c8a58ab7178806f2673e2192e85275e9b5915dcc68dd38e70fc70206612df1`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-242-0x1d24ae.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1d24ae.txt`

<!-- procedure-contracts: 0x1d24ae -->

## Observed static contract
- Branches: calls_direct:11, calls_indirect:0, jumps_conditional:12, jumps_direct:8, returns:1
- Direct callees observed: 0x73a29 (__EH_prolog3_GS), 0x1de6ac (FUN_00fbe6ac), 0x182705 (FUN_00f62705), 0x1df0c5 (FUN_00fbf0c5), 0x1d36d7 (FUN_00fb36d7), 0x11da67 (FUN_00efda67), 0x21db72 (FUN_00ffdb72), 0x120ed (FUN_00df20ed)
- Direct callers observed (11 total, sample): 0x220b3d (FUN_010009a2), 0x220b66 (FUN_010009a2), 0x220b79 (FUN_010009a2), 0x220d4c (FUN_010009a2), 0x220dd3 (FUN_010009a2), 0x220e6d (FUN_010009a2)
- Mnemonic profile (top): mov:22, call:11, test:9, jmp:8, cmp:6, lea:5, je:4, xor:3, js:2, add:2, jne:2, jle:2
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 11
- Image immediates referenced (sample): 0x11246c5, 0xe53a29, 0xfbe6ac, 0xfb24e2, 0xfb24e2, 0xfb25dd, 0xfb2500, 0xf62705

## Supported behavioral claims
This body a 87-instruction scope-framed routine with 11 callers. It allocates 0x1c bytes via 0xe53a29 with scope-table VA 0x11246c5, calls 0xfbe6ac, tests eax and compares it to global [0x129aa58], with 11 calls and 9 tests, closing with 0xe539d3. The scout census records 87 decoded instructions and the call edges.

These claims are static instruction-level observations over the full decoded body, retained
disassembly and scout census. Absolute data references are reported as image-base-relative
addresses; no quoted message or decoded parameter-name text is claimed unless the text itself
is present in the retained evidence. No claim is made about runtime behavior. The shared
helpers named above are identified only by their call edges; their own semantics are not
claimed here.

The twelve bodies form one directly evidenced scope-framed dispatch/global-flag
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

## Disassembly excerpt (first 32 instructions of 87)
```asm
00fb24ae push 0x1c
00fb24b0 mov eax 0x11246c5
00fb24b5 call 0xe53a29
00fb24ba mov esi ecx
00fb24bc call 0xfbe6ac
00fb24c1 test eax eax
00fb24c3 js 0xfb24e2
00fb24c5 cmp eax dword ptr [0x129aa58]
00fb24cb jge 0xfb24e2
00fb24cd imul ecx eax 0xf70
00fb24d3 mov eax dword ptr [0x129aa54]
00fb24d8 add eax 0x14
00fb24db add eax ecx
00fb24dd jmp 0xfb25dd
00fb24e2 cmp byte ptr [0x129aa29] 0
00fb24e9 je 0xfb2500
00fb24eb call 0xf62705
00fb24f0 test eax eax
00fb24f2 js 0xfb2500
00fb24f4 mov ecx eax
00fb24f6 call 0xfbf0c5
00fb24fb jmp 0xfb25dd
00fb2500 mov al byte ptr [0x129aa0e]
00fb2505 xor edi edi
00fb2507 inc edi
00fb2508 test al al
00fb250a je 0xfb2541
00fb250c cmp dword ptr [0x129b324] edi
00fb2512 jne 0xfb2533
00fb2514 test esi esi
00fb2516 jle 0xfb2522
00fb2518 mov eax dword ptr [0xb65cf6c]
```

## Acceptance
The per-RVA result in [T-242 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t242.json) binds this
page, the capture, the exact body and an independent instruction-level review.
`python tools/check_t242.py --record` reproduces the byte, decode, call and page checks; a
structural PASS is not a semantic acceptance. All twelve pages share one boundary gate run at
the batch boundary.

## Limits
No page in this family counts a GPU candidate as accepted semantics; every claim above is
static instruction-level evidence, and no runtime observation supports any statement here.
