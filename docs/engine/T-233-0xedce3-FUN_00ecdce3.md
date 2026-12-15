# FUN_00ecdce3 (0xedce3)

- Ticket: T-233
- RVA: `0xedce3` / VA: `0xecdce3` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 291 bytes, decoded 291 bytes, 93 instructions
- Body SHA256: `6b102c3d5633843c38ee87e3624a14fc0213c4100c55a05d8e77f337a0946871`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-233-0xedce3.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xedce3.txt`

<!-- procedure-contracts: 0xedce3 -->

## Observed static contract
- Branches: calls_direct:5, calls_indirect:1, jumps_conditional:15, jumps_direct:1, returns:1
- Direct callees observed: 0xedfc6 (FUN_00ecdfc6), 0x73ae0 (__alloca_probe_16), 0x7458d (memset), 0xedfc6 (FUN_00ecdfc6), 0x72e4c (__security_check_cookie)
- Direct callers observed (4 total, sample): 0xf16f0 (unnamed), 0xf1a76 (FUN_00ed1a4d), 0x118b67 (FUN_00ef8a0c), 0x118ef4 (unnamed)
- Mnemonic profile (top): mov:28, push:11, cmp:11, je:8, call:6, xor:4, test:4, lea:3, pop:3, jne:2, jb:2, add:2
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 6
- Image immediates referenced (sample): 0x123c034, 0xecddf4, 0xecdd45, 0x1000000, 0xecdd45, 0xecddf4, 0xecdd39, 0xecdfc6

## Supported behavioral claims
This body a 93-instruction routine with four callers. It tests ebx/cl, compares eax to 0x1000000 and esi to eax and [ecx+0xb0] to edi, calls the in-family 0xedfc6 twice, 0x73ae0 and 0x7458d, and ends through 0xe52e4c. The scout census records 93 decoded instructions and the call edges.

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

## Disassembly excerpt (first 32 instructions of 93)
```asm
00ecdce3 push ebp
00ecdce4 mov ebp esp
00ecdce6 sub esp 0xc
00ecdce9 mov eax dword ptr [0x123c034]
00ecdcee xor eax ebp
00ecdcf0 mov dword ptr [ebp - 4] eax
00ecdcf3 push ebx
00ecdcf4 mov ebx dword ptr [0x126ab94]
00ecdcfa push esi
00ecdcfb push edi
00ecdcfc test ebx ebx
00ecdcfe je 0xecddf4
00ecdd04 mov eax dword ptr [0x126ab90]
00ecdd09 test cl cl
00ecdd0b je 0xecdd45
00ecdd0d cmp eax 0x1000000
00ecdd12 jl 0xecdd45
00ecdd14 mov eax dword ptr [ebx + 4]
00ecdd17 mov esi dword ptr [eax]
00ecdd19 cmp esi eax
00ecdd1b je 0xecddf4
00ecdd21 xor edi edi
00ecdd23 mov ecx dword ptr [esi + 0xc]
00ecdd26 cmp dword ptr [ecx + 0xb0] edi
00ecdd2c je 0xecdd39
00ecdd2e call 0xecdfc6
00ecdd33 mov ebx dword ptr [0x126ab94]
00ecdd39 mov esi dword ptr [esi]
00ecdd3b cmp esi dword ptr [ebx + 4]
00ecdd3e jne 0xecdd23
00ecdd40 jmp 0xecddf4
00ecdd45 cmp dword ptr [0x126ac10] eax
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
