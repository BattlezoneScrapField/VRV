# FUN_00deaf4b (0xaf4b)

- Ticket: T-237
- RVA: `0xaf4b` / VA: `0xdeaf4b` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 195 bytes, decoded 195 bytes, 79 instructions
- Body SHA256: `11ea07be3cc2ad25a032de9d804b69fa365fea5d6ee9319e7480bbeac2f7eb76`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-237-0xaf4b.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xaf4b.txt`

<!-- procedure-contracts: 0xaf4b -->

## Observed static contract
- Branches: calls_direct:4, calls_indirect:3, jumps_conditional:2, jumps_direct:1, returns:1
- Direct callees observed: 0xb00f (FUN_00deb00f), 0xb0d9 (_Allocate<8,std::_Default_allocate_traits,0>), 0xaef3 (FUN_00deaef3), 0xae90 (FUN_00deae90)
- Direct callers observed (6 total, sample): 0xae14 (FUN_00deadf8), 0x1a0f88 (FUN_00f80c44), 0x1a1014 (FUN_00f80c44), 0x1f2a80 (FUN_00fd2733), 0x251380 (FUN_010312e6), 0x28c874 (FUN_0106c83f)
- Mnemonic profile (top): mov:24, push:18, call:7, sub:6, add:5, pop:4, cmp:3, sar:2, shl:2, je:1, inc:1, or:1
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 12
- Image immediates referenced (sample): 0xdeb009, 0xdeb00f, 0xdeb0d9, 0xdeafc7, 0x11335fc, 0xdeafef, 0x11335fc, 0xdeaef3

## Supported behavioral claims
This body a 79-instruction routine with six callers. It computes source and destination dword counts, calls 0xdeb00f and 0xdeb0d9, performs one or two block copies through [0x11335fc], calls 0xdeaef3 and returns ret 8; overflow calls 0xdeae90. The scout census records 79 decoded instructions and the seven call sites.

These claims are static instruction-level observations over the full decoded body, retained
disassembly and scout census. Absolute data references are reported as image-base-relative
addresses; no quoted message or decoded parameter-name text is claimed unless the text itself
is present in the retained evidence. No claim is made about runtime behavior. The shared
helpers named above are identified only by their call edges; their own semantics are not
claimed here.

The twelve bodies form one directly evidenced container bounds/allocator helper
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

## Disassembly excerpt (first 32 instructions of 79)
```asm
00deaf4b push ebp
00deaf4c mov ebp esp
00deaf4e sub esp 0x10
00deaf51 push ebx
00deaf52 mov ebx dword ptr [ebp + 8]
00deaf55 push esi
00deaf56 push edi
00deaf57 mov edi ecx
00deaf59 mov esi ebx
00deaf5b mov eax dword ptr [edi + 4]
00deaf5e sub eax dword ptr [edi]
00deaf60 sub esi dword ptr [edi]
00deaf62 sar eax 2
00deaf65 sar esi 2
00deaf68 cmp eax 0x3fffffff
00deaf6d je 0xdeb009
00deaf73 inc eax
00deaf74 push eax
00deaf75 mov dword ptr [ebp - 0x10] eax
00deaf78 call 0xdeb00f
00deaf7d mov ecx eax
00deaf7f mov dword ptr [ebp - 0xc] eax
00deaf82 shl ecx 2
00deaf85 or edx 0xffffffff
00deaf88 cmp eax 0x3fffffff
00deaf8d cmova ecx edx
00deaf90 push ecx
00deaf91 call 0xdeb0d9
00deaf96 mov edx eax
00deaf98 mov eax esi
00deaf9a pop ecx
00deaf9b mov ecx dword ptr [ebp + 0xc]
```

## Acceptance
The per-RVA result in [T-237 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t237.json) binds this
page, the capture, the exact body and an independent instruction-level review.
`python tools/check_t237.py --record` reproduces the byte, decode, call and page checks; a
structural PASS is not a semantic acceptance. All twelve pages share one boundary gate run at
the batch boundary.

## Limits
No page in this family counts a GPU candidate as accepted semantics; every claim above is
static instruction-level evidence, and no runtime observation supports any statement here.
