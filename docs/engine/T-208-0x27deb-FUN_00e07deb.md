# FUN_00e07deb (0x27deb)

- Ticket: T-208
- RVA: `0x27deb` / VA: `0xe07deb` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 138 bytes, decoded 138 bytes, 56 instructions
- Body SHA256: `120eab58853429f9ba359ef96a2603609b5723c9788831347253329fca58a04f`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-208-0x27deb.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x27deb.txt`

<!-- procedure-contracts: 0x27deb -->

## Observed static contract
- Branches: calls_direct:2, calls_indirect:0, jumps_conditional:3, jumps_direct:0, returns:1
- Direct callees observed: 0x72ea4 (free), 0x72e9b (FUN_00e52e9b)
- Direct callers observed (2 total, sample): 0x1e055d (FUN_00fc04ca), 0x1e0991 (FUN_00fc0928)
- Mnemonic profile (top): mov:24, push:7, pop:7, cmp:3, movsd:2, xor:2, call:2, je:1, mul:1, seto:1, neg:1, or:1
- SSE/FPU mnemonics observed: movsd
- Stack/frame memory operands: 1
- Image immediates referenced (sample): 0xe07e17, 0xe52ea4, 0xe52e9b, 0xe07e6c, 0xe07e52

## Supported behavioral claims
This body a 56-instruction structure copy helper. It loads a qword with movsd from [ebx] into [esi], copies [ebx+8] into [esi+8], and calls free and 0xe52e9b. The scout census records 56 decoded instructions, the movsd copy and the two call edges.

These claims are static instruction-level observations over the full decoded body, retained
disassembly and scout census. Absolute data references are reported as image-base-relative
addresses; no quoted message or decoded parameter-name text is claimed unless the text itself
is present in the retained evidence. No claim is made about runtime behavior. The shared
helpers named above are identified only by their call edges; their own semantics are not
claimed here.

The twelve bodies form one directly evidenced string/container memory-
management family of BZCC 2.0.185. The resolver 0xdeb26e is shared by 0x25c82,
0x25e84, 0x25f31, 0x26973, 0x26e04 and 0x26f99; the allocator 0xe5376a and
free are shared by 0x25c82, 0x25f71, 0x262aa, 0x2690c and 0x27deb. 0x2667b is
a large SEH routine that calls the in-family 0xe0690c four times, and 0x26e04
is another SEH routine with a catch frame. 0x25f31 calls itself recursively.
All groupings rest on observed call edges, operands and mnemonics from the
retained disassembly and scout census; no runtime game behavior is claimed.

## Unknowns
- The internal structure layouts and exact argument types are not established from bytes
  alone; only observed operands and call targets are reported.
- No stack layout, calling-convention detail beyond observed operands, or return-value
  contract is inferred where the disassembly does not show it.
- Several absolute data references (jump tables, pointer tables) are not readable text;
  they remain as addresses only and carry no quoted message.
- No runtime observation, allocation-size semantic or GPU/runtime equivalence is claimed.

## Disassembly excerpt (first 32 instructions of 56)
```asm
00e07deb push ebp
00e07dec mov ebp esp
00e07dee push ebx
00e07def mov ebx dword ptr [ebp + 8]
00e07df2 push esi
00e07df3 mov esi ecx
00e07df5 push edi
00e07df6 movsd xmm0 qword ptr [ebx]
00e07dfa xor edi edi
00e07dfc movsd qword ptr [esi] xmm0
00e07e00 mov eax dword ptr [ebx + 8]
00e07e03 mov dword ptr [esi + 8] eax
00e07e06 cmp dword ptr [esi + 0x14] edi
00e07e09 je 0xe07e17
00e07e0b push dword ptr [esi + 0x14]
00e07e0e call 0xe52ea4
00e07e13 pop ecx
00e07e14 mov dword ptr [esi + 0x14] edi
00e07e17 mov dword ptr [esi + 0xc] edi
00e07e1a xor ecx ecx
00e07e1c mov dword ptr [esi + 0x10] edi
00e07e1f mov eax dword ptr [ebx + 0xc]
00e07e22 mov dword ptr [esi + 0xc] eax
00e07e25 mov eax dword ptr [ebx + 0x10]
00e07e28 push 8
00e07e2a pop edx
00e07e2b mov dword ptr [esi + 0x10] eax
00e07e2e mul edx
00e07e30 seto cl
00e07e33 neg ecx
00e07e35 or ecx eax
00e07e37 push ecx
```

## Acceptance
The per-RVA result in [T-208 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t208.json) binds this
page, the capture, the exact body and an independent instruction-level review.
`python tools/check_t208.py --record` reproduces the byte, decode, call and page checks; a
structural PASS is not a semantic acceptance. All twelve pages share one boundary gate run at
the batch boundary.

## Limits
No page in this family counts a GPU candidate as accepted semantics; every claim above is
static instruction-level evidence, and no runtime observation supports any statement here.
