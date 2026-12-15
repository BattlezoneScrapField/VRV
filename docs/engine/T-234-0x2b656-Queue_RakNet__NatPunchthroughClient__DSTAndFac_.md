# Queue<RakNet::NatPunchthroughClient::DSTAndFac> (0x2b656)

- Ticket: T-234
- RVA: `0x2b656` / VA: `0xe0b656` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 143 bytes, decoded 143 bytes, 56 instructions
- Body SHA256: `3f5186631d6750004cfb5c6badbf4ae077e914a90726c0ef96ce85900ef507d4`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-234-0x2b656.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x2b656.txt`

<!-- procedure-contracts: 0x2b656 -->

## Observed static contract
- Branches: calls_direct:8, calls_indirect:0, jumps_conditional:3, jumps_direct:0, returns:1
- Direct callees observed: 0x2c327 (Size), 0x2c327 (Size), 0x2c4de (OP_NEW_ARRAY<RakNet::NatPunchthroughClient::DSTAndFac>), 0x2c327 (Size), 0x10333 (operator=), 0x2c327 (Size), 0x2c327 (Size), 0x2c327 (Size)
- Direct callers observed (1 total, sample): 0x285a0 (NatPunchthroughClient)
- Mnemonic profile (top): mov:15, push:8, call:8, add:5, pop:4, inc:3, test:2, je:2, xor:2, and:2, div:1, imul:1
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 4
- Image immediates referenced (sample): 0xe0c327, 0xe0b6da, 0x11b4044, 0xe0c327, 0xe0c4de, 0xe0c327, 0xe0b6c3, 0xdf0333

## Supported behavioral claims
This body a 56-instruction routine for the named Queue<RakNet::NatPunchthroughClient::DSTAndFac>. It calls the shared 84-caller helper 0xe0c327 three times with eax tests, calls 0xe0c4de and 0xdf0333, and returns ret 4. The scout census records 56 decoded instructions and the eight call edges.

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

## Disassembly excerpt (first 32 instructions of 56)
```asm
00e0b656 push ebp
00e0b657 mov ebp esp
00e0b659 push esi
00e0b65a mov esi dword ptr [ebp + 8]
00e0b65d push edi
00e0b65e mov edi ecx
00e0b660 mov ecx esi
00e0b662 call 0xe0c327
00e0b667 test eax eax
00e0b669 je 0xe0b6da
00e0b66b push ebx
00e0b66c push 0x13f
00e0b671 push 0x11b4044
00e0b676 mov ecx esi
00e0b678 call 0xe0c327
00e0b67d inc eax
00e0b67e push eax
00e0b67f call 0xe0c4de
00e0b684 add esp 0xc
00e0b687 mov dword ptr [edi] eax
00e0b689 mov ecx esi
00e0b68b xor ebx ebx
00e0b68d call 0xe0c327
00e0b692 test eax eax
00e0b694 je 0xe0b6c3
00e0b696 and dword ptr [ebp + 8] ebx
00e0b699 mov eax dword ptr [esi + 4]
00e0b69c xor edx edx
00e0b69e add eax ebx
00e0b6a0 mov ecx dword ptr [edi]
00e0b6a2 div dword ptr [esi + 0xc]
00e0b6a5 add ecx dword ptr [ebp + 8]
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
