# FUN_00dedb46 (0xdb46)

- Ticket: T-248
- RVA: `0xdb46` / VA: `0xdedb46` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 21 bytes, decoded 21 bytes, 10 instructions
- Body SHA256: `6dd07ab64875913f8b30ba0fa34d643d7cb803e93a32c4ac4b074990b48de533`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-248-0xdb46.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xdb46.txt`

<!-- procedure-contracts: 0xdb46 -->

## Observed static contract
- Branches: calls_direct:2, calls_indirect:0, jumps_conditional:0, jumps_direct:0, returns:1
- Direct callees observed: 0xdd4d (FUN_00dedd4d), 0xb26e (FUN_00deb26e)
- Direct callers observed (0 total, sample): none observed
- Mnemonic profile (top): push:3, pop:3, call:2, mov:1, ret:1
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 0
- Image immediates referenced (sample): 0xdedd4d, 0xdeb26e

## Supported behavioral claims
This body a 10-instruction routine. It calls 0xdd4d and 0xb26e, then returns after restoring esi. The scout census records 10 decoded instructions and the two call edges.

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

## Disassembly excerpt (first 32 instructions of 10)
```asm
00dedb46 push esi
00dedb47 mov esi ecx
00dedb49 call 0xdedd4d
00dedb4e push 0x10
00dedb50 push dword ptr [esi]
00dedb52 call 0xdeb26e
00dedb57 pop ecx
00dedb58 pop ecx
00dedb59 pop esi
00dedb5a ret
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
