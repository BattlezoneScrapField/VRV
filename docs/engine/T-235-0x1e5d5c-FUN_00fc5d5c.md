# FUN_00fc5d5c (0x1e5d5c)

- Ticket: T-235
- RVA: `0x1e5d5c` / VA: `0xfc5d5c` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 71 bytes, decoded 71 bytes, 21 instructions
- Body SHA256: `1cf7f61c5a3e9e3288b2f1a4137b71998ca7ee2bdf55e410b4e15d735b62b0d3`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-235-0x1e5d5c.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1e5d5c.txt`

<!-- procedure-contracts: 0x1e5d5c -->

## Observed static contract
- Branches: calls_direct:5, calls_indirect:0, jumps_conditional:1, jumps_direct:0, returns:1
- Direct callees observed: 0x739f5 (__EH_prolog3), 0x72e5d (FUN_00e52e5d), 0x7458d (memset), 0x1e3631 (FUN_00fc3631), 0x739be (__EH_epilog3)
- Direct callers observed (1 total, sample): 0xfc674 (FUN_00edc636)
- Mnemonic profile (top): mov:6, push:5, call:5, cmp:1, jne:1, and:1, add:1, ret:1
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 2
- Image immediates referenced (sample): 0x1124d76, 0xe539f5, 0xfc5d9d, 0xe52e5d, 0xe5458d, 0xfc3631, 0xe539be

## Supported behavioral claims
This body a 21-instruction scope-framed routine with one caller. It allocates 4 bytes via 0xe539f5 with scope-table VA 0x1124d76, compares the global [0x12a21a0] to zero, calls 0xe52e5d, 0xe5458d and 0x1e3631, stores the result to [0x12a21a0] and closes with 0xe539be. The scout census records 21 decoded instructions and the five call edges.

These claims are static instruction-level observations over the full decoded body, retained
disassembly and scout census. Absolute data references are reported as image-base-relative
addresses; no quoted message or decoded parameter-name text is claimed unless the text itself
is present in the retained evidence. No claim is made about runtime behavior. The shared
helpers named above are identified only by their call edges; their own semantics are not
claimed here.

The twelve bodies form one directly evidenced scope-dispatcher/global-state
family of BZCC 2.0.185. Eight are scope-framed with distinct scope-table VAs;
0x1e9494 and 0x1eabf9 write overlapping global sets including [0x12a229c];
0x1e8d82 and 0x1e9119 are large call-heavy dispatchers. All groupings rest on
observed call edges, operands and mnemonics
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

## Disassembly excerpt (first 32 instructions of 21)
```asm
00fc5d5c push 4
00fc5d5e mov eax 0x1124d76
00fc5d63 call 0xe539f5
00fc5d68 cmp dword ptr [0x12a21a0] 0
00fc5d6f jne 0xfc5d9d
00fc5d71 mov edi 0x6e0
00fc5d76 push edi
00fc5d77 call 0xe52e5d
00fc5d7c mov esi eax
00fc5d7e mov dword ptr [ebp - 0x10] esi
00fc5d81 and dword ptr [ebp - 4] 0
00fc5d85 push edi
00fc5d86 push 0
00fc5d88 push esi
00fc5d89 call 0xe5458d
00fc5d8e add esp 0x10
00fc5d91 mov ecx esi
00fc5d93 call 0xfc3631
00fc5d98 mov dword ptr [0x12a21a0] eax
00fc5d9d call 0xe539be
00fc5da2 ret
```

## Acceptance
The per-RVA result in [T-235 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t235.json) binds this
page, the capture, the exact body and an independent instruction-level review.
`python tools/check_t235.py --record` reproduces the byte, decode, call and page checks; a
structural PASS is not a semantic acceptance. All twelve pages share one boundary gate run at
the batch boundary.

## Limits
No page in this family counts a GPU candidate as accepted semantics; every claim above is
static instruction-level evidence, and no runtime observation supports any statement here.
