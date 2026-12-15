# TCPInterface (0x28e27)

- Ticket: T-234
- RVA: `0x28e27` / VA: `0xe08e27` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 350 bytes, decoded 350 bytes, 93 instructions
- Body SHA256: `4edd92fc174610132e9a41ec3f09dca2658e066724044cfeadfaae128b0cb883`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-234-0x28e27.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x28e27.txt`

<!-- procedure-contracts: 0x28e27 -->

## Observed static contract
- Branches: calls_direct:13, calls_indirect:0, jumps_conditional:0, jumps_direct:0, returns:1
- Direct callees observed: 0x739f5 (__EH_prolog3), 0x2b917 (List<unsigned_int>), 0x2b7ff (Queue<RakNet::RemoteClient**>), 0x2b7ff (Queue<RakNet::RemoteClient**>), 0x28d91 (ThreadsafeAllocatingQueue<RakNet::RemoteClient*>), 0x28d91 (ThreadsafeAllocatingQueue<RakNet::RemoteClient*>), 0x28d91 (ThreadsafeAllocatingQueue<RakNet::RemoteClient*>), 0x28d91 (ThreadsafeAllocatingQueue<RakNet::RemoteClient*>)
- Direct callers observed (0 total, sample): none observed
- Mnemonic profile (top): mov:29, lea:25, push:15, call:13, add:3, pop:3, rep movsd:3, and:1, ret:1
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 15
- Image immediates referenced (sample): 0x1119f07, 0xe539f5, 0x11b52c0, 0xe0b917, 0xe0b7ff, 0xe0b7ff, 0xe08d91, 0xe08d91

## Supported behavioral claims
This body a 93-instruction scope-framed constructor for TCPInterface. It allocates 4 bytes with scope-table VA 0x1119f07, calls 0xe0b917 twice, 0xe0b7ff twice and the in-family 0xe08d91 twice, performs a rep movsd copy and closes with 0xe539be and ret 4. The scout census records 93 decoded instructions and the observed call edges.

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

## Disassembly excerpt (first 32 instructions of 93)
```asm
00e08e27 push 4
00e08e29 mov eax 0x1119f07
00e08e2e call 0xe539f5
00e08e33 mov edi ecx
00e08e35 mov dword ptr [ebp - 0x10] edi
00e08e38 mov ebx dword ptr [ebp + 8]
00e08e3b lea ecx [edi + 4]
00e08e3e mov dword ptr [edi] 0x11b52c0
00e08e44 lea eax [ebx + 4]
00e08e47 push eax
00e08e48 call 0xe0b917
00e08e4d and dword ptr [ebp - 4] 0
00e08e51 lea ecx [edi + 0x1c]
00e08e54 mov eax dword ptr [ebx + 0x10]
00e08e57 mov dword ptr [edi + 0x10] eax
00e08e5a mov eax dword ptr [ebx + 0x14]
00e08e5d mov dword ptr [edi + 0x14] eax
00e08e60 mov eax dword ptr [ebx + 0x18]
00e08e63 mov dword ptr [edi + 0x18] eax
00e08e66 lea eax [ebx + 0x1c]
00e08e69 push eax
00e08e6a call 0xe0b7ff
00e08e6f lea eax [ebx + 0x2c]
00e08e72 mov byte ptr [ebp - 4] 1
00e08e76 push eax
00e08e77 lea ecx [edi + 0x2c]
00e08e7a call 0xe0b7ff
00e08e7f mov byte ptr [ebp - 4] 2
00e08e83 lea ecx [edi + 0x44]
00e08e86 mov eax dword ptr [ebx + 0x3c]
00e08e89 mov dword ptr [edi + 0x3c] eax
00e08e8c mov eax dword ptr [ebx + 0x40]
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
