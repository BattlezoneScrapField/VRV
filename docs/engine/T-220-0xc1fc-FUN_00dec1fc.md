# FUN_00dec1fc (0xc1fc)

- Ticket: T-220
- RVA: `0xc1fc` / VA: `0xdec1fc` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 192 bytes, decoded 192 bytes, 81 instructions
- Body SHA256: `b98662924dfc1f3ceece30fd79367e3494ecb1dd5833cc6409301617f71fff8a`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-220-0xc1fc.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xc1fc.txt`

<!-- procedure-contracts: 0xc1fc -->

## Observed static contract
- Branches: calls_direct:6, calls_indirect:0, jumps_conditional:6, jumps_direct:2, returns:1
- Direct callees observed: 0xc2bc (FUN_00dec2bc), 0xc1fc (FUN_00dec1fc), 0xc1fc (FUN_00dec1fc), 0xc528 (FUN_00dec528), 0xc58e (FUN_00dec58e), 0xc604 (FUN_00dec604)
- Direct callers observed (4 total, sample): 0xc261 (FUN_00dec1fc), 0xc272 (FUN_00dec1fc), 0xa298b (FUN_00e828d0), 0xaa768 (FUN_00e8a713)
- Mnemonic profile (top): mov:25, push:11, pop:10, cmp:6, call:6, sub:5, sar:4, and:3, jle:3, jmp:2, lea:1, add:1
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 11
- Image immediates referenced (sample): 0xdec2a5, 0xdec289, 0xdec2bc, 0xdec26c, 0xdec1fc, 0xdec27b, 0xdec1fc, 0xdec21f

## Supported behavioral claims
This body an 81-instruction 8-byte-aligned recursive routine. It compares eax to 0x20 and [ebp+8] to zero, calls 0xc2bc, recurses into itself twice at 0xdec1fc and reaches the in-family 0xc528 and 0xc58e. The scout census records 81 decoded instructions and the observed call edges.

These claims are static instruction-level observations over the full decoded body, retained
disassembly and scout census. Absolute data references are reported as image-base-relative
addresses; no quoted message or decoded parameter-name text is claimed unless the text itself
is present in the retained evidence. No claim is made about runtime behavior. The shared
helpers named above are identified only by their call edges; their own semantics are not
claimed here.

The nine bodies form one directly evidenced search/dispatch/SSE-helper
family of BZCC 2.0.185. 0xbee3 is a high-fan-in search body with 34 callers;
0xc1fc is a recursive dispatcher reaching 0xc528 and 0xc58e which both use
0xc6f7; 0xdc6d, 0xdd79 and 0xddab share the helper 0xde96/0xe038; and 0xf5c3
is a five-subss float helper. All groupings rest on observed call edges,
operands and mnemonics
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

## Disassembly excerpt (first 32 instructions of 81)
```asm
00dec1fc push ebp
00dec1fd mov ebp esp
00dec1ff and esp 0xfffffff8
00dec202 sub esp 0xc
00dec205 push ebx
00dec206 mov ebx dword ptr [ebp + 0xc]
00dec209 push esi
00dec20a mov esi edx
00dec20c push edi
00dec20d mov edi ecx
00dec20f mov eax esi
00dec211 sub eax edi
00dec213 sar eax 3
00dec216 cmp eax 0x20
00dec219 jle 0xdec2a5
00dec21f cmp dword ptr [ebp + 8] 0
00dec223 jle 0xdec289
00dec225 push ebx
00dec226 push esi
00dec227 mov edx edi
00dec229 lea ecx [esp + 0x18]
00dec22d call 0xdec2bc
00dec232 mov edx dword ptr [ebp + 8]
00dec235 mov eax edx
00dec237 sar eax 2
00dec23a pop ecx
00dec23b pop ecx
00dec23c sar edx 1
00dec23e mov ecx esi
00dec240 sub ecx dword ptr [esp + 0x14]
00dec244 add edx eax
00dec246 mov eax dword ptr [esp + 0x10]
```

## Acceptance
The per-RVA result in [T-220 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t220.json) binds this
page, the capture, the exact body and an independent instruction-level review.
`python tools/check_t220.py --record` reproduces the byte, decode, call and page checks; a
structural PASS is not a semantic acceptance. All nine pages share one boundary gate run at
the batch boundary.

## Limits
No page in this family counts a GPU candidate as accepted semantics; every claim above is
static instruction-level evidence, and no runtime observation supports any statement here.
