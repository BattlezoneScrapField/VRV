# FUN_00decbd8 (0xcbd8)

- Ticket: T-237
- RVA: `0xcbd8` / VA: `0xdecbd8` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 26 bytes, decoded 26 bytes, 10 instructions
- Body SHA256: `fe12ff8d4d1fcd97dc3fcc9f3be1c252a86975723750ed906179902ff68fcf2d`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-237-0xcbd8.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xcbd8.txt`

<!-- procedure-contracts: 0xcbd8 -->

## Observed static contract
- Branches: calls_direct:1, calls_indirect:0, jumps_conditional:0, jumps_direct:0, returns:1
- Direct callees observed: 0xcb8c (FUN_00decb8c)
- Direct callers observed (9 total, sample): 0xf021 (FUN_00def00a), 0x12371 (FUN_00df235e), 0x17221 (FUN_00df7195), 0x1de25 (FUN_00dfde13), 0x20b2b (FUN_00e00b14), 0x3de4e (FUN_00e1de37)
- Mnemonic profile (top): mov:4, push:3, call:1, pop:1, ret:1
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 3
- Image immediates referenced (sample): 0xdecb8c

## Supported behavioral claims
This body a 10-instruction constructor with nine callers. It calls 0xdecb8c with two arguments and stores a double-indirect value from [ebp+0x10] into [eax+8], returning ret 0xc. The scout census records 10 decoded instructions and the one call edge.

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

## Disassembly excerpt (first 32 instructions of 10)
```asm
00decbd8 push ebp
00decbd9 mov ebp esp
00decbdb push dword ptr [ebp + 0xc]
00decbde push dword ptr [ebp + 8]
00decbe1 call 0xdecb8c
00decbe6 mov ecx dword ptr [ebp + 0x10]
00decbe9 mov ecx dword ptr [ecx]
00decbeb mov dword ptr [eax + 8] ecx
00decbee pop ebp
00decbef ret 0xc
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
