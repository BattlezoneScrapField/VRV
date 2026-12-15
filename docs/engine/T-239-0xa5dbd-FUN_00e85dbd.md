# FUN_00e85dbd (0xa5dbd)

- Ticket: T-239
- RVA: `0xa5dbd` / VA: `0xe85dbd` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 716 bytes, decoded 716 bytes, 185 instructions
- Body SHA256: `b2f02e67cd2499e537af4fa0ce8e845796be9504ddb83d0605fc364391eb3674`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-239-0xa5dbd.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xa5dbd.txt`

<!-- procedure-contracts: 0xa5dbd -->

## Observed static contract
- Branches: calls_direct:12, calls_indirect:5, jumps_conditional:20, jumps_direct:4, returns:1
- Direct callees observed: 0x156c88 (FUN_00f36c88), 0xabb1 (FUN_00deabb1), 0xa62c0 (FUN_00e862c0), 0xa637d (FUN_00e8637d), 0xb37d (FUN_00deb37d), 0xa637d (FUN_00e8637d), 0x141d23 (FUN_00f21d23), 0x2b7d70 (FUN_01097d70)
- Direct callers observed (17 total, sample): 0xa8f82 (FUN_00e88e22), 0xa9900 (FUN_00e8975d), 0xa9d42 (unnamed), 0xabb84 (unnamed), 0xc11d2 (FUN_00ea117c), 0xc467e (FUN_00ea4547)
- Mnemonic profile (top): mov:41, movss:24, call:17, test:12, push:11, je:10, lea:9, pop:8, cmp:7, jne:5, and:4, xor:4
- SSE/FPU mnemonics observed: addss, comiss, movsd, movss, mulss
- Stack/frame memory operands: 52
- Image immediates referenced (sample): 0x123c034, 0xe86073, 0xe85e1d, 0x11337d8, 0xe85f0b, 0xf36c88, 0xe85e88, 0xe85eaa

## Supported behavioral claims
This body a 185-instruction 16-byte-aligned routine with 17 callers. It tests edi, stores xmm0 locals, calls through [0x11337d8], and reaches 0x156c88, 0xdeabb1, 0xa62c0, 0xa637d and 0xb37d with 17 calls and a movsd/movss profile. The scout census records 185 decoded instructions and the call edges.

These claims are static instruction-level observations over the full decoded body, retained
disassembly and scout census. Absolute data references are reported as image-base-relative
addresses; no quoted message or decoded parameter-name text is claimed unless the text itself
is present in the retained evidence. No claim is made about runtime behavior. The shared
helpers named above are identified only by their call edges; their own semantics are not
claimed here.

The twelve bodies form one directly evidenced SSE object-state evaluator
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

## Disassembly excerpt (first 32 instructions of 185)
```asm
00e85dbd push ebp
00e85dbe mov ebp esp
00e85dc0 and esp 0xfffffff0
00e85dc3 sub esp 0x8b8
00e85dc9 mov eax dword ptr [0x123c034]
00e85dce xor eax esp
00e85dd0 mov dword ptr [esp + 0x8b4] eax
00e85dd7 push esi
00e85dd8 push edi
00e85dd9 mov edi edx
00e85ddb mov esi ecx
00e85ddd mov dword ptr [esp + 0x20] edi
00e85de1 test edi edi
00e85de3 je 0xe86073
00e85de9 xorps xmm0 xmm0
00e85dec comiss xmm2 xmm0
00e85def movss dword ptr [esp + 0x1c] xmm0
00e85df5 jb 0xe85e1d
00e85df7 xorps xmm0 xmm0
00e85dfa cvtss2sd xmm0 xmm2
00e85dfe push ecx
00e85dff push ecx
00e85e00 movsd qword ptr [esp] xmm0
00e85e05 call dword ptr [0x11337d8]
00e85e0b fstp dword ptr [esp + 0x20]
00e85e0f movss xmm0 dword ptr [esp + 0x20]
00e85e15 pop ecx
00e85e16 pop ecx
00e85e17 movss dword ptr [esp + 0x1c] xmm0
00e85e1d mov eax dword ptr [edi + 0x4a0]
00e85e23 xor edi edi
00e85e25 cmp dword ptr [eax + 0x20] 0x4d4f5254
```

## Acceptance
The per-RVA result in [T-239 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t239.json) binds this
page, the capture, the exact body and an independent instruction-level review.
`python tools/check_t239.py --record` reproduces the byte, decode, call and page checks; a
structural PASS is not a semantic acceptance. All twelve pages share one boundary gate run at
the batch boundary.

## Limits
No page in this family counts a GPU candidate as accepted semantics; every claim above is
static instruction-level evidence, and no runtime observation supports any statement here.
