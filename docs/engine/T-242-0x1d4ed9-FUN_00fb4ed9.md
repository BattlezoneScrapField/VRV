# FUN_00fb4ed9 (0x1d4ed9)

- Ticket: T-242
- RVA: `0x1d4ed9` / VA: `0xfb4ed9` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 179 bytes, decoded 179 bytes, 41 instructions
- Body SHA256: `4c6041a5055c29c241ad6d3e08b3f1040aa47fcc9db5ff757d356d280e9b1831`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-242-0x1d4ed9.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1d4ed9.txt`

<!-- procedure-contracts: 0x1d4ed9 -->

## Observed static contract
- Branches: calls_direct:8, calls_indirect:0, jumps_conditional:4, jumps_direct:1, returns:1
- Direct callees observed: 0x739f5 (__EH_prolog3), 0x126f9 (FUN_00df26f9), 0x1d0d17 (FUN_00fb0d17), 0x1de95e (FUN_00fbe95e), 0x1beaa3 (FUN_00f9eaa3), 0x1dbf50 (FUN_00fbbf50), 0x126df (FUN_00df26df), 0x739be (__EH_epilog3)
- Direct callers observed (1 total, sample): 0x11a2dd (unnamed)
- Mnemonic profile (top): mov:19, call:8, cmp:4, push:3, je:2, jne:1, jl:1, and:1, jmp:1, ret:1
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 3
- Image immediates referenced (sample): 0x1124834, 0xe539f5, 0xfb4f79, 0xfb4f79, 0xfb4f79, 0x123da00, 0xfb4f79, 0xdf26f9

## Supported behavioral claims
This body a 41-instruction scope-framed routine with one caller. It allocates 8 bytes via 0xe539f5 with scope-table VA 0x1124834, compares globals [0x129aa0e], [0x129aa10] and [0x12a229a] to zero, calls 0x126f9 and other helpers, and closes with 0xe539be and ret. The scout census records 41 decoded instructions and the call edges.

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

## Disassembly excerpt (first 32 instructions of 41)
```asm
00fb4ed9 push 8
00fb4edb mov eax 0x1124834
00fb4ee0 call 0xe539f5
00fb4ee5 cmp byte ptr [0x129aa0e] 0
00fb4eec mov byte ptr [0x126c8c2] 0
00fb4ef3 je 0xfb4f79
00fb4ef9 cmp byte ptr [0x129aa10] 0
00fb4f00 jne 0xfb4f79
00fb4f02 cmp byte ptr [0x12a229a] 0
00fb4f09 je 0xfb4f79
00fb4f0b cmp dword ptr [0x123da00] 0
00fb4f12 jl 0xfb4f79
00fb4f14 mov edi 0x160daa0
00fb4f19 mov ecx edi
00fb4f1b mov dword ptr [ebp - 0x10] edi
00fb4f1e call 0xdf26f9
00fb4f23 mov byte ptr [ebp - 0x14] 1
00fb4f27 and dword ptr [ebp - 4] 0
00fb4f2b mov eax dword ptr [0x12a8e18]
00fb4f30 mov byte ptr [eax + 0xd2] 1
00fb4f37 mov eax dword ptr [0x12a8e18]
00fb4f3c mov esi dword ptr [eax + 0x78]
00fb4f3f mov ecx esi
00fb4f41 mov dword ptr [0x129aa20] esi
00fb4f47 call 0xfb0d17
00fb4f4c call 0xfbe95e
00fb4f51 call 0xf9eaa3
00fb4f56 mov eax dword ptr [0x12a8e18]
00fb4f5b mov ecx dword ptr [0x12a1a50]
00fb4f61 push 0
00fb4f63 push esi
00fb4f64 mov byte ptr [eax + 0xd2] 1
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
