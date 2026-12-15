# Queue<RakNet::RemoteClient**> (0x2b7ff)

- Ticket: T-234
- RVA: `0x2b7ff` / VA: `0xe0b7ff` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 130 bytes, decoded 130 bytes, 52 instructions
- Body SHA256: `4c0b171e7561b042565e36385d3d36d88a2c5389e82cb53a76cf46e5fac51ed5`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-234-0x2b7ff.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x2b7ff.txt`

<!-- procedure-contracts: 0x2b7ff -->

## Observed static contract
- Branches: calls_direct:7, calls_indirect:0, jumps_conditional:3, jumps_direct:0, returns:1
- Direct callees observed: 0x2c327 (Size), 0x2c327 (Size), 0x2c537 (OP_NEW_ARRAY<unsigned_int>), 0x2c327 (Size), 0x2c327 (Size), 0x2c327 (Size), 0x2c327 (Size)
- Direct callers observed (5 total, sample): 0x28b00 (NatTypeDetectionClient), 0x28dc8 (ThreadsafeAllocatingQueue<RakNet::RemoteClient*>), 0x28e6a (TCPInterface), 0x28e7a (TCPInterface), 0x2916e (HTTPConnection2)
- Mnemonic profile (top): mov:18, push:7, call:7, pop:4, inc:3, test:2, je:2, add:2, xor:2, div:1, cmp:1, jb:1
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 1
- Image immediates referenced (sample): 0xe0c327, 0xe0b876, 0x11b4044, 0xe0c327, 0xe0c537, 0xe0c327, 0xe0b85f, 0xe0c327

## Supported behavioral claims
This body a 52-instruction routine for Queue<RakNet::RemoteClient**> with five callers. It calls 0xe0c327 repeatedly with eax tests, calls 0xe0c537 and returns ret 4. The scout census records 52 decoded instructions and the seven call edges.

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

## Disassembly excerpt (first 32 instructions of 52)
```asm
00e0b7ff push ebp
00e0b800 mov ebp esp
00e0b802 push esi
00e0b803 mov esi dword ptr [ebp + 8]
00e0b806 push edi
00e0b807 mov edi ecx
00e0b809 mov ecx esi
00e0b80b call 0xe0c327
00e0b810 test eax eax
00e0b812 je 0xe0b876
00e0b814 push ebx
00e0b815 push 0x13f
00e0b81a push 0x11b4044
00e0b81f mov ecx esi
00e0b821 call 0xe0c327
00e0b826 inc eax
00e0b827 push eax
00e0b828 call 0xe0c537
00e0b82d add esp 0xc
00e0b830 mov dword ptr [edi] eax
00e0b832 mov ecx esi
00e0b834 xor ebx ebx
00e0b836 call 0xe0c327
00e0b83b test eax eax
00e0b83d je 0xe0b85f
00e0b83f mov eax dword ptr [esi + 4]
00e0b842 xor edx edx
00e0b844 add eax ebx
00e0b846 mov ecx dword ptr [edi]
00e0b848 div dword ptr [esi + 0xc]
00e0b84b mov eax dword ptr [esi]
00e0b84d mov eax dword ptr [eax + edx*4]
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
