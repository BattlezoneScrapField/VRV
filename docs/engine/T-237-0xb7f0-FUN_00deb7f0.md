# FUN_00deb7f0 (0xb7f0)

- Ticket: T-237
- RVA: `0xb7f0` / VA: `0xdeb7f0` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 36 bytes, decoded 36 bytes, 16 instructions
- Body SHA256: `2aafeb1f7f730b38e623bb3c9a2b807b264a3151eae87781b68a8e9c62b3866e`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-237-0xb7f0.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xb7f0.txt`

<!-- procedure-contracts: 0xb7f0 -->

## Observed static contract
- Branches: calls_direct:1, calls_indirect:0, jumps_conditional:1, jumps_direct:1, returns:1
- Direct callees observed: 0xb0d9 (_Allocate<8,std::_Default_allocate_traits,0>)
- Direct callers observed (18 total, sample): 0x3c58 (unnamed), 0x67d4 (unnamed), 0x6f2d (unnamed), 0xb48d (FUN_00deb467), 0xb9e2 (FUN_00deb9d9), 0xdd1f (FUN_00dedcf9)
- Mnemonic profile (top): mov:7, push:2, pop:2, call:1, test:1, jne:1, jmp:1, ret:1
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 2
- Image immediates referenced (sample): 0xdeb0d9, 0xdeb808, 0xdeb80b

## Supported behavioral claims
This body a 16-instruction constructor with 18 callers. It allocates 0x10 bytes via 0xdeb0d9, tests [ebp+8] and stores two dwords from the arguments (or the allocation address) into [eax]/[eax+4], returning ret 8. The scout census records 16 decoded instructions and the one call edge.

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

## Disassembly excerpt (first 32 instructions of 16)
```asm
00deb7f0 push ebp
00deb7f1 mov ebp esp
00deb7f3 push 0x10
00deb7f5 call 0xdeb0d9
00deb7fa pop ecx
00deb7fb mov ecx dword ptr [ebp + 8]
00deb7fe test ecx ecx
00deb800 jne 0xdeb808
00deb802 mov ecx eax
00deb804 mov edx eax
00deb806 jmp 0xdeb80b
00deb808 mov edx dword ptr [ebp + 0xc]
00deb80b mov dword ptr [eax] ecx
00deb80d mov dword ptr [eax + 4] edx
00deb810 pop ebp
00deb811 ret 8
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
