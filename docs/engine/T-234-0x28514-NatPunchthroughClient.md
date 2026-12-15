# NatPunchthroughClient (0x28514)

- Ticket: T-234
- RVA: `0x28514` / VA: `0xe08514` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 205 bytes, decoded 205 bytes, 48 instructions
- Body SHA256: `eb815372824e7ffdfff90eadbaad5210a79c801bcae9e0c1b8821eb2775ce7bd`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-234-0x28514.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x28514.txt`

<!-- procedure-contracts: 0x28514 -->

## Observed static contract
- Branches: calls_direct:4, calls_indirect:0, jumps_conditional:0, jumps_direct:0, returns:1
- Direct callees observed: 0x739f5 (__EH_prolog3), 0x2b560 (List<RakNet::NatPunchthroughClient::AddrAndGuid>), 0x2b656 (Queue<RakNet::NatPunchthroughClient::DSTAndFac>), 0x739be (__EH_epilog3)
- Direct callers observed (0 total, sample): none observed
- Mnemonic profile (top): mov:25, lea:8, push:5, call:4, pop:2, rep movsd:2, and:1, ret:1
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 5
- Image immediates referenced (sample): 0x1119dd1, 0xe539f5, 0x11b5478, 0x11b540c, 0xe0b560, 0xe0b656, 0xe539be

## Supported behavioral claims
This body a 48-instruction scope-framed constructor for the named NatPunchthroughClient wrapper. It allocates 4 bytes via 0xe539f5 with scope-table VA 0x1119dd1, performs two rep movsd block copies, calls 0xe0b560 and the in-family 0xe0b656, and closes with 0xe539be and ret 4. The scout census records 48 decoded instructions and the call edges.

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

## Disassembly excerpt (first 32 instructions of 48)
```asm
00e08514 push 4
00e08516 mov eax 0x1119dd1
00e0851b call 0xe539f5
00e08520 mov edx ecx
00e08522 mov dword ptr [ebp - 0x10] edx
00e08525 mov ebx dword ptr [ebp + 8]
00e08528 mov dword ptr [edx] 0x11b5478
00e0852e mov eax dword ptr [ebx + 4]
00e08531 mov dword ptr [edx + 4] eax
00e08534 mov eax dword ptr [ebx + 8]
00e08537 mov dword ptr [edx + 8] eax
00e0853a and dword ptr [ebp - 4] 0
00e0853e lea edi [edx + 0x10]
00e08541 push 0x48
00e08543 pop ecx
00e08544 mov dword ptr [edx] 0x11b540c
00e0854a lea esi [ebx + 0x10]
00e0854d rep movsd dword ptr es:[edi] dword ptr [esi]
00e0854f mov ax word ptr [ebx + 0x130]
00e08556 lea edi [edx + 0x138]
00e0855c push 0xe
00e0855e mov word ptr [edx + 0x130] ax
00e08565 lea esi [ebx + 0x138]
00e0856b pop ecx
00e0856c rep movsd dword ptr es:[edi] dword ptr [esi]
00e0856e mov eax dword ptr [ebx + 0x170]
00e08574 lea ecx [edx + 0x174]
00e0857a mov dword ptr [edx + 0x170] eax
00e08580 lea eax [ebx + 0x174]
00e08586 push eax
00e08587 call 0xe0b560
00e0858c mov byte ptr [ebp - 4] 1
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
