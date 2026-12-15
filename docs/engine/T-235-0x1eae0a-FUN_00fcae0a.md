# FUN_00fcae0a (0x1eae0a)

- Ticket: T-235
- RVA: `0x1eae0a` / VA: `0xfcae0a` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 104 bytes, decoded 104 bytes, 35 instructions
- Body SHA256: `b78376ec71ebeddcde959268a638e962e788dcd37e674f9d46421362429cb70f`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-235-0x1eae0a.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1eae0a.txt`

<!-- procedure-contracts: 0x1eae0a -->

## Observed static contract
- Branches: calls_direct:7, calls_indirect:0, jumps_conditional:1, jumps_direct:0, returns:1
- Direct callees observed: 0x739f5 (__EH_prolog3), 0x1e95ff (FUN_00fc95ff), 0x72e5d (FUN_00e52e5d), 0x7458d (memset), 0x31baa8 (FUN_010fbaa8), 0x31b9b1 (FUN_010fb9b1), 0x739be (__EH_epilog3)
- Direct callers observed (3 total, sample): 0x1c34ca (FUN_00fa334f), 0x1c6dd9 (FUN_00fa6d3b), 0x1de7ab (FUN_00fbe763)
- Mnemonic profile (top): push:11, mov:9, call:7, add:2, cmp:1, je:1, pop:1, xor:1, or:1, ret:1
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 3
- Image immediates referenced (sample): 0x1125120, 0xe539f5, 0xfc95ff, 0xfcae6c, 0xe52e5d, 0xe5458d, 0x1193350, 0x10fbaa8

## Supported behavioral claims
This body a 35-instruction scope-framed routine with three callers. It allocates 4 bytes with scope-table VA 0x1125120, sets cl=1, calls 0x1e95ff, compares byte [edi] to zero, calls 0xe52e5d, 0xe5458d and 0x10fbaa8, and closes with 0xe539be. The scout census records 35 decoded instructions and the seven call edges.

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

## Disassembly excerpt (first 32 instructions of 35)
```asm
00fcae0a push 4
00fcae0c mov eax 0x1125120
00fcae11 call 0xe539f5
00fcae16 mov cl 1
00fcae18 call 0xfc95ff
00fcae1d mov edi eax
00fcae1f cmp byte ptr [edi] 0
00fcae22 je 0xfcae6c
00fcae24 push 0x38
00fcae26 call 0xe52e5d
00fcae2b mov esi eax
00fcae2d pop ecx
00fcae2e mov dword ptr [ebp - 0x10] esi
00fcae31 xor ebx ebx
00fcae33 push 0x38
00fcae35 push ebx
00fcae36 push esi
00fcae37 mov dword ptr [ebp - 4] ebx
00fcae3a call 0xe5458d
00fcae3f add esp 0xc
00fcae42 mov ecx esi
00fcae44 push dword ptr [0xb65ce60]
00fcae4a push 0x1193350
00fcae4f call 0x10fbaa8
00fcae54 or dword ptr [ebp - 4] 0xffffffff
00fcae58 mov edx edi
00fcae5a push ebx
00fcae5b push ebx
00fcae5c push eax
00fcae5d push ecx
00fcae5e mov ecx dword ptr [0xb65cde0]
00fcae64 call 0x10fb9b1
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
