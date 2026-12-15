# FUN_0109aeb0 (0x2baeb0)

- Ticket: T-210
- RVA: `0x2baeb0` / VA: `0x109aeb0` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 608 bytes, decoded 608 bytes, 114 instructions
- Body SHA256: `f7974f1943a1dee9825c783b157c44b387970f43ca2e85ebd1c161aea8557bbc`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-210-0x2baeb0.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x2baeb0.txt`

<!-- procedure-contracts: 0x2baeb0 -->

## Observed static contract
- Branches: calls_direct:11, calls_indirect:0, jumps_conditional:0, jumps_direct:0, returns:1
- Direct callees observed: 0x7458d (memset), 0x7458d (memset), 0x7458d (memset), 0x7458d (memset), 0x7458d (memset), 0x2b6690 (FUN_01096690), 0x7458d (memset), 0x7458d (memset)
- Direct callers observed (1 total, sample): 0x2bc820 (FUN_0109c6c0)
- Mnemonic profile (top): mov:43, push:30, call:11, lea:9, add:9, movss:3, pop:3, xorps:2, movq:2, movups:1, ret:1
- SSE/FPU mnemonics observed: movss
- Stack/frame memory operands: 0
- Image immediates referenced (sample): 0xe5458d, 0xe5458d, 0xe5458d, 0xe5458d, 0xe5458d, 0x1096690, 0xe5458d, 0xe5458d

## Supported behavioral claims
This body a 114-instruction initializer using ten memset calls. It zeroes a 0x60-byte region at [edi+0x408] and the fields [edi+0x150], [edi+0x5be], [edi+0x3cc] and [edi+0x3d0], then calls 0x1096690 and the in-family 0x109e180. The scout census records 114 decoded instructions, ten memset calls and the 11 call sites.

These claims are static instruction-level observations over the full decoded body, retained
disassembly and scout census. Absolute data references are reported as image-base-relative
addresses; no quoted message or decoded parameter-name text is claimed unless the text itself
is present in the retained evidence. No claim is made about runtime behavior. The shared
helpers named above are identified only by their call edges; their own semantics are not
claimed here.

The twelve bodies form one directly evidenced SSE math and vector-initializer
family of BZCC 2.0.185. The shared helper 0x109cc50 is called by 0x2bb2a0,
0x2bb4b0, 0x2bdae0, 0x2be0b0 and 0x2be180; 0x109e180 is reached by 0x2baeb0
and 0x2bb2a0. The SSE group uses movd/cvtdq2ps, mulss/divss, ucomiss/lahf and
the libm tanf/atanf routines with the integer constants [0x65ee494]/[0x65ee498].
0x2baeb0 and 0x2c1520 are memset-heavy initializers, and 0x2c1ee0 allocates a
0xec-byte object. All groupings rest on observed call edges, operands and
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

## Disassembly excerpt (first 32 instructions of 114)
```asm
0109aeb0 push ecx
0109aeb1 push esi
0109aeb2 push edi
0109aeb3 mov edi ecx
0109aeb5 push 0x60
0109aeb7 push 0
0109aeb9 lea eax [edi + 0x408]
0109aebf mov dword ptr [edi + 0x150] 0
0109aec9 push eax
0109aeca mov byte ptr [edi + 0x5be] 0
0109aed1 mov dword ptr [edi + 0x3cc] 0
0109aedb mov dword ptr [edi + 0x3d0] 0
0109aee5 mov dword ptr [edi + 0x3c8] 0
0109aeef mov dword ptr [edi + 0x3d4] 0
0109aef9 mov dword ptr [edi + 0x3d8] 0
0109af03 mov dword ptr [edi + 0x3dc] 0
0109af0d mov dword ptr [edi + 0x3e0] 0x3faaaaab
0109af17 mov dword ptr [edi + 0x3ec] 0
0109af21 mov dword ptr [edi + 0x3e8] 0
0109af2b mov dword ptr [edi + 0x3e4] 0
0109af35 mov dword ptr [edi + 0x3f8] 0
0109af3f mov dword ptr [edi + 0x3f4] 0
0109af49 mov dword ptr [edi + 0x3f0] 0
0109af53 mov dword ptr [edi + 0x3fc] 0
0109af5d mov dword ptr [edi + 0x404] 0
0109af67 mov dword ptr [edi + 0x400] 0
0109af71 call 0xe5458d
0109af76 add esp 0xc
0109af79 lea eax [edi + 0x4c8]
0109af7f push 0x3c
0109af81 push 0
0109af83 push eax
```

## Acceptance
The per-RVA result in [T-210 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t210.json) binds this
page, the capture, the exact body and an independent instruction-level review.
`python tools/check_t210.py --record` reproduces the byte, decode, call and page checks; a
structural PASS is not a semantic acceptance. All twelve pages share one boundary gate run at
the batch boundary.

## Limits
No page in this family counts a GPU candidate as accepted semantics; every claim above is
static instruction-level evidence, and no runtime observation supports any statement here.
