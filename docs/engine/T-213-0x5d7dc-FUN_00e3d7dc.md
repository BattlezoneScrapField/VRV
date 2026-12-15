# FUN_00e3d7dc (0x5d7dc)

- Ticket: T-213
- RVA: `0x5d7dc` / VA: `0xe3d7dc` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 159 bytes, decoded 159 bytes, 71 instructions
- Body SHA256: `dae72286baea71c62a8cf4501d26e322d8151f2214f006e3fd7073554b3a8c8b`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-213-0x5d7dc.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x5d7dc.txt`

<!-- procedure-contracts: 0x5d7dc -->

## Observed static contract
- Branches: calls_direct:3, calls_indirect:5, jumps_conditional:7, jumps_direct:2, returns:1
- Direct callees observed: 0x5d780 (FUN_00e3d780), 0x5d780 (FUN_00e3d780), 0x5b265 (FUN_00e3b265)
- Direct callers observed (1 total, sample): 0x5da2a (FUN_00e3d87b)
- Mnemonic profile (top): push:15, mov:13, pop:11, call:8, test:6, je:5, inc:2, xor:2, jne:2, jmp:2, cmp:1, lea:1
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 3
- Image immediates referenced (sample): 0x11338f4, 0x12593a0, 0xe3d877, 0x1133914, 0xe3d817, 0xe3d830, 0x11fcf04, 0x11335ec

## Supported behavioral claims
This body a 71-instruction routine. It calls [0x11338f4], increments the result and passes it to [0x12593a0], then calls 0xe3d780 twice and the shared helper 0x5b265. The scout census records 71 decoded instructions and the eight call edges.

These claims are static instruction-level observations over the full decoded body, retained
disassembly and scout census. Absolute data references are reported as image-base-relative
addresses; no quoted message or decoded parameter-name text is claimed unless the text itself
is present in the retained evidence. No claim is made about runtime behavior. The shared
helpers named above are identified only by their call edges; their own semantics are not
claimed here.

The twelve bodies form one directly evidenced object/container lifecycle
family of BZCC 2.0.185. The 6-instruction seed 0xe3b265 null-checks ecx and calls
through [0x12593a4]; it is called by every other member, up to eleven times in
0xe3d37f. 0xe3cbab tail-jumps to it, 0xe3d22c is a 0x350-byte constructor, and
0xe3ddfa walks a linked list at [object+0x814] following [node+0x24]. 0xe3c8b6
is a global teardown routine, and 0xe3d87b, 0xe3db33 and 0xe3de5e are large
state machines. All groupings rest on observed call edges, operands and
mnemonics from the retained disassembly and scout census; no runtime game
behavior is claimed.

## Unknowns
- The internal structure layouts and exact argument types are not established from bytes
  alone; only observed operands and call targets are reported.
- No stack layout, calling-convention detail beyond observed operands, or return-value
  contract is inferred where the disassembly does not show it.
- Several absolute data references (jump tables, pointer tables) are not readable text;
  they remain as addresses only and carry no quoted message.
- No runtime observation, allocation-size semantic or GPU/runtime equivalence is claimed.

## Disassembly excerpt (first 32 instructions of 71)
```asm
00e3d7dc push ebp
00e3d7dd mov ebp esp
00e3d7df push ecx
00e3d7e0 push esi
00e3d7e1 mov esi ecx
00e3d7e3 mov dword ptr [ebp - 4] edx
00e3d7e6 push edi
00e3d7e7 push esi
00e3d7e8 call dword ptr [0x11338f4]
00e3d7ee inc eax
00e3d7ef push eax
00e3d7f0 call dword ptr [0x12593a0]
00e3d7f6 mov edi eax
00e3d7f8 pop ecx
00e3d7f9 pop ecx
00e3d7fa test edi edi
00e3d7fc je 0xe3d877
00e3d7fe push ebx
00e3d7ff push esi
00e3d800 push edi
00e3d801 call dword ptr [0x1133914]
00e3d807 pop ecx
00e3d808 xor ebx ebx
00e3d80a cmp byte ptr [edi] 0x3a
00e3d80d pop ecx
00e3d80e jne 0xe3d817
00e3d810 mov byte ptr [edi] bl
00e3d812 lea esi [edi + 1]
00e3d815 jmp 0xe3d830
00e3d817 push 0x11fcf04
00e3d81c push edi
00e3d81d call dword ptr [0x11335ec]
```

## Acceptance
The per-RVA result in [T-213 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t213.json) binds this
page, the capture, the exact body and an independent instruction-level review.
`python tools/check_t213.py --record` reproduces the byte, decode, call and page checks; a
structural PASS is not a semantic acceptance. All twelve pages share one boundary gate run at
the batch boundary.

## Limits
No page in this family counts a GPU candidate as accepted semantics; every claim above is
static instruction-level evidence, and no runtime observation supports any statement here.
