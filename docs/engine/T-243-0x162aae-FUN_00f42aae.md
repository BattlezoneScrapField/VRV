# FUN_00f42aae (0x162aae)

- Ticket: T-243
- RVA: `0x162aae` / VA: `0xf42aae` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 368 bytes, decoded 368 bytes, 91 instructions
- Body SHA256: `6068c4300e26386f668e152fd8f6a5073956b76ad67c9e2263d2573496b0a4c2`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-243-0x162aae.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x162aae.txt`

<!-- procedure-contracts: 0x162aae -->

## Observed static contract
- Branches: calls_direct:5, calls_indirect:0, jumps_conditional:5, jumps_direct:0, returns:1
- Direct callees observed: 0xa61c3 (FUN_00e861c3), 0xabb1 (FUN_00deabb1), 0x1d60a9 (FUN_00fb60a9), 0x131981 (FUN_00f11981), 0x72e4c (__security_check_cookie)
- Direct callers observed (0 total, sample): none observed
- Mnemonic profile (top): mov:21, movss:11, push:6, movaps:6, call:5, pop:5, xor:4, movups:4, mulss:4, addss:3, lea:3, subss:3
- SSE/FPU mnemonics observed: addss, comiss, movss, mulss, subss
- Stack/frame memory operands: 30
- Image immediates referenced (sample): 0x123c034, 0xf42c00, 0xe861c3, 0xf42bfc, 0xdeabb1, 0xf42bdb, 0xf42b7b, 0xf42bfc

## Supported behavioral claims
This body a 91-instruction 16-byte-aligned SSE routine. It calls 0xe861c3, compares [esp+0x10] to eax, calls resolver 0xdeabb1, compares eax to [esp+0x10], tests edi and reaches 0xa61c3, 0x1d60a9 and 0x131981, with 11 movss, returning ret 4. The scout census records 91 decoded instructions and the call edges.

These claims are static instruction-level observations over the full decoded body, retained
disassembly and scout census. Absolute data references are reported as image-base-relative
addresses; no quoted message or decoded parameter-name text is claimed unless the text itself
is present in the retained evidence. No claim is made about runtime behavior. The shared
helpers named above are identified only by their call edges; their own semantics are not
claimed here.

The twelve bodies form one directly evidenced SSE dispatcher/scope-framed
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

## Disassembly excerpt (first 32 instructions of 91)
```asm
00f42aae push ebp
00f42aaf mov ebp esp
00f42ab1 and esp 0xfffffff0
00f42ab4 sub esp 0x878
00f42aba mov eax dword ptr [0x123c034]
00f42abf xor eax esp
00f42ac1 mov dword ptr [esp + 0x874] eax
00f42ac8 mov eax dword ptr [ebp + 8]
00f42acb push esi
00f42acc mov esi ecx
00f42ace mov dword ptr [esp + 0x10] eax
00f42ad2 push edi
00f42ad3 movss xmm0 dword ptr [esi + 0x800]
00f42adb addss xmm0 dword ptr [eax]
00f42adf mov ecx dword ptr [esi + 0x478]
00f42ae5 movss dword ptr [esi + 0x800] xmm0
00f42aed comiss xmm0 dword ptr [ecx + 0x2754]
00f42af4 jb 0xf42c00
00f42afa movups xmm0 xmmword ptr [esi + 0x50]
00f42afe lea eax [esp + 0x10]
00f42b02 push dword ptr [ecx + 0x1a0c]
00f42b08 movaps xmmword ptr [esp + 0x34] xmm0
00f42b0d lea edx [esp + 0x7c]
00f42b11 movups xmm0 xmmword ptr [esi + 0x60]
00f42b15 xor edi edi
00f42b17 movaps xmmword ptr [esp + 0x44] xmm0
00f42b1c movups xmm0 xmmword ptr [esi + 0x70]
00f42b20 movaps xmmword ptr [esp + 0x54] xmm0
00f42b25 movups xmm0 xmmword ptr [esi + 0x80]
00f42b2c movaps xmmword ptr [esp + 0x24] xmm0
00f42b31 movaps xmmword ptr [esp + 0x64] xmm0
00f42b36 movss xmm0 dword ptr [ecx + 0x2750]
```

## Acceptance
The per-RVA result in [T-243 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t243.json) binds this
page, the capture, the exact body and an independent instruction-level review.
`python tools/check_t243.py --record` reproduces the byte, decode, call and page checks; a
structural PASS is not a semantic acceptance. All twelve pages share one boundary gate run at
the batch boundary.

## Limits
No page in this family counts a GPU candidate as accepted semantics; every claim above is
static instruction-level evidence, and no runtime observation supports any statement here.
