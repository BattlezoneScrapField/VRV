# FUN_00decf95 (0xcf95)

- Ticket: T-248
- RVA: `0xcf95` / VA: `0xdecf95` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 55 bytes, decoded 55 bytes, 23 instructions
- Body SHA256: `c3290e598733d66cdd81567ab7f385f8b8c727af53ed562ee001e24763450c32`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-248-0xcf95.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xcf95.txt`

<!-- procedure-contracts: 0xcf95 -->

## Observed static contract
- Branches: calls_direct:2, calls_indirect:0, jumps_conditional:1, jumps_direct:0, returns:1
- Direct callees observed: 0xb26e (FUN_00deb26e), 0x32c88b (FUN_0110c88b)
- Direct callers observed (2 total, sample): 0xaa546 (FUN_00e8a524), 0xaa638 (FUN_00e8a5bc)
- Mnemonic profile (top): mov:8, push:4, pop:3, call:2, test:1, je:1, sub:1, and:1, xor:1, ret:1
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 0
- Image immediates referenced (sample): 0xdecfbb, 0xdeb26e, 0x110c88b

## Supported behavioral claims
This body a 23-instruction routine with two callers. It reads [esi+4], tests ecx, calls 0xb26e and 0x32c88b, and returns ret 4 after restoring esi. The scout census records 23 decoded instructions and the call edges.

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

## Disassembly excerpt (first 32 instructions of 23)
```asm
00decf95 push esi
00decf96 mov esi ecx
00decf98 mov ecx dword ptr [esi + 4]
00decf9b test ecx ecx
00decf9d je 0xdecfbb
00decf9f mov eax dword ptr [esi + 0xc]
00decfa2 sub eax ecx
00decfa4 and eax 0xfffffff8
00decfa7 push eax
00decfa8 push ecx
00decfa9 call 0xdeb26e
00decfae xor eax eax
00decfb0 mov dword ptr [esi + 4] eax
00decfb3 pop ecx
00decfb4 mov dword ptr [esi + 8] eax
00decfb7 pop ecx
00decfb8 mov dword ptr [esi + 0xc] eax
00decfbb push esi
00decfbc mov ecx 0x1497fe8
00decfc1 call 0x110c88b
00decfc6 mov eax esi
00decfc8 pop esi
00decfc9 ret 4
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
