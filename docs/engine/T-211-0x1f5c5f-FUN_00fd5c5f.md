# FUN_00fd5c5f (0x1f5c5f)

- Ticket: T-211
- RVA: `0x1f5c5f` / VA: `0xfd5c5f` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 450 bytes, decoded 450 bytes, 112 instructions
- Body SHA256: `d3b526580015df60d95f2fcdece79fb703096e76dc274e2c040e9e02e7133d87`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-211-0x1f5c5f.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1f5c5f.txt`

<!-- procedure-contracts: 0x1f5c5f -->

## Observed static contract
- Branches: calls_direct:14, calls_indirect:0, jumps_conditional:0, jumps_direct:0, returns:1
- Direct callees observed: 0x739f5 (__EH_prolog3), 0x204d32 (FUN_00fe4d32), 0x16b0a5 (FUN_00f4b0a5), 0x16b0a5 (FUN_00f4b0a5), 0x169692 (FUN_00f49692), 0x16af97 (FUN_00f4af97), 0x16a637 (FUN_00f4a637), 0x1f3204 (FUN_00fd3204)
- Direct callers observed (1 total, sample): 0x1f5c47 (unnamed)
- Mnemonic profile (top): mov:33, push:32, call:14, movss:10, lea:9, pop:5, add:4, and:1, xor:1, rep stosd:1, maxss:1, ret:1
- SSE/FPU mnemonics observed: maxss, movss
- Stack/frame memory operands: 9
- Image immediates referenced (sample): 0x1125447, 0xe539f5, 0xfe4d32, 0x11b74d4, 0xf4b0a5, 0xf4b0a5, 0xf49692, 0xf4af97

## Supported behavioral claims
This body a 112-instruction SEH-framed routine using __EH_prolog3. It allocates via 0xe539f5 with 4, calls 0xfe4d32, 0xf4b0a5 repeatedly, 0xf49692, 0xf4af97, 0xf4a637 twice, the in-family 0xfd3204 twice, 0xf4a637 again and 0xfe5285 before __EH_epilog3. The scout census records 112 decoded instructions, ten movss and the 14 call sites.

These claims are static instruction-level observations over the full decoded body, retained
disassembly and scout census. Absolute data references are reported as image-base-relative
addresses; no quoted message or decoded parameter-name text is claimed unless the text itself
is present in the retained evidence. No claim is made about runtime behavior. The shared
helpers named above are identified only by their call edges; their own semantics are not
claimed here.

The twelve bodies form one directly evidenced SEH-framed dispatcher and
UI-handler family of BZCC 2.0.185. The resolver 0x32dd81 is shared by 0x1f07bc,
0x1f1cc4, 0x1f26af and 0x1f3204; the helper 0xdedb5b is shared by 0x1f1bdc,
0x1f1cc4, 0x1f2e7f and 0x1f3130. The trio 0x1f4c75, 0x1f5c5f and 0x1f6e60
are SEH frames with a 4-byte alloca, a 0xfe4d32 call and repeated 0x16b0a5
calls with 39/10/13 movss operations respectively. 0x1f1cc4 reaches the
in-family 0xb467 constructor twice, and 0x1f5c5f reaches 0xfd3204 twice.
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

## Disassembly excerpt (first 32 instructions of 112)
```asm
00fd5c5f push 4
00fd5c61 mov eax 0x1125447
00fd5c66 call 0xe539f5
00fd5c6b mov esi ecx
00fd5c6d mov dword ptr [ebp - 0x10] esi
00fd5c70 push dword ptr [ebp + 0xc]
00fd5c73 mov ebx dword ptr [ebp + 8]
00fd5c76 push ebx
00fd5c77 call 0xfe4d32
00fd5c7c and dword ptr [ebp - 4] 0
00fd5c80 lea edx [esi + 0x730]
00fd5c86 push 8
00fd5c88 pop ecx
00fd5c89 mov edi edx
00fd5c8b mov dword ptr [esi] 0x11b74d4
00fd5c91 xor eax eax
00fd5c93 rep stosd dword ptr es:[edi] eax
00fd5c95 movss xmm0 dword ptr [ebx + 0x730]
00fd5c9d mov edi 0x6242dcc6
00fd5ca2 push ecx
00fd5ca3 mov ecx dword ptr [esi + 0xac]
00fd5ca9 movss dword ptr [esp] xmm0
00fd5cae push edx
00fd5caf push 0xaf07fc91
00fd5cb4 mov edx edi
00fd5cb6 call 0xf4b0a5
00fd5cbb movss xmm0 dword ptr [ebx + 0x734]
00fd5cc3 lea eax [esi + 0x734]
00fd5cc9 pop ecx
00fd5cca pop ecx
00fd5ccb mov ecx dword ptr [esi + 0xac]
00fd5cd1 mov edx edi
```

## Acceptance
The per-RVA result in [T-211 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t211.json) binds this
page, the capture, the exact body and an independent instruction-level review.
`python tools/check_t211.py --record` reproduces the byte, decode, call and page checks; a
structural PASS is not a semantic acceptance. All twelve pages share one boundary gate run at
the batch boundary.

## Limits
No page in this family counts a GPU candidate as accepted semantics; every claim above is
static instruction-level evidence, and no runtime observation supports any statement here.
