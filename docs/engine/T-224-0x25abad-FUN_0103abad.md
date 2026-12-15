# FUN_0103abad (0x25abad)

- Ticket: T-224
- RVA: `0x25abad` / VA: `0x103abad` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 860 bytes, decoded 860 bytes, 243 instructions
- Body SHA256: `1aaedb4c705387a8c923090ddcb5f926e0e1bb54337195eeba669b86aad00958`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-224-0x25abad.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x25abad.txt`

<!-- procedure-contracts: 0x25abad -->

## Observed static contract
- Branches: calls_direct:9, calls_indirect:4, jumps_conditional:19, jumps_direct:3, returns:1
- Direct callees observed: 0x739f5 (__EH_prolog3), 0x255307 (FUN_01035307), 0x258980 (FUN_01038980), 0x25510c (FUN_0103510c), 0x72e9b (FUN_00e52e9b), 0x72e9b (FUN_00e52e9b), 0x74575 (memcpy), 0x72ea4 (free)
- Direct callers observed (3 total, sample): 0x24d59d (FUN_0102d55f), 0x256920 (FUN_010368dd), 0x25b078 (FUN_0103b042)
- Mnemonic profile (top): mov:63, movss:17, cmp:15, push:13, call:13, add:10, pop:9, and:6, test:6, cvttss2si:5, sub:5, xor:5
- SSE/FPU mnemonics observed: comiss, cvtdq2ps, cvtps2pd, cvttss2si, divss, movsd, movss, mulss
- Stack/frame memory operands: 62
- Image immediates referenced (sample): 0x1129d5e, 0xe539f5, 0x11fd27c, 0x11c4854, 0x11337d4, 0x11337d4, 0x11337d4, 0x11337d4

## Supported behavioral claims
This body a 243-instruction SSE routine with three callers. It allocates a local frame with push 0x84 and scope-table VA 0x1129d5e, calls 0xe539f5, divides the global 0x11fd27c by xmm0 with divss, stores several float locals, and reaches 0x739f5, 0x255307, 0x258980, 0x25510c and 0x72e9b. It decrements [0xb6926d4] by 0x48 and closes with 0xe539be. The scout census records 243 decoded instructions and the wide SSE profile.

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

## Disassembly excerpt (first 32 instructions of 243)
```asm
0103abad push 0x84
0103abb2 mov eax 0x1129d5e
0103abb7 call 0xe539f5
0103abbc mov dword ptr [ebp - 0x44] edx
0103abbf mov eax ecx
0103abc1 mov dword ptr [ebp - 0x20] eax
0103abc4 movaps xmm4 xmm0
0103abc7 and dword ptr [eax] 0
0103abca mov eax dword ptr [0xb6926ac]
0103abcf movss xmm5 dword ptr [0x11fd27c]
0103abd7 mov dword ptr [edx] eax
0103abd9 cvttss2si eax dword ptr [0x12facd4]
0103abe1 add dword ptr [0xb6926d4] 0x48
0103abe8 mov dword ptr [ebp - 0x90] 0x11c4854
0103abf2 movd xmm0 eax
0103abf6 cvtdq2ps xmm0 xmm0
0103abf9 divss xmm5 xmm0
0103abfd movaps xmm0 xmm5
0103ac00 mulss xmm0 xmm4
0103ac04 movaps xmm4 xmm5
0103ac07 mulss xmm4 xmm1
0103ac0b movaps xmm1 xmm5
0103ac0e mulss xmm1 xmm2
0103ac12 mulss xmm5 xmm3
0103ac16 movss dword ptr [ebp - 0x14] xmm0
0103ac1b movss dword ptr [ebp - 0x34] xmm4
0103ac20 movss dword ptr [ebp - 0x28] xmm1
0103ac25 movss dword ptr [ebp - 0x2c] xmm5
0103ac2a and dword ptr [ebp - 4] 0
0103ac2e movss dword ptr [ebp - 0x88] xmm0
0103ac36 cvtps2pd xmm0 xmm4
0103ac39 push ecx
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
