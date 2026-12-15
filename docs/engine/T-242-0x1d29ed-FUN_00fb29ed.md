# FUN_00fb29ed (0x1d29ed)

- Ticket: T-242
- RVA: `0x1d29ed` / VA: `0xfb29ed` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 92 bytes, decoded 92 bytes, 31 instructions
- Body SHA256: `403ad5ee286445b15c2eff74bae9d5c35ec3a9211971ddf06f8cd27561ea33ce`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-242-0x1d29ed.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1d29ed.txt`

<!-- procedure-contracts: 0x1d29ed -->

## Observed static contract
- Branches: calls_direct:6, calls_indirect:0, jumps_conditional:0, jumps_direct:0, returns:1
- Direct callees observed: 0x739f5 (__EH_prolog3), 0x72e5d (FUN_00e52e5d), 0x7458d (memset), 0x31baa8 (FUN_010fbaa8), 0x31b9b1 (FUN_010fb9b1), 0x739be (__EH_epilog3)
- Direct callers observed (6 total, sample): 0x1c705f (FUN_00fa7005), 0x1ccf53 (FUN_00face1e), 0x1cd626 (FUN_00face1e), 0x1d0f2d (FUN_00fb0ed6), 0x1e9487 (FUN_00fc9470), 0x1e9c11 (FUN_00fc9a00)
- Mnemonic profile (top): push:11, mov:8, call:6, add:2, pop:1, xor:1, or:1, ret:1
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 3
- Image immediates referenced (sample): 0x11246f7, 0xe539f5, 0xe52e5d, 0xe5458d, 0x1193350, 0x10fbaa8, 0x10fb9b1, 0xe539be

## Supported behavioral claims
This body a 31-instruction scope-framed routine with six callers. It allocates 4 bytes via 0xe539f5 with scope-table VA 0x11246f7, calls 0xe52e5d, 0xe5458d and 0x10fbaa8, and closes with 0xe539be and ret. The scout census records 31 decoded instructions and the call edges.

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

## Disassembly excerpt (first 32 instructions of 31)
```asm
00fb29ed push 4
00fb29ef mov eax 0x11246f7
00fb29f4 call 0xe539f5
00fb29f9 mov edi ecx
00fb29fb push 0x38
00fb29fd call 0xe52e5d
00fb2a02 mov esi eax
00fb2a04 pop ecx
00fb2a05 mov dword ptr [ebp - 0x10] esi
00fb2a08 xor ebx ebx
00fb2a0a push 0x38
00fb2a0c push ebx
00fb2a0d push esi
00fb2a0e mov dword ptr [ebp - 4] ebx
00fb2a11 call 0xe5458d
00fb2a16 add esp 0xc
00fb2a19 mov ecx esi
00fb2a1b push dword ptr [0xb65ce60]
00fb2a21 push 0x1193350
00fb2a26 call 0x10fbaa8
00fb2a2b or dword ptr [ebp - 4] 0xffffffff
00fb2a2f mov edx edi
00fb2a31 push ebx
00fb2a32 push ebx
00fb2a33 push eax
00fb2a34 push ecx
00fb2a35 mov ecx dword ptr [0xb65ce5c]
00fb2a3b call 0x10fb9b1
00fb2a40 add esp 0x10
00fb2a43 call 0xe539be
00fb2a48 ret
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
