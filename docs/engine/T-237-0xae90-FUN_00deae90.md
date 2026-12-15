# FUN_00deae90 (0xae90)

- Ticket: T-237
- RVA: `0xae90` / VA: `0xdeae90` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 11 bytes, decoded 11 bytes, 2 instructions
- Body SHA256: `441d4c8c9af7e36b5a89abd3c184a50730a4127a873c2cd864a66b291ca04444`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-237-0xae90.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xae90.txt`

<!-- procedure-contracts: 0xae90 -->

## Observed static contract
- Branches: calls_direct:0, calls_indirect:1, jumps_conditional:0, jumps_direct:0, returns:0
- Direct callees observed: none
- Direct callers observed (76 total, sample): 0xadf2 (FUN_00deadcf), 0xb009 (FUN_00deaf4b), 0xb50d (FUN_00deb4bb), 0xb5ff (FUN_00deb522), 0xc95c (FUN_00dec868), 0xd0ea (FUN_00decfcc)
- Mnemonic profile (top): push:1, call:1
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 0
- Image immediates referenced (sample): 0x1185cfc, 0x1133360

## Supported behavioral claims
This body a 2-instruction overflow stub with 76 callers. It pushes the data VA 0x1185cfc and calls through the indirect slot [0x1133360]. The scout census records 2 decoded instructions and the one call site.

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

## Disassembly excerpt (first 32 instructions of 2)
```asm
00deae90 push 0x1185cfc
00deae95 call dword ptr [0x1133360]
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
