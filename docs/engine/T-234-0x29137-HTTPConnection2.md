# HTTPConnection2 (0x29137)

- Ticket: T-234
- RVA: `0x29137` / VA: `0xe09137` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 136 bytes, decoded 136 bytes, 45 instructions
- Body SHA256: `93715cc0201d42e06c266c7ea24b4db25373b2bd01c5245f2fb3bc72f872ebea`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-234-0x29137.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x29137.txt`

<!-- procedure-contracts: 0x29137 -->

## Observed static contract
- Branches: calls_direct:5, calls_indirect:0, jumps_conditional:0, jumps_direct:0, returns:1
- Direct callees observed: 0x739f5 (__EH_prolog3), 0x2b7ff (Queue<RakNet::RemoteClient**>), 0x2b917 (List<unsigned_int>), 0x2b917 (List<unsigned_int>), 0x739be (__EH_epilog3)
- Direct callers observed (0 total, sample): none observed
- Mnemonic profile (top): mov:13, lea:11, push:7, call:5, pop:3, rep movsd:3, and:1, add:1, ret:1
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 6
- Image immediates referenced (sample): 0x1119f40, 0xe539f5, 0x11b5478, 0x11b5278, 0xe0b7ff, 0xe0b917, 0xe0b917, 0xe539be

## Supported behavioral claims
This body a 45-instruction scope-framed constructor for HTTPConnection2. It allocates 4 bytes with scope-table VA 0x1119f40, calls 0xe0b7ff, 0xe0b917 twice, performs two rep movsd copies and closes with 0xe539be and ret 4. The scout census records 45 decoded instructions and the call edges.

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

## Disassembly excerpt (first 32 instructions of 45)
```asm
00e09137 push 4
00e09139 mov eax 0x1119f40
00e0913e call 0xe539f5
00e09143 mov edi ecx
00e09145 mov dword ptr [ebp - 0x10] edi
00e09148 mov ebx dword ptr [ebp + 8]
00e0914b mov dword ptr [edi] 0x11b5478
00e09151 mov eax dword ptr [ebx + 4]
00e09154 mov dword ptr [edi + 4] eax
00e09157 mov eax dword ptr [ebx + 8]
00e0915a mov dword ptr [edi + 8] eax
00e0915d and dword ptr [ebp - 4] 0
00e09161 lea eax [ebx + 0xc]
00e09164 push eax
00e09165 lea ecx [edi + 0xc]
00e09168 mov dword ptr [edi] 0x11b5278
00e0916e call 0xe0b7ff
00e09173 lea eax [ebx + 0x1c]
00e09176 mov byte ptr [ebp - 4] 1
00e0917a push eax
00e0917b lea ecx [edi + 0x1c]
00e0917e call 0xe0b917
00e09183 lea eax [ebx + 0x28]
00e09186 mov byte ptr [ebp - 4] 2
00e0918a push eax
00e0918b lea ecx [edi + 0x28]
00e0918e call 0xe0b917
00e09193 mov eax dword ptr [ebp - 0x10]
00e09196 lea esi [ebx + 0x34]
00e09199 push 6
00e0919b add edi 0x34
00e0919e pop ecx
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
