# FUN_00ec48fa (0xe48fa)

- Ticket: T-215
- RVA: `0xe48fa` / VA: `0xec48fa` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 802 bytes, decoded 802 bytes, 202 instructions
- Body SHA256: `33ad23bdf640dbf97c87f62136dee355cd0eda649fdcf2b858a656ccd7b8ad1e`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-215-0xe48fa.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xe48fa.txt`

<!-- procedure-contracts: 0xe48fa -->

## Observed static contract
- Branches: calls_direct:6, calls_indirect:5, jumps_conditional:5, jumps_direct:1, returns:1
- Direct callees observed: 0xabb1 (FUN_00deabb1), 0xabb1 (FUN_00deabb1), 0xabb1 (FUN_00deabb1), 0xabb1 (FUN_00deabb1), 0xabb1 (FUN_00deabb1), 0x22218c (FUN_0100218c)
- Direct callers observed (1 total, sample): 0xe54ed (FUN_00ec5476)
- Mnemonic profile (top): movss:46, mulss:24, mov:19, push:16, addss:14, pop:14, call:11, subss:8, movsd:7, and:5, fstp:5, comiss:5
- SSE/FPU mnemonics observed: addsd, addss, comiss, cvtps2pd, divss, minss, movsd, movss, mulss, subss
- Stack/frame memory operands: 45
- Image immediates referenced (sample): 0xdeabb1, 0x11337dc, 0xec4c06, 0x11337dc, 0x11fd330, 0xec4c06, 0x11337d8, 0xec4c06

## Supported behavioral claims
This body a 202-instruction 8-byte-aligned routine with 46 movss, 24 mulss and 14 addss operations. It calls the shared resolver 0xdeabb1 five times and 0x100218c. The scout census records 202 decoded instructions, the SSE-heavy profile and the six call sites; no message text is quoted.

These claims are static instruction-level observations over the full decoded body, retained
disassembly and scout census. Absolute data references are reported as image-base-relative
addresses; no quoted message or decoded parameter-name text is claimed unless the text itself
is present in the retained evidence. No claim is made about runtime behavior. The shared
helpers named above are identified only by their call edges; their own semantics are not
claimed here.

The twelve bodies form one directly evidenced 3D-object state/appearance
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

## Disassembly excerpt (first 32 instructions of 202)
```asm
00ec48fa push ebx
00ec48fb mov ebx esp
00ec48fd push ecx
00ec48fe push ecx
00ec48ff and esp 0xfffffff8
00ec4902 add esp 4
00ec4905 push ebp
00ec4906 mov ebp dword ptr [ebx + 4]
00ec4909 mov dword ptr [esp + 4] ebp
00ec490d mov ebp esp
00ec490f sub esp 0x28
00ec4912 push esi
00ec4913 push edi
00ec4914 mov esi edx
00ec4916 movss dword ptr [ebp - 0x18] xmm3
00ec491b mov edi ecx
00ec491d mov dword ptr [ebp - 0xc] esi
00ec4920 mov ecx dword ptr [ebx + 8]
00ec4923 call 0xdeabb1
00ec4928 movss xmm0 dword ptr [esi + 0x50]
00ec492d movss xmm5 dword ptr [esi + 0x54]
00ec4932 movss xmm4 dword ptr [esi + 0x64]
00ec4937 movss xmm3 dword ptr [eax + 0x30]
00ec493c subss xmm3 dword ptr [esi + 0x80]
00ec4944 movss xmm1 dword ptr [eax + 0x34]
00ec4949 subss xmm1 dword ptr [esi + 0x84]
00ec4951 movss xmm2 dword ptr [eax + 0x38]
00ec4956 subss xmm2 dword ptr [esi + 0x88]
00ec495e mulss xmm0 xmm3
00ec4962 push ecx
00ec4963 mulss xmm5 xmm1
00ec4967 push ecx
```

## Acceptance
The per-RVA result in [T-215 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t215.json) binds this
page, the capture, the exact body and an independent instruction-level review.
`python tools/check_t215.py --record` reproduces the byte, decode, call and page checks; a
structural PASS is not a semantic acceptance. All twelve pages share one boundary gate run at
the batch boundary.

## Limits
No page in this family counts a GPU candidate as accepted semantics; every claim above is
static instruction-level evidence, and no runtime observation supports any statement here.
