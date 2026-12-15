# FUN_0103babc (0x25babc)

- Ticket: T-224
- RVA: `0x25babc` / VA: `0x103babc` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 158 bytes, decoded 158 bytes, 49 instructions
- Body SHA256: `017d731f78d545657bda760e725d57afa926f644e148453d0ae20ea2323efc5c`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-224-0x25babc.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x25babc.txt`

<!-- procedure-contracts: 0x25babc -->

## Observed static contract
- Branches: calls_direct:8, calls_indirect:0, jumps_conditional:4, jumps_direct:1, returns:1
- Direct callees observed: 0x739f5 (__EH_prolog3), 0x32c613 (FUN_0110c613), 0x7458d (memset), 0x254317 (FUN_01034317), 0x3e1ba (FUN_00e1e1ba), 0xfedf (FUN_00defedf), 0x3e5ef (FUN_00e1e5ef), 0x739be (__EH_epilog3)
- Direct callers observed (1 total, sample): 0x13faaa (FUN_00f1fa1b)
- Mnemonic profile (top): mov:17, push:8, call:8, add:3, cmp:2, je:2, test:2, xor:1, jmp:1, or:1, jle:1, inc:1
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 7
- Image immediates referenced (sample): 0x1129db1, 0xe539f5, 0x103bb54, 0x110c613, 0x103bb04, 0xe5458d, 0x1034317, 0x103bb06

## Supported behavioral claims
This body a 49-instruction routine that allocates 8 bytes via 0xe539f5 with scope-table VA 0x1129db1, calls 0x739f5, 0x32c613, 0x7458d, 0x254317 and 0x3e1ba, and closes with 0xe539be after a conditional branch. The scout census records 49 decoded instructions and the eight call edges.

These claims are static instruction-level observations over the full decoded body, retained
disassembly and scout census. Absolute data references are reported as image-base-relative
addresses; no quoted message or decoded parameter-name text is claimed unless the text itself
is present in the retained evidence. No claim is made about runtime behavior. The shared
helpers named above are identified only by their call edges; their own semantics are not
claimed here.

The twelve bodies form one directly evidenced grid/vector and global-counter
family of BZCC 2.0.185. 0x259f17 and 0x25ced6 update global counters;
0x25abad and 0x25c5ff are large SSE bodies using scope allocators and float
globals; 0x25ba44/0x25babc are small scope-framed dispatchers; and 0x25cefa
compares float globals. All groupings rest on observed call edges, operands
and mnemonics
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

## Disassembly excerpt (first 32 instructions of 49)
```asm
0103babc push 8
0103babe mov eax 0x1129db1
0103bac3 call 0xe539f5
0103bac8 mov dword ptr [ebp - 0x10] edx
0103bacb mov ebx ecx
0103bacd xor esi esi
0103bacf cmp dword ptr [ebx + 0x738] esi
0103bad5 je 0x103bb54
0103bad7 push 0x3c
0103bad9 mov ecx 0x188fdd0
0103bade call 0x110c613
0103bae3 mov edi eax
0103bae5 mov dword ptr [ebp - 0x14] edi
0103bae8 mov dword ptr [ebp - 4] esi
0103baeb test edi edi
0103baed je 0x103bb04
0103baef push 0x3c
0103baf1 push esi
0103baf2 push edi
0103baf3 call 0xe5458d
0103baf8 add esp 0xc
0103bafb mov ecx edi
0103bafd call 0x1034317
0103bb02 jmp 0x103bb06
0103bb04 mov eax esi
0103bb06 mov edi dword ptr [ebp - 0x10]
0103bb09 mov ecx eax
0103bb0b or dword ptr [ebp - 4] 0xffffffff
0103bb0f mov dword ptr [ebx + 0x738] eax
0103bb15 push dword ptr [edi + 0x738]
0103bb1b call 0xe1e1ba
0103bb20 mov eax dword ptr [ebx + 0x738]
```

## Acceptance
The per-RVA result in [T-224 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t224.json) binds this
page, the capture, the exact body and an independent instruction-level review.
`python tools/check_t224.py --record` reproduces the byte, decode, call and page checks; a
structural PASS is not a semantic acceptance. All twelve pages share one boundary gate run at
the batch boundary.

## Limits
No page in this family counts a GPU candidate as accepted semantics; every claim above is
static instruction-level evidence, and no runtime observation supports any statement here.
