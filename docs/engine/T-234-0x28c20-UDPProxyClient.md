# UDPProxyClient (0x28c20)

- Ticket: T-234
- RVA: `0x28c20` / VA: `0xe08c20` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 76 bytes, decoded 76 bytes, 22 instructions
- Body SHA256: `cd6860b9e86087e9448984d670e0476348fcafce103968d8847cdfe412425648`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-234-0x28c20.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x28c20.txt`

<!-- procedure-contracts: 0x28c20 -->

## Observed static contract
- Branches: calls_direct:3, calls_indirect:0, jumps_conditional:0, jumps_direct:0, returns:1
- Direct callees observed: 0x739f5 (__EH_prolog3), 0x2b917 (List<unsigned_int>), 0x739be (__EH_epilog3)
- Direct callers observed (0 total, sample): none observed
- Mnemonic profile (top): mov:13, call:3, push:2, lea:2, and:1, ret:1
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 3
- Image immediates referenced (sample): 0x1119df4, 0xe539f5, 0x11b5478, 0x11b52dc, 0xe0b917, 0xe539be

## Supported behavioral claims
This body a 22-instruction scope-framed constructor for UDPProxyClient. It allocates 4 bytes with scope-table VA 0x1119df4, calls 0xe0b917 and closes with 0xe539be and ret 4. The scout census records 22 decoded instructions and the three call edges.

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

## Disassembly excerpt (first 32 instructions of 22)
```asm
00e08c20 push 4
00e08c22 mov eax 0x1119df4
00e08c27 call 0xe539f5
00e08c2c mov edi ecx
00e08c2e mov dword ptr [ebp - 0x10] edi
00e08c31 mov esi dword ptr [ebp + 8]
00e08c34 mov dword ptr [edi] 0x11b5478
00e08c3a mov eax dword ptr [esi + 4]
00e08c3d mov dword ptr [edi + 4] eax
00e08c40 mov eax dword ptr [esi + 8]
00e08c43 mov dword ptr [edi + 8] eax
00e08c46 and dword ptr [ebp - 4] 0
00e08c4a lea eax [esi + 0xc]
00e08c4d push eax
00e08c4e lea ecx [edi + 0xc]
00e08c51 mov dword ptr [edi] 0x11b52dc
00e08c57 call 0xe0b917
00e08c5c mov eax dword ptr [esi + 0x18]
00e08c5f mov dword ptr [edi + 0x18] eax
00e08c62 mov eax edi
00e08c64 call 0xe539be
00e08c69 ret 4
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
