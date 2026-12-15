# ThreadsafeAllocatingQueue<RakNet::RemoteClient*> (0x28d91)

- Ticket: T-234
- RVA: `0x28d91` / VA: `0xe08d91` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 82 bytes, decoded 82 bytes, 30 instructions
- Body SHA256: `4db5a69093c2f3c8a08f271d57eb6506c5a42897b696e0168f07f4391abe0db7`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-234-0x28d91.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x28d91.txt`

<!-- procedure-contracts: 0x28d91 -->

## Observed static contract
- Branches: calls_direct:3, calls_indirect:0, jumps_conditional:0, jumps_direct:0, returns:1
- Direct callees observed: 0x739f5 (__EH_prolog3), 0x2b7ff (Queue<RakNet::RemoteClient**>), 0x739be (__EH_epilog3)
- Direct callers observed (5 total, sample): 0x28e96 (TCPInterface), 0x28eac (TCPInterface), 0x28ec2 (TCPInterface), 0x28ed8 (TCPInterface), 0x28eee (TCPInterface)
- Mnemonic profile (top): mov:8, lea:6, push:5, call:3, pop:3, rep movsd:3, and:1, ret:1
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 5
- Image immediates referenced (sample): 0x1119e50, 0xe539f5, 0xe0b7ff, 0xe539be

## Supported behavioral claims
This body a 30-instruction scope-framed copy helper with five callers, named ThreadsafeAllocatingQueue<RakNet::RemoteClient*>. It allocates 4 bytes with scope-table VA 0x1119e50, performs three rep movsd copies, calls 0xe0b7ff and closes with 0xe539be and ret 4. The scout census records 30 decoded instructions and the call edges.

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

## Disassembly excerpt (first 32 instructions of 30)
```asm
00e08d91 push 4
00e08d93 mov eax 0x1119e50
00e08d98 call 0xe539f5
00e08d9d mov edx ecx
00e08d9f mov dword ptr [ebp - 0x10] edx
00e08da2 mov ebx dword ptr [ebp + 8]
00e08da5 mov edi edx
00e08da7 push 5
00e08da9 pop ecx
00e08daa mov esi ebx
00e08dac rep movsd dword ptr es:[edi] dword ptr [esi]
00e08dae and dword ptr [ebp - 4] 0
00e08db2 lea esi [ebx + 0x14]
00e08db5 push 6
00e08db7 lea edi [edx + 0x14]
00e08dba pop ecx
00e08dbb rep movsd dword ptr es:[edi] dword ptr [esi]
00e08dbd lea eax [ebx + 0x2c]
00e08dc0 mov byte ptr [ebp - 4] 1
00e08dc4 push eax
00e08dc5 lea ecx [edx + 0x2c]
00e08dc8 call 0xe0b7ff
00e08dcd mov eax dword ptr [ebp - 0x10]
00e08dd0 lea esi [ebx + 0x3c]
00e08dd3 push 6
00e08dd5 pop ecx
00e08dd6 lea edi [eax + 0x3c]
00e08dd9 rep movsd dword ptr es:[edi] dword ptr [esi]
00e08ddb call 0xe539be
00e08de0 ret 4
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
