# FUN_00de9bf0 (0x9bf0)

- Ticket: T-217
- RVA: `0x9bf0` / VA: `0xde9bf0` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 390 bytes, decoded 390 bytes, 124 instructions
- Body SHA256: `1a0e42ae0a06cc4965001c647cc4810f442d302df8d98c33ecb074fee6a2d039`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-217-0x9bf0.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x9bf0.txt`

<!-- procedure-contracts: 0x9bf0 -->

## Observed static contract
- Branches: calls_direct:5, calls_indirect:4, jumps_conditional:10, jumps_direct:5, returns:1
- Direct callees observed: 0x72e5d (FUN_00e52e5d), 0x72e5d (FUN_00e52e5d), 0x72e8d (FUN_00e52e8d), 0x733c5 (_atexit), 0xb067 (FUN_00deb067)
- Direct callers observed (0 total, sample): none observed
- Mnemonic profile (top): mov:30, push:21, cmp:11, add:10, call:9, lea:5, jmp:5, pop:5, xor:3, ja:3, or:3, jb:3
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 5
- Image immediates referenced (sample): 0x111b49a, 0x123c034, 0x11cccbc, 0x11338f4, 0x125880c, 0xde9c68, 0x1258808, 0x12587f8

## Supported behavioral claims
This body a 124-instruction SEH-framed routine with scope table VA 0x111b49a and data VA 0x11cccbc; it pushes VA 0x1131fb0 and uses the same indirect slots [0x11338f4], [0x11335fc], [0x11335f8], [0x1133858] and helpers 0xe52e5d/0xe52e8d. The scout census records 124 decoded instructions and the observed call edges.

These claims are static instruction-level observations over the full decoded body, retained
disassembly and scout census. Absolute data references are reported as image-base-relative
addresses; no quoted message or decoded parameter-name text is claimed unless the text itself
is present in the retained evidence. No claim is made about runtime behavior. The shared
helpers named above are identified only by their call edges; their own semantics are not
claimed here.

The twelve bodies form one directly evidenced SEH-scope/allocation helper
family of BZCC 2.0.185. Ten bodies (0x8f70..0x9d80) are 124-instruction
fs:[0]-framed routines with distinct scope-table and data VAs but a common set
of indirect slots and shared helpers 0xe52e5d/0xe52e8d. 0xb0aa is a 19-instruction
allocator/aligner using 0xe52e5d and [0x1133858]; 0xc962 is a 31-instruction
helper with 54 callers. All groupings rest on observed call edges, operands and
mnemonics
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

## Disassembly excerpt (first 32 instructions of 124)
```asm
00de9bf0 push ebp
00de9bf1 mov ebp esp
00de9bf3 push -1
00de9bf5 push 0x111b49a
00de9bfa mov eax dword ptr fs:[0]
00de9c00 push eax
00de9c01 push ecx
00de9c02 push ebx
00de9c03 push esi
00de9c04 push edi
00de9c05 mov eax dword ptr [0x123c034]
00de9c0a xor eax ebp
00de9c0c push eax
00de9c0d lea eax [ebp - 0xc]
00de9c10 mov dword ptr fs:[0] eax
00de9c16 push 0x11cccbc
00de9c1b mov dword ptr [ebp - 4] 0
00de9c22 call dword ptr [0x11338f4]
00de9c28 mov ecx dword ptr [0x125880c]
00de9c2e mov edi eax
00de9c30 add esp 4
00de9c33 mov dword ptr [ebp - 0x10] ecx
00de9c36 cmp edi ecx
00de9c38 ja 0xde9c68
00de9c3a cmp ecx 0x10
00de9c3d mov dword ptr [0x1258808] edi
00de9c43 push edi
00de9c44 mov esi 0x12587f8
00de9c49 cmovae esi dword ptr [0x12587f8]
00de9c50 push 0x11cccbc
00de9c55 push esi
00de9c56 call dword ptr [0x11335fc]
```

## Acceptance
The per-RVA result in [T-217 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t217.json) binds this
page, the capture, the exact body and an independent instruction-level review.
`python tools/check_t217.py --record` reproduces the byte, decode, call and page checks; a
structural PASS is not a semantic acceptance. All twelve pages share one boundary gate run at
the batch boundary.

## Limits
No page in this family counts a GPU candidate as accepted semantics; every claim above is
static instruction-level evidence, and no runtime observation supports any statement here.
