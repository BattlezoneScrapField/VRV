# FUN_00f7f8da (0x19f8da)

- Ticket: T-202
- RVA: `0x19f8da` / VA: `0xf7f8da` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 112 bytes, decoded 112 bytes, 39 instructions
- Body SHA256: `01e1ce4d4a640f0a5b1c06a9c08f0734ce22e9e079cb043137e43b4a872e733d`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-202-0x19f8da.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x19f8da.txt`

<!-- procedure-contracts: 0x19f8da -->

## Observed static contract
- Branches: calls_direct:2, calls_indirect:0, jumps_conditional:2, jumps_direct:0, returns:1
- Direct callees observed: 0x3339d5 (FUN_011139d5), 0x19f99c (FUN_00f7f99c)
- Direct callers observed (6 total, sample): 0x19c397 (FUN_00f7c1f0), 0x19c671 (FUN_00f7c4d4), 0x19cc7e (FUN_00f7c7d5), 0x19d93a (FUN_00f7d438), 0x19dad7 (FUN_00f7d438), 0x19de7b (FUN_00f7dd38)
- Mnemonic profile (top): mov:6, push:4, movss:4, xor:3, comiss:3, seta:3, test:2, je:2, call:2, pop:2, add:2, movaps:1
- SSE/FPU mnemonics observed: comiss, movss
- Stack/frame memory operands: 2
- Image immediates referenced (sample): 0xf7f8f9, 0x11139d5, 0xf7f947, 0xf7f99c, 0x11fd1d4, 0x11fd1a0

## Supported behavioral claims
This body a 39-instruction float comparison helper structurally parallel to 0x19f86a. It saves xmm2, tests edx and esi, calls 0x11139d5 and the shared helper 0x19f99c with edx=2, and uses comiss/seta against [0x11fd1d4]. The scout census records 39 decoded instructions, three comiss/seta pairs and the two call edges.

These claims are static instruction-level observations over the full decoded body, retained
disassembly and scout census. Absolute data references are reported as image-base-relative
addresses; no quoted message or decoded parameter-name text is claimed unless the text itself
is present in the retained evidence. No claim is made about runtime behavior. The shared
helpers named above are identified only by their call edges; their own semantics are not
claimed here.

The twelve bodies form one directly evidenced cookie-framed state and
flag-bit manipulation family of BZCC 2.0.185. Its seed is the 8-instruction
shared flag helper 0x19f99c, which clears bits in [object+0x118] using the mask
[0x126ed74] and the table [edx*4+0x126edb8]; 0x19bf65, 0x19c1f0, 0x19c4d4,
0x19cdfb and 0x19dd38 call it repeatedly and share the helpers 0x1113a08,
0xf36c88, 0xf31553, 0xdec1e0 and 0xf7f94a. The pair 0x19f86a/0x19f8da are
float comparators calling 0x11139d5 and the flag helper, using comiss/seta
against [0x11fd1d4]. 0x1a05c7, 0x1a086c and 0x1a1966 form a second cluster
sharing 0xf4a8b3, 0x110dd81, 0xf4aad6, 0xf4ace9 and 0xf4a9f8; 0x1a145e is a
bulk routine with repeated memset and stosd. All groupings rest on observed
call edges, operands and mnemonics from the retained disassembly and scout
census; no runtime game behavior is claimed.

## Unknowns
- The internal structure layouts and exact argument types are not established from bytes
  alone; only observed operands and call targets are reported.
- No stack layout, calling-convention detail beyond observed operands, or return-value
  contract is inferred where the disassembly does not show it.
- Several absolute data references (jump tables, pointer tables) are not readable text;
  they remain as addresses only and carry no quoted message.
- No runtime observation, allocation-size semantic or GPU/runtime equivalence is claimed.

## Disassembly excerpt (first 32 instructions of 39)
```asm
00f7f8da push ebp
00f7f8db mov ebp esp
00f7f8dd push ecx
00f7f8de movaps xmm1 xmm2
00f7f8e1 movss dword ptr [ebp - 4] xmm1
00f7f8e6 push esi
00f7f8e7 mov esi ecx
00f7f8e9 test edx edx
00f7f8eb je 0xf7f8f9
00f7f8ed mov ecx edx
00f7f8ef call 0x11139d5
00f7f8f4 movss xmm1 dword ptr [ebp - 4]
00f7f8f9 test esi esi
00f7f8fb je 0xf7f947
00f7f8fd push 2
00f7f8ff pop edx
00f7f900 mov ecx esi
00f7f902 call 0xf7f99c
00f7f907 movss xmm0 dword ptr [0x11fd1d4]
00f7f90f xor ecx ecx
00f7f911 comiss xmm0 xmm1
00f7f914 movss xmm0 dword ptr [0x11fd1a0]
00f7f91c seta cl
00f7f91f xor eax eax
00f7f921 comiss xmm0 xmm1
00f7f924 xorps xmm0 xmm0
00f7f927 seta al
00f7f92a add ecx eax
00f7f92c xor eax eax
00f7f92e comiss xmm0 xmm1
00f7f931 seta al
00f7f934 add ecx eax
```

## Acceptance
The per-RVA result in [T-202 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t202.json) binds this
page, the capture, the exact body and an independent instruction-level review.
`python tools/check_t202.py --record` reproduces the byte, decode, call and page checks; a
structural PASS is not a semantic acceptance. All twelve pages share one boundary gate run at
the batch boundary.

## Limits
No page in this family counts a GPU candidate as accepted semantics; every claim above is
static instruction-level evidence, and no runtime observation supports any statement here.
