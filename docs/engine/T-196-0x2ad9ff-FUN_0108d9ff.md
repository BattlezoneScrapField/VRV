# FUN_0108d9ff (0x2ad9ff)

- Ticket: T-196
- RVA: `0x2ad9ff` / VA: `0x108d9ff` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 610 bytes, decoded 610 bytes, 198 instructions
- Body SHA256: `51610eebbdfd2123f33981d76bc7878974b77d164f01a6a2ade011a330bc0d6a`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-196-0x2ad9ff.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x2ad9ff.txt`

<!-- procedure-contracts: 0x2ad9ff -->

## Observed static contract
- Branches: calls_direct:12, calls_indirect:2, jumps_conditional:9, jumps_direct:2, returns:1
- Direct callees observed: 0x2adfc9 (FUN_0108dfc9), 0x2ae020 (FUN_0108e020), 0x2acf4f (FUN_0108cf4f), 0x73ae0 (__alloca_probe_16), 0x2ad322 (FUN_0108d322), 0x4acf9 (FUN_00e2acf9), 0x2ad041 (FUN_0108d041), 0x2ad27a (FUN_0108d27a)
- Direct callers observed (1 total, sample): 0x2af836 (FUN_0108f666)
- Mnemonic profile (top): mov:86, push:23, call:14, add:8, cmp:8, xor:7, lea:7, shr:5, inc:5, sub:4, shl:3, pop:3
- SSE/FPU mnemonics observed: addsd, movsd
- Stack/frame memory operands: 46
- Image immediates referenced (sample): 0x123c034, 0x108dfc9, 0x108e020, 0x108cf4f, 0x108da8b, 0xe53ae0, 0x108daa7, 0x11cbdb8

## Supported behavioral claims
This body a 198-instruction cookie-framed object initializer and the seed of this family. It takes ebx=[ebp+8] and edi=ecx, sets [ebx+0x14]=1 and calls the in-family helper 0x108dfc9 before further setup under cookie [ebp-8]. The scout census records 198 decoded instructions, the call edges and the branch profile.

These claims are static instruction-level observations over the full decoded body, retained
disassembly and scout census. Absolute data references are reported as image-base-relative
addresses; no quoted message or decoded parameter-name text is claimed unless the text itself
is present in the retained evidence. No claim is made about runtime behavior. The shared
helpers named above are identified only by their call edges; their own semantics are not
claimed here.

The twelve bodies form one directly evidenced record/string construction
family of BZCC 2.0.185. The seed 0x2ad9ff sets [ebx+0x14]=1 and calls the helper
0x108dfc9. Several members allocate or initialize records: 0x2aa902 allocates
0xc bytes through 0xe539f5 with source constant 0x112b765; 0x2ad66a calls the
in-family allocator 0x108d322 and stores stack arguments into +0x28/+0x2c and
zeros +0x44/+0x18/+0x30/+0x34; 0x2ad751 calls the initializer 0x108d66a;
0x2adca1 range-checks a 0x20-byte input before calling 0x108d322. 0x2ad4b8 scans
a NUL-terminated table at [edi+0xf00]/[edi+0xf04] and 0x2ae2b6 iterates a 0x8a8
table bounded by [edi+0x8ac]. 0x2ab54c and 0x2b08d3 are SEH-framed routines with
handlers 0x112b83c/0x112bb11. 0x2ae070 runs a loop bounded by 0x3e8; 0x2af666
dispatches on a selector bounded by 7; 0x2ad83f converts a stack string.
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

## Disassembly excerpt (first 32 instructions of 198)
```asm
0108d9ff push ebp
0108da00 mov ebp esp
0108da02 sub esp 0x38
0108da05 mov eax dword ptr [0x123c034]
0108da0a xor eax ebp
0108da0c mov dword ptr [ebp - 8] eax
0108da0f push ebx
0108da10 mov ebx dword ptr [ebp + 8]
0108da13 push esi
0108da14 push edi
0108da15 push ebx
0108da16 mov edi ecx
0108da18 mov dword ptr [ebx + 0x14] 1
0108da1f call 0x108dfc9
0108da24 add eax 7
0108da27 shr eax 3
0108da2a mov dword ptr [ebp - 0x38] eax
0108da2d mov eax dword ptr [ebx + 0x18]
0108da30 add eax 7
0108da33 shr eax 3
0108da36 mov dword ptr [ebp - 0x18] eax
0108da39 call 0x108e020
0108da3e mov ecx edi
0108da40 lea esi [eax + 7]
0108da43 shr esi 3
0108da46 call 0x108cf4f
0108da4b mov ecx eax
0108da4d xor edx edx
0108da4f mov eax dword ptr [ebp - 0x18]
0108da52 sub ecx esi
0108da54 dec eax
0108da55 mov dword ptr [ebp - 0x20] ecx
```

## Acceptance
The per-RVA result in [T-196 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t196.json) binds this
page, the capture, the exact body and an independent instruction-level review.
`python tools/check_t196.py --record` reproduces the byte, decode, call and page checks; a
structural PASS is not a semantic acceptance. All twelve pages share one boundary gate run at
the batch boundary.

## Limits
No page in this family counts a GPU candidate as accepted semantics; every claim above is
static instruction-level evidence, and no runtime observation supports any statement here.
