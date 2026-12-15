# NatTypeDetectionClient (0x28ab7)

- Ticket: T-234
- RVA: `0x28ab7` / VA: `0xe08ab7` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 119 bytes, decoded 119 bytes, 36 instructions
- Body SHA256: `ce463c37a94877846ae845c2c7074a6e7ef555866e8ab46c32bef6e80e9316fd`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-234-0x28ab7.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x28ab7.txt`

<!-- procedure-contracts: 0x28ab7 -->

## Observed static contract
- Branches: calls_direct:3, calls_indirect:0, jumps_conditional:0, jumps_direct:0, returns:1
- Direct callees observed: 0x739f5 (__EH_prolog3), 0x2b7ff (Queue<RakNet::RemoteClient**>), 0x739be (__EH_epilog3)
- Direct callers observed (0 total, sample): none observed
- Mnemonic profile (top): mov:17, lea:5, push:4, call:3, pop:2, rep movsd:2, and:1, add:1, ret:1
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 5
- Image immediates referenced (sample): 0x1119e22, 0xe539f5, 0x11b5478, 0x118cc84, 0x11b5358, 0x11b5344, 0xe0b7ff, 0xe539be

## Supported behavioral claims
This body a 36-instruction scope-framed constructor for NatTypeDetectionClient. It allocates 4 bytes with scope-table VA 0x1119e22, calls the in-family 0xe0b7ff, performs two rep movsd copies and closes with 0xe539be and ret 4. The scout census records 36 decoded instructions and the call edges.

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

## Disassembly excerpt (first 32 instructions of 36)
```asm
00e08ab7 push 4
00e08ab9 mov eax 0x1119e22
00e08abe call 0xe539f5
00e08ac3 mov edi ecx
00e08ac5 mov dword ptr [ebp - 0x10] edi
00e08ac8 mov ebx dword ptr [ebp + 8]
00e08acb mov dword ptr [edi] 0x11b5478
00e08ad1 mov eax dword ptr [ebx + 4]
00e08ad4 mov dword ptr [edi + 4] eax
00e08ad7 mov eax dword ptr [ebx + 8]
00e08ada mov dword ptr [edi + 8] eax
00e08add and dword ptr [ebp - 4] 0
00e08ae1 mov dword ptr [edi + 0xc] 0x118cc84
00e08ae8 lea eax [ebx + 0x10]
00e08aeb mov byte ptr [ebp - 4] 1
00e08aef push eax
00e08af0 lea ecx [edi + 0x10]
00e08af3 mov dword ptr [edi] 0x11b5358
00e08af9 mov dword ptr [edi + 0xc] 0x11b5344
00e08b00 call 0xe0b7ff
00e08b05 mov edx dword ptr [ebp - 0x10]
00e08b08 lea esi [ebx + 0x20]
00e08b0b push 6
00e08b0d add edi 0x20
00e08b10 pop ecx
00e08b11 rep movsd dword ptr es:[edi] dword ptr [esi]
00e08b13 mov eax dword ptr [ebx + 0x38]
00e08b16 lea esi [ebx + 0x3c]
00e08b19 push 5
00e08b1b mov dword ptr [edx + 0x38] eax
00e08b1e lea edi [edx + 0x3c]
00e08b21 pop ecx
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
