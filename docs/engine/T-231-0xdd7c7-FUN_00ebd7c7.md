# FUN_00ebd7c7 (0xdd7c7)

- Ticket: T-231
- RVA: `0xdd7c7` / VA: `0xebd7c7` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 669 bytes, decoded 669 bytes, 164 instructions
- Body SHA256: `bc92c63828436d523b94ba59be7bf662e55bed22caac108e9e542379306304c6`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-231-0xdd7c7.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xdd7c7.txt`

<!-- procedure-contracts: 0xdd7c7 -->

## Observed static contract
- Branches: calls_direct:8, calls_indirect:0, jumps_conditional:8, jumps_direct:4, returns:1
- Direct callees observed: 0x156c88 (FUN_00f36c88), 0xabb1 (FUN_00deabb1), 0xe5634 (FUN_00ec5634), 0x156c88 (FUN_00f36c88), 0xabb1 (FUN_00deabb1), 0xabb1 (FUN_00deabb1), 0x141cfc (FUN_00f21cfc), 0xabb1 (FUN_00deabb1)
- Direct callers observed (0 total, sample): none observed
- Mnemonic profile (top): mov:28, movss:25, mulss:20, push:12, and:11, movaps:9, call:8, subss:8, je:5, addss:5, cmp:4, jmp:4
- SSE/FPU mnemonics observed: addss, comiss, movss, mulss, subss
- Stack/frame memory operands: 25
- Image immediates referenced (sample): 0xf36c88, 0xebd84b, 0xebd84b, 0x11fd600, 0xebd808, 0xebda5e, 0xdeabb1, 0xec5634

## Supported behavioral claims
This body a 164-instruction 8-byte-aligned SSE routine. It calls 0xf36c88, tests ecx and compares it to [edi+0x14], compares [edi+0x17c] to the global 0x11fd600 with comiss, and calls the resolver 0xdeabb1 and 0xe5634. The scout census records 164 decoded instructions, 25 movss and 20 mulss.

These claims are static instruction-level observations over the full decoded body, retained
disassembly and scout census. Absolute data references are reported as image-base-relative
addresses; no quoted message or decoded parameter-name text is claimed unless the text itself
is present in the retained evidence. No claim is made about runtime behavior. The shared
helpers named above are identified only by their call edges; their own semantics are not
claimed here.

The twelve bodies form one directly evidenced SSE resolver/vtable family of
BZCC 2.0.185. Several bodies call the shared resolver 0xdeabb1 and load float
fields from resolved objects; others are vtable dispatchers or float helpers
(0xdeee3 squares a float from [edx]). All groupings rest on observed call
edges, operands and mnemonics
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

## Disassembly excerpt (first 32 instructions of 164)
```asm
00ebd7c7 push ebp
00ebd7c8 mov ebp esp
00ebd7ca and esp 0xfffffff8
00ebd7cd sub esp 0x20
00ebd7d0 push esi
00ebd7d1 push edi
00ebd7d2 mov edi ecx
00ebd7d4 mov ecx dword ptr [edi + 0xb4]
00ebd7da mov ecx dword ptr [ecx + 0x574]
00ebd7e0 call 0xf36c88
00ebd7e5 mov ecx eax
00ebd7e7 test ecx ecx
00ebd7e9 je 0xebd84b
00ebd7eb cmp ecx dword ptr [edi + 0x14]
00ebd7ee je 0xebd84b
00ebd7f0 movss xmm0 dword ptr [edi + 0x17c]
00ebd7f8 comiss xmm0 dword ptr [0x11fd600]
00ebd7ff jbe 0xebd808
00ebd801 mov al 1
00ebd803 jmp 0xebda5e
00ebd808 and dword ptr [esp + 0x1c] 0
00ebd80d and dword ptr [esp + 0x20] 0
00ebd812 and dword ptr [esp + 0x24] 0
00ebd817 and dword ptr [esp + 0x10] 0
00ebd81c and dword ptr [esp + 0x14] 0
00ebd821 and dword ptr [esp + 0x18] 0
00ebd826 push ecx
00ebd827 mov ecx dword ptr [edi + 0x14]
00ebd82a push 0
00ebd82c call 0xdeabb1
00ebd831 add eax 0x30
00ebd834 push eax
```

## Acceptance
The per-RVA result in [T-231 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t231.json) binds this
page, the capture, the exact body and an independent instruction-level review.
`python tools/check_t231.py --record` reproduces the byte, decode, call and page checks; a
structural PASS is not a semantic acceptance. All twelve pages share one boundary gate run at
the batch boundary.

## Limits
No page in this family counts a GPU candidate as accepted semantics; every claim above is
static instruction-level evidence, and no runtime observation supports any statement here.
