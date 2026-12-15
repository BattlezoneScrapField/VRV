# FUN_00f7cdfb (0x19cdfb)

- Ticket: T-202
- RVA: `0x19cdfb` / VA: `0xf7cdfb` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 447 bytes, decoded 447 bytes, 129 instructions
- Body SHA256: `0023e0f6b31dd8698feb7836d650c13ded8a234c1cf9764fc42e9617574f6a16`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-202-0x19cdfb.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x19cdfb.txt`

<!-- procedure-contracts: 0x19cdfb -->

## Observed static contract
- Branches: calls_direct:17, calls_indirect:1, jumps_conditional:3, jumps_direct:1, returns:1
- Direct callees observed: 0x156c88 (FUN_00f36c88), 0x151553 (FUN_00f31553), 0x19f99c (FUN_00f7f99c), 0x19f99c (FUN_00f7f99c), 0x19f99c (FUN_00f7f99c), 0x19f99c (FUN_00f7f99c), 0x19f99c (FUN_00f7f99c), 0x19f99c (FUN_00f7f99c)
- Direct callers observed (1 total, sample): 0x19fe4c (FUN_00f7fd01)
- Mnemonic profile (top): mov:41, call:18, push:15, pop:7, add:6, lea:5, movss:4, movsd:4, xor:3, subss:3, mulss:3, test:2
- SSE/FPU mnemonics observed: addsd, addss, cvtps2pd, movsd, movss, mulss, subsd, subss
- Stack/frame memory operands: 16
- Image immediates referenced (sample): 0x123c034, 0x123d72c, 0xf36c88, 0xf7cf78, 0xf31553, 0xf7f99c, 0xf7f99c, 0xf7f99c

## Supported behavioral claims
This body a 129-instruction cookie-framed routine with 18 call sites. It calls 0xf36c88 and 0xf31553, makes nine calls to the shared flag helper 0x19f99c, then 0x1113a08, 0xdec1e0 and 0xf7f94a before __security_check_cookie; four movss reads are recorded. The scout census records 129 decoded instructions and the full call census.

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

## Disassembly excerpt (first 32 instructions of 129)
```asm
00f7cdfb push ebp
00f7cdfc mov ebp esp
00f7cdfe sub esp 0x5c
00f7ce01 mov eax dword ptr [0x123c034]
00f7ce06 xor eax ebp
00f7ce08 mov dword ptr [ebp - 4] eax
00f7ce0b push ebx
00f7ce0c push esi
00f7ce0d push edi
00f7ce0e imul edi dword ptr [0x123d72c] 0x2c
00f7ce15 mov esi 0x160777c
00f7ce1a mov dword ptr [ebp - 0x5c] ecx
00f7ce1d add edi 0x128a0f0
00f7ce23 mov eax dword ptr [edi]
00f7ce25 mov ecx eax
00f7ce27 mov dword ptr [ebp - 0x54] eax
00f7ce2a call 0xf36c88
00f7ce2f xor ecx ecx
00f7ce31 mov dword ptr [ebp - 0x4c] eax
00f7ce34 mov dword ptr [esi + 0x60] ecx
00f7ce37 lea ebx [esi - 0xc]
00f7ce3a test eax eax
00f7ce3c je 0xf7cf78
00f7ce42 mov ecx dword ptr [ebp - 0x5c]
00f7ce45 mov dword ptr [esi + 0x64] ecx
00f7ce48 mov ecx dword ptr [ebp - 0x54]
00f7ce4b mov dword ptr [esi + 0x68] ecx
00f7ce4e mov ecx eax
00f7ce50 mov dword ptr [esi + 0x5c] 2
00f7ce57 call 0xf31553
00f7ce5c and dword ptr [esi + 0x74] 0
00f7ce60 add eax 0x30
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
