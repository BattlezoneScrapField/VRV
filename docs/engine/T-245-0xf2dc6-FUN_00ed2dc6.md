# FUN_00ed2dc6 (0xf2dc6)

- Ticket: T-245
- RVA: `0xf2dc6` / VA: `0xed2dc6` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 91 bytes, decoded 91 bytes, 40 instructions
- Body SHA256: `bdebd8e929e8ad2f6e018e8aa7563a0bcf4c3c41cbb06c4ace77b832d8feed5c`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-245-0xf2dc6.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xf2dc6.txt`

<!-- procedure-contracts: 0xf2dc6 -->

## Observed static contract
- Branches: calls_direct:4, calls_indirect:1, jumps_conditional:3, jumps_direct:0, returns:1
- Direct callees observed: 0xf224f (FUN_00ed224f), 0xf4cb4 (FUN_00ed4cb4), 0x72e8d (FUN_00e52e8d), 0xf561a (FUN_00ed561a)
- Direct callers observed (1 total, sample): 0xf22a4 (FUN_00ed227e)
- Mnemonic profile (top): push:8, mov:7, call:5, stosd:5, pop:4, test:3, je:3, and:2, xor:1, leave:1, ret:1
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 0
- Image immediates referenced (sample): 0xed224f, 0xed2ded, 0xed2ded, 0xed2e08, 0xed4cb4, 0xe52e8d, 0xed561a

## Supported behavioral claims
This body a 40-instruction routine with one caller. It calls 0xf224f, releases a pointer in [0x126ac68] through a vtable slot, calls 0xf4cb4 and 0xe52e8d on [0x126ac6c], zeroes globals, writes five dwords and calls 0xf561a, returning al=1. The scout census records 40 decoded instructions and the five call edges.

These claims are static instruction-level observations over the full decoded body, retained
disassembly and scout census. Absolute data references are reported as image-base-relative
addresses; no quoted message or decoded parameter-name text is claimed unless the text itself
is present in the retained evidence. No claim is made about runtime behavior. The shared
helpers named above are identified only by their call edges; their own semantics are not
claimed here.

The twelve bodies form one directly evidenced global registry/state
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

## Disassembly excerpt (first 32 instructions of 40)
```asm
00ed2dc6 push ebp
00ed2dc7 mov ebp esp
00ed2dc9 push ecx
00ed2dca push ecx
00ed2dcb push esi
00ed2dcc push edi
00ed2dcd mov edi dword ptr [0x126ac68]
00ed2dd3 call 0xed224f
00ed2dd8 test edi edi
00ed2dda je 0xed2ded
00ed2ddc mov ecx dword ptr [edi + 4]
00ed2ddf test ecx ecx
00ed2de1 je 0xed2ded
00ed2de3 mov eax dword ptr [ecx]
00ed2de5 push ecx
00ed2de6 call dword ptr [eax + 8]
00ed2de9 and dword ptr [edi + 4] 0
00ed2ded mov esi dword ptr [0x126ac6c]
00ed2df3 test esi esi
00ed2df5 je 0xed2e08
00ed2df7 mov ecx esi
00ed2df9 call 0xed4cb4
00ed2dfe push 4
00ed2e00 push esi
00ed2e01 call 0xe52e8d
00ed2e06 pop ecx
00ed2e07 pop ecx
00ed2e08 and dword ptr [0x126ac6c] 0
00ed2e0f xor eax eax
00ed2e11 stosd dword ptr es:[edi] eax
00ed2e12 stosd dword ptr es:[edi] eax
00ed2e13 stosd dword ptr es:[edi] eax
```

## Acceptance
The per-RVA result in [T-245 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t245.json) binds this
page, the capture, the exact body and an independent instruction-level review.
`python tools/check_t245.py --record` reproduces the byte, decode, call and page checks; a
structural PASS is not a semantic acceptance. All twelve pages share one boundary gate run at
the batch boundary.

## Limits
No page in this family counts a GPU candidate as accepted semantics; every claim above is
static instruction-level evidence, and no runtime observation supports any statement here.
