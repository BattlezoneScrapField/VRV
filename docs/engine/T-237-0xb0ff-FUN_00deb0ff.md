# FUN_00deb0ff (0xb0ff)

- Ticket: T-237
- RVA: `0xb0ff` / VA: `0xdeb0ff` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 31 bytes, decoded 31 bytes, 12 instructions
- Body SHA256: `ff1ff65aa222684211ac8790469cf7aeceab236054cd726fdbbe30b422196f69`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-237-0xb0ff.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xb0ff.txt`

<!-- procedure-contracts: 0xb0ff -->

## Observed static contract
- Branches: calls_direct:1, calls_indirect:0, jumps_conditional:0, jumps_direct:0, returns:1
- Direct callees observed: 0xb0d9 (_Allocate<8,std::_Default_allocate_traits,0>)
- Direct callers observed (6 total, sample): 0xb14e (FUN_00deb11e), 0x18b36 (FUN_00df8af5), 0x18bf4 (FUN_00df8bba), 0x27487 (FUN_00e07449), 0x39543 (FUN_00e194f2), 0x7205c (FUN_00e51fb0)
- Mnemonic profile (top): push:2, mov:2, pop:2, or:1, cmp:1, lea:1, cmova:1, call:1, ret:1
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 1
- Image immediates referenced (sample): 0xdeb0d9

## Supported behavioral claims
This body a 12-instruction routine with six callers. It doubles [ebp+8] with overflow clamp against 0x7fffffff, calls 0xdeb0d9 and returns ret 4. The scout census records 12 decoded instructions and the one call edge.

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

## Disassembly excerpt (first 32 instructions of 12)
```asm
00deb0ff push ebp
00deb100 mov ebp esp
00deb102 mov eax dword ptr [ebp + 8]
00deb105 or edx 0xffffffff
00deb108 cmp eax 0x7fffffff
00deb10d lea ecx [eax + eax]
00deb110 cmova ecx edx
00deb113 push ecx
00deb114 call 0xdeb0d9
00deb119 pop ecx
00deb11a pop ebp
00deb11b ret 4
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
