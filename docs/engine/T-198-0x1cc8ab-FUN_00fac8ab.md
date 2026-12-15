# FUN_00fac8ab (0x1cc8ab)

- Ticket: T-198
- RVA: `0x1cc8ab` / VA: `0xfac8ab` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 155 bytes, decoded 155 bytes, 49 instructions
- Body SHA256: `88bf63903bd46e6a0099302a715d0f75d0d5ff4c926f3aabd84a213bf73ff625`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-198-0x1cc8ab.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1cc8ab.txt`

<!-- procedure-contracts: 0x1cc8ab -->

## Observed static contract
- Branches: calls_direct:7, calls_indirect:0, jumps_conditional:5, jumps_direct:1, returns:2
- Direct callees observed: 0x1bf1e2 (FUN_00f9f1e2), 0x1ccbfd (FUN_00facbfd), 0x182705 (FUN_00f62705), 0x1bf1e2 (FUN_00f9f1e2), 0x1bf1e2 (FUN_00f9f1e2), 0x33344a (FUN_0111344a), 0x334225 (FUN_01114225)
- Direct callers observed (1 total, sample): 0x1c7d2f (unnamed)
- Mnemonic profile (top): mov:10, push:7, call:7, pop:6, cmp:3, and:3, test:2, js:2, jne:2, ret:2, imul:1, movzx:1
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 0
- Image immediates referenced (sample): 0x123da00, 0xfac944, 0xfac8d7, 0xf9f1e2, 0xfacbfd, 0xf62705, 0xfac944, 0xfac91d

## Supported behavioral claims
This body a 49-instruction flag dispatcher. It reads the global [0x123da00] into esi, exits when it is negative, tests byte [0x129aa29] and on the zero branch pushes ecx, calls the in-family helper 0xf9f1e2 with [0xb65ce18] and a zeroed stack dword. The scout census records 49 decoded instructions, both gates and the call edge.

These claims are static instruction-level observations over the full decoded body, retained
disassembly and scout census. Absolute data references are reported as image-base-relative
addresses; no quoted message or decoded parameter-name text is claimed unless the text itself
is present in the retained evidence. No claim is made about runtime behavior. The shared
helpers named above are identified only by their call edges; their own semantics are not
claimed here.

The twelve bodies form one directly evidenced global-flag conditional family
of BZCC 2.0.185. Most members begin by testing one or more global dwords or
bytes: the seed 0x1cc29f gates on [0x123da00] and [0x12a219c]; 0x1ca27e and
0x1cc8ab also test [0x123da00]; 0x1cb59f and 0x1cc8ab read byte [0x129aa29];
0x1cb59f, 0x1cc946 test [0x129aa0d]; 0x1cb7d3 and 0x1ccaf3 test [0x129b31c];
0x1cbc24 and 0x1cc628 read objects [0x129b320]/[0x129aa58]; 0x1cdac6 reads
[0x129aa00] and sets byte [0x129a9fc]. 0x1cb59f and 0x1cfa31 call the pair
0x111344a/0x111426b with values 0x129b920 and 0x7dca4afd respectively; 0x1cb37f
calls the in-family helper 0xfacbfd; 0x1cc946 calls 0xfaf9de/0xf9e27f/0xfe7695.
All groupings rest on observed call edges, operands and mnemonics from the
retained disassembly and scout census; no runtime game behavior is claimed.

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
00fac8ab push esi
00fac8ac mov esi dword ptr [0x123da00]
00fac8b2 test esi esi
00fac8b4 js 0xfac944
00fac8ba cmp byte ptr [0x129aa29] 0
00fac8c1 jne 0xfac8d7
00fac8c3 push ecx
00fac8c4 mov ecx dword ptr [0xb65ce18]
00fac8ca mov eax esp
00fac8cc and dword ptr [eax] 0
00fac8cf call 0xf9f1e2
00fac8d4 pop ecx
00fac8d5 pop esi
00fac8d6 ret
00fac8d7 call 0xfacbfd
00fac8dc mov eax dword ptr [0x129aa54]
00fac8e1 imul ecx esi 0xf70
00fac8e7 movzx ecx byte ptr [ecx + eax + 0x12]
00fac8ec call 0xf62705
00fac8f1 test eax eax
00fac8f3 js 0xfac944
00fac8f5 shl eax 6
00fac8f8 mov eax dword ptr [eax + 0x129a590]
00fac8fe cmp eax -1
00fac901 je 0xfac91d
00fac903 cmp eax esi
00fac905 jne 0xfac944
00fac907 push ecx
00fac908 mov ecx dword ptr [0xb65ce20]
00fac90e mov eax esp
00fac910 and dword ptr [eax] 0
00fac913 call 0xf9f1e2
```

## Acceptance
The per-RVA result in [T-198 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t198.json) binds this
page, the capture, the exact body and an independent instruction-level review.
`python tools/check_t198.py --record` reproduces the byte, decode, call and page checks; a
structural PASS is not a semantic acceptance. All twelve pages share one boundary gate run at
the batch boundary.

## Limits
No page in this family counts a GPU candidate as accepted semantics; every claim above is
static instruction-level evidence, and no runtime observation supports any statement here.
