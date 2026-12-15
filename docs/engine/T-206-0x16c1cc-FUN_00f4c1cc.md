# FUN_00f4c1cc (0x16c1cc)

- Ticket: T-206
- RVA: `0x16c1cc` / VA: `0xf4c1cc` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 473 bytes, decoded 473 bytes, 113 instructions
- Body SHA256: `01598aa8e4301894734552450c7145d0f34b26765cf2c0d77c6ffcb2ceada48c`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-206-0x16c1cc.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x16c1cc.txt`

<!-- procedure-contracts: 0x16c1cc -->

## Observed static contract
- Branches: calls_direct:7, calls_indirect:2, jumps_conditional:8, jumps_direct:0, returns:1
- Direct callees observed: 0x222cc5 (FUN_01002cc5), 0x32dd81 (FUN_0110dd81), 0x2b9c50 (FUN_01099c50), 0x16d79a (FUN_00f4d79a), 0x238dd1 (FUN_01018dd1), 0x17c507 (FUN_00f5c507), 0x72e4c (__security_check_cookie)
- Direct callers observed (0 total, sample): none observed
- Mnemonic profile (top): mov:29, push:14, call:9, movss:8, pop:6, movaps:5, xor:4, je:4, test:4, movups:4, cmp:3, and:2
- SSE/FPU mnemonics observed: comiss, cvtps2pd, movsd, movss, subss
- Stack/frame memory operands: 14
- Image immediates referenced (sample): 0x123c034, 0x1002cc5, 0xf4c2a4, 0xf4c238, 0x11a2570, 0x11a25d4, 0x110dd81, 0x1099c50

## Supported behavioral claims
This body a 113-instruction 16-byte-aligned cookie-framed routine with a 0x58-byte stack. It reads the global [0x12a8e18] into ecx and [esi+0x478] into edi, uses eight movss and five movaps operations, and calls 0x1002cc5, 0x110dd81, 0x1099c50, 0xf4d79a, 0x1018dd1 and 0xf5c507 before __security_check_cookie. The scout census records 113 decoded instructions and the seven call edges.

These claims are static instruction-level observations over the full decoded body, retained
disassembly and scout census. Absolute data references are reported as image-base-relative
addresses; no quoted message or decoded parameter-name text is claimed unless the text itself
is present in the retained evidence. No claim is made about runtime behavior. The shared
helpers named above are identified only by their call edges; their own semantics are not
claimed here.

The twelve bodies form one directly evidenced singleton-state and SSE
float-field family of BZCC 2.0.185. The resolver 0x110dd81 is shared by seven
members; the pair 0x16902d/0x16a9f8 share 0xdfe17b and 0xdfe3ed, while 0x16a22a
repeats the 0xdfe2dd/0xdf21d8 pattern. The SSE group 0x1687f7, 0x16c1cc and
0x16e885 load float fields with movss/movaps and reach 0x1099c50 or 0xf22660.
0x16809c gates on the singleton [0x12a2ec0]+0x8bc; 0x16d2e5 and 0x168ef2 use
memset and the 0xed3axx helper cluster. All groupings rest on observed call
edges, operands and mnemonics from the retained disassembly and scout census;
no runtime game behavior is claimed.

## Unknowns
- The internal structure layouts and exact argument types are not established from bytes
  alone; only observed operands and call targets are reported.
- No stack layout, calling-convention detail beyond observed operands, or return-value
  contract is inferred where the disassembly does not show it.
- Several absolute data references (jump tables, pointer tables) are not readable text;
  they remain as addresses only and carry no quoted message.
- No runtime observation, allocation-size semantic or GPU/runtime equivalence is claimed.

## Disassembly excerpt (first 32 instructions of 113)
```asm
00f4c1cc push ebp
00f4c1cd mov ebp esp
00f4c1cf and esp 0xfffffff0
00f4c1d2 sub esp 0x58
00f4c1d5 mov eax dword ptr [0x123c034]
00f4c1da xor eax esp
00f4c1dc mov dword ptr [esp + 0x54] eax
00f4c1e0 push esi
00f4c1e1 mov esi ecx
00f4c1e3 mov ecx dword ptr [0x12a8e18]
00f4c1e9 push edi
00f4c1ea mov edi dword ptr [esi + 0x478]
00f4c1f0 mov dword ptr [esp + 8] edi
00f4c1f4 call 0x1002cc5
00f4c1f9 cmp byte ptr [esi + 0x89a] 0
00f4c200 movss dword ptr [esp + 0xc] xmm0
00f4c206 je 0xf4c2a4
00f4c20c mov ecx dword ptr [esi + 0x47c]
00f4c212 mov word ptr [esi + 0x89a] 0
00f4c21b mov eax dword ptr [edi + 0x3c18]
00f4c221 mov dword ptr [esi + 0x894] eax
00f4c227 test ecx ecx
00f4c229 je 0xf4c238
00f4c22b mov eax dword ptr [ecx]
00f4c22d push 1
00f4c22f call dword ptr [eax]
00f4c231 and dword ptr [esi + 0x47c] 0
00f4c238 xor eax eax
00f4c23a lea edi [esi + 0x710]
00f4c240 push 6
00f4c242 pop ecx
00f4c243 rep stosd dword ptr es:[edi] eax
```

## Acceptance
The per-RVA result in [T-206 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t206.json) binds this
page, the capture, the exact body and an independent instruction-level review.
`python tools/check_t206.py --record` reproduces the byte, decode, call and page checks; a
structural PASS is not a semantic acceptance. All twelve pages share one boundary gate run at
the batch boundary.

## Limits
No page in this family counts a GPU candidate as accepted semantics; every claim above is
static instruction-level evidence, and no runtime observation supports any statement here.
