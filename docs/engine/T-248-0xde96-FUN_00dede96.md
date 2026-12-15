# FUN_00dede96 (0xde96)

- Ticket: T-248
- RVA: `0xde96` / VA: `0xdede96` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 273 bytes, decoded 273 bytes, 94 instructions
- Body SHA256: `2ca4d1fb3a03600b700e5e76f7ee5abab17f62cd2ea6353b5b4697fc3b9b3b79`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-248-0xde96.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xde96.txt`

<!-- procedure-contracts: 0xde96 -->

## Observed static contract
- Branches: calls_direct:5, calls_indirect:0, jumps_conditional:7, jumps_direct:3, returns:1
- Direct callees observed: 0x73a97 (__EH_prolog3_catch_GS), 0xb9f9 (_Fnv1a_append_bytes), 0xb26e (FUN_00deb26e), 0x739e4 (FUN_00e539e4), 0xdfcd (FUN_00dedfcd)
- Direct callers observed (3 total, sample): 0xdcdd (FUN_00dedc6d), 0xdd9d (FUN_00dedd79), 0xddef (FUN_00deddab)
- Mnemonic profile (top): mov:59, cmp:7, push:6, call:5, je:4, jne:3, jmp:3, and:2, pop:2, add:1, dec:1, ret:1
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 15
- Image immediates referenced (sample): 0x11192b8, 0xe53a97, 0xdeb9f9, 0xdedf21, 0xdedf21, 0xdedee0, 0xdeb26e, 0xe539e4

## Supported behavioral claims
This body a 94-instruction routine with three callers, structurally parallel to 0xb814. It allocates via 0xe53a97 with scope-table VA 0x11192b8, calls 0xb9f9, sets byte [eax+4] to 1, compares edi/edx and reaches 0x739e4, returning through the epilogue. The scout census records 94 decoded instructions and the call edges.

These claims are static instruction-level observations over the full decoded body, retained
disassembly and scout census. Absolute data references are reported as image-base-relative
addresses; no quoted message or decoded parameter-name text is claimed unless the text itself
is present in the retained evidence. No claim is made about runtime behavior. The shared
helpers named above are identified only by their call edges; their own semantics are not
claimed here.

The twelve bodies form one directly evidenced pointer-list lookup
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

## Disassembly excerpt (first 32 instructions of 94)
```asm
00dede96 push 0x18
00dede98 mov eax 0x11192b8
00dede9d call 0xe53a97
00dedea2 mov dword ptr [ebp - 0x1c] ecx
00dedea5 mov esi dword ptr [ebp + 0xc]
00dedea8 mov eax dword ptr [ebp + 8]
00dedeab and dword ptr [ebp - 4] 0
00dedeaf push 4
00dedeb1 push esi
00dedeb2 push 0x811c9dc5
00dedeb7 mov dword ptr [ebp - 0x24] ecx
00dedeba mov dword ptr [ebp - 0x20] eax
00dedebd call 0xdeb9f9
00dedec2 mov ecx dword ptr [ebp - 0x1c]
00dedec5 add esp 0xc
00dedec8 mov ebx dword ptr [ecx + 0x18]
00dedecb mov edi dword ptr [ecx + 4]
00dedece and ebx eax
00deded0 mov eax dword ptr [ecx + 0xc]
00deded3 mov edx dword ptr [eax + ebx*8]
00deded6 cmp edi edx
00deded8 je 0xdedf21
00dededa mov edi dword ptr [eax + ebx*8 + 4]
00dedede mov edi dword ptr [edi]
00dedee0 cmp edi edx
00dedee2 je 0xdedf21
00dedee4 mov edi dword ptr [edi + 4]
00dedee7 mov eax dword ptr [esi]
00dedee9 cmp eax dword ptr [edi + 8]
00dedeec jne 0xdedee0
00dedeee mov esi dword ptr [ebp + 0x10]
00dedef1 push 0x10
```

## Acceptance
The per-RVA result in [T-248 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t248.json) binds this
page, the capture, the exact body and an independent instruction-level review.
`python tools/check_t248.py --record` reproduces the byte, decode, call and page checks; a
structural PASS is not a semantic acceptance. All twelve pages share one boundary gate run at
the batch boundary.

## Limits
No page in this family counts a GPU candidate as accepted semantics; every claim above is
static instruction-level evidence, and no runtime observation supports any statement here.
