# FUN_00e0bbf5 (0x2bbf5)

- Ticket: T-234
- RVA: `0x2bbf5` / VA: `0xe0bbf5` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 115 bytes, decoded 115 bytes, 41 instructions
- Body SHA256: `87b8e83440f99c883f80ccb59b3e1e7f26bbbc73351780bac43cb46ce2c1fc78`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-234-0x2bbf5.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x2bbf5.txt`

<!-- procedure-contracts: 0x2bbf5 -->

## Observed static contract
- Branches: calls_direct:3, calls_indirect:0, jumps_conditional:0, jumps_direct:0, returns:1
- Direct callees observed: 0x739f5 (__EH_prolog3), 0x2b336 (FUN_00e0b336), 0x739be (__EH_epilog3)
- Direct callers observed (22 total, sample): 0x1e1042 (FUN_00fc0dfc), 0x1e10c7 (FUN_00fc0dfc), 0x1e10ea (FUN_00fc0dfc), 0x1e133b (FUN_00fc0dfc), 0x1e1363 (FUN_00fc0dfc), 0x1e1387 (FUN_00fc0dfc)
- Mnemonic profile (top): mov:15, stosd:8, push:4, lea:4, call:3, xor:2, and:1, cmp:1, cdq:1, cmovge:1, ret:1
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 17
- Image immediates referenced (sample): 0x111a038, 0xe539f5, 0xe0b336, 0xe539be

## Supported behavioral claims
This body a 41-instruction scope-framed helper with 22 callers. It allocates 0x24 bytes with scope-table VA 0x111a038, zero-fills eight dwords with stosd, compares [ebp+8] to zero, calls 0xe0b336 and closes with 0xe539be and ret 0x10. The scout census records 41 decoded instructions and the call edges.

These claims are static instruction-level observations over the full decoded body, retained
disassembly and scout census. Absolute data references are reported as image-base-relative
addresses; no quoted message or decoded parameter-name text is claimed unless the text itself
is present in the retained evidence. No claim is made about runtime behavior. The shared
helpers named above are identified only by their call edges; their own semantics are not
claimed here.

The twelve bodies form one directly evidenced RakNet wrapper family of
BZCC 2.0.185. Six scope-framed constructors share allocator 0xe539f5/closer
0xe539be with distinct scope-table VAs; three queue routines call internal
helper 0xe0c327; 0x2c327 has 84 callers. All groupings rest on observed call
edges, operands and mnemonics; retained names are inventory labels, not
semantic claims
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

## Disassembly excerpt (first 32 instructions of 41)
```asm
00e0bbf5 push 0x24
00e0bbf7 mov eax 0x111a038
00e0bbfc call 0xe539f5
00e0bc01 mov esi dword ptr [ebp + 0xc]
00e0bc04 lea edi [ebp - 0x30]
00e0bc07 xor eax eax
00e0bc09 stosd dword ptr es:[edi] eax
00e0bc0a stosd dword ptr es:[edi] eax
00e0bc0b stosd dword ptr es:[edi] eax
00e0bc0c stosd dword ptr es:[edi] eax
00e0bc0d mov eax 0x405
00e0bc12 mov word ptr [ebp - 0x22] ax
00e0bc16 mov eax dword ptr [ebp + 0x10]
00e0bc19 mov dword ptr [ebp - 0x28] eax
00e0bc1c mov eax dword ptr [ebp + 0x14]
00e0bc1f mov dword ptr [ebp - 0x30] eax
00e0bc22 and dword ptr [ebp - 4] 0
00e0bc26 lea edi [ebp - 0x20]
00e0bc29 xor eax eax
00e0bc2b cmp dword ptr [ebp + 8] 0
00e0bc2f stosd dword ptr es:[edi] eax
00e0bc30 stosd dword ptr es:[edi] eax
00e0bc31 stosd dword ptr es:[edi] eax
00e0bc32 stosd dword ptr es:[edi] eax
00e0bc33 mov eax dword ptr [ebp + 8]
00e0bc36 cdq
00e0bc37 mov dword ptr [ebp - 0x20] eax
00e0bc3a mov eax 0xb6
00e0bc3f mov dword ptr [ebp - 0x1c] edx
00e0bc42 mov edx 0x1f6
00e0bc47 cmovge eax edx
00e0bc4a mov word ptr [ebp - 0x12] ax
```

## Acceptance
The per-RVA result in [T-234 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t234.json) binds this
page, the capture, the exact body and an independent instruction-level review.
`python tools/check_t234.py --record` reproduces the byte, decode, call and page checks; a
structural PASS is not a semantic acceptance. All twelve pages share one boundary gate run at
the batch boundary.

## Limits
No page in this family counts a GPU candidate as accepted semantics; every claim above is
static instruction-level evidence, and no runtime observation supports any statement here.
