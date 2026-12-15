# FUN_0103cefa (0x25cefa)

- Ticket: T-224
- RVA: `0x25cefa` / VA: `0x103cefa` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 536 bytes, decoded 536 bytes, 117 instructions
- Body SHA256: `2f6fcbcfc82e088327cbafa630602710c76f1caa98a70399033bf865deefd89d`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-224-0x25cefa.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x25cefa.txt`

<!-- procedure-contracts: 0x25cefa -->

## Observed static contract
- Branches: calls_direct:2, calls_indirect:4, jumps_conditional:6, jumps_direct:0, returns:1
- Direct callees observed: 0x72e9b (FUN_00e52e9b), 0x25d32f (FUN_0103d32f)
- Direct callers observed (2 total, sample): 0x25d7c2 (unnamed), 0x25d883 (FUN_0103d7d1)
- Mnemonic profile (top): movss:24, mov:12, push:10, mulss:8, call:6, xor:4, movaps:4, subss:4, cvtps2pd:4, movsd:4, fstp:4, add:4
- SSE/FPU mnemonics observed: addss, comiss, cvtps2pd, cvttss2si, movsd, movss, mulss, subss
- Stack/frame memory operands: 8
- Image immediates referenced (sample): 0x103cf70, 0x103cf8c, 0x11fd5f8, 0x11fd178, 0x11337d4, 0x11fd5f8, 0x11fd178, 0x11337d4

## Supported behavioral claims
This body a 117-instruction SSE routine with two callers. It loads float globals [0x608fea0]/[0x608fea4]/[0x608fea8]/[0x608feac], compares with comiss, stores a result to [0x12f8de4], calls 0x72e9b and reaches 0x25d32f, with 24 movss and a wide SSE profile. The scout census records 117 decoded instructions and the observed call edges.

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

## Disassembly excerpt (first 32 instructions of 117)
```asm
0103cefa push ebp
0103cefb mov ebp esp
0103cefd push ecx
0103cefe movss xmm1 dword ptr [0x608fea0]
0103cf06 xor eax eax
0103cf08 movss xmm4 dword ptr [0x608fea8]
0103cf10 inc eax
0103cf11 comiss xmm1 xmm4
0103cf14 push ebx
0103cf15 push esi
0103cf16 push edi
0103cf17 mov dword ptr [0x12f8dcc] eax
0103cf1c mov dword ptr [0x12f8dd8] eax
0103cf21 movss xmm3 dword ptr [0x608fea4]
0103cf29 movss xmm2 dword ptr [0x608feac]
0103cf31 movss dword ptr [0x12f8de4] xmm1
0103cf39 movss dword ptr [0x12f8de8] xmm3
0103cf41 movss dword ptr [0x12f8dec] xmm4
0103cf49 movss dword ptr [0x12f8df0] xmm2
0103cf51 jbe 0x103cf70
0103cf53 or dword ptr [0x12f8dcc] 0xffffffff
0103cf5a movaps xmm0 xmm1
0103cf5d movaps xmm1 xmm4
0103cf60 movss dword ptr [0x12f8dec] xmm0
0103cf68 movss dword ptr [0x12f8de4] xmm1
0103cf70 comiss xmm3 xmm2
0103cf73 jbe 0x103cf8c
0103cf75 or dword ptr [0x12f8dd8] 0xffffffff
0103cf7c movss dword ptr [0x12f8de8] xmm2
0103cf84 movss dword ptr [0x12f8df0] xmm3
0103cf8c subss xmm1 dword ptr [0x11fd5f8]
0103cf94 push ecx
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
