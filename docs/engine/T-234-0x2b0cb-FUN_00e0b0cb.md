# FUN_00e0b0cb (0x2b0cb)

- Ticket: T-234
- RVA: `0x2b0cb` / VA: `0xe0b0cb` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 71 bytes, decoded 71 bytes, 25 instructions
- Body SHA256: `8e381e01ad967949bba223102c41452e98c707de3365a9005ea0bc9d398246f2`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-234-0x2b0cb.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x2b0cb.txt`

<!-- procedure-contracts: 0x2b0cb -->

## Observed static contract
- Branches: calls_direct:3, calls_indirect:0, jumps_conditional:0, jumps_direct:0, returns:1
- Direct callees observed: 0x739f5 (__EH_prolog3), 0x2b336 (FUN_00e0b336), 0x739be (__EH_epilog3)
- Direct callers observed (13 total, sample): 0x2b0be (FUN_00e0b082), 0x1e10a0 (FUN_00fc0dfc), 0x1e1162 (FUN_00fc0dfc), 0x1e119a (FUN_00fc0dfc), 0x1e1205 (FUN_00fc0dfc), 0x1e12a7 (FUN_00fc0dfc)
- Mnemonic profile (top): mov:9, push:4, stosd:4, call:3, lea:2, xor:1, and:1, ret:1
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 10
- Image immediates referenced (sample): 0x1119fab, 0xe539f5, 0xe0b336, 0xe539be

## Supported behavioral claims
This body a 25-instruction scope-framed helper with 13 callers. It allocates 0x14 bytes with scope-table VA 0x1119fab, zero-fills four dwords with stosd, calls 0xe0b336 and closes with 0xe539be and ret 0x10. The scout census records 25 decoded instructions and the three call edges.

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

## Disassembly excerpt (first 32 instructions of 25)
```asm
00e0b0cb push 0x14
00e0b0cd mov eax 0x1119fab
00e0b0d2 call 0xe539f5
00e0b0d7 mov esi dword ptr [ebp + 8]
00e0b0da lea edi [ebp - 0x20]
00e0b0dd mov edx dword ptr [ebp + 0xc]
00e0b0e0 xor eax eax
00e0b0e2 stosd dword ptr es:[edi] eax
00e0b0e3 stosd dword ptr es:[edi] eax
00e0b0e4 stosd dword ptr es:[edi] eax
00e0b0e5 stosd dword ptr es:[edi] eax
00e0b0e6 mov eax 0x405
00e0b0eb mov word ptr [ebp - 0x12] ax
00e0b0ef mov eax dword ptr [ebp + 0x10]
00e0b0f2 mov dword ptr [ebp - 0x18] eax
00e0b0f5 mov eax dword ptr [ebp + 0x14]
00e0b0f8 mov dword ptr [ebp - 0x20] eax
00e0b0fb and dword ptr [ebp - 4] 0
00e0b0ff lea eax [ebp - 0x20]
00e0b102 push edx
00e0b103 push esi
00e0b104 push eax
00e0b105 call 0xe0b336
00e0b10a call 0xe539be
00e0b10f ret 0x10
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
