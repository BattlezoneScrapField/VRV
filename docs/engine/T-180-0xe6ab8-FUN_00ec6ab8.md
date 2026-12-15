# FUN_00ec6ab8 (0xe6ab8)

- Ticket: T-180
- RVA: `0xe6ab8` / VA: `0xec6ab8` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 64 bytes, decoded 64 bytes, 17 instructions
- Body SHA256: `63ad5c1e11be634d076a99c57b344570063be492b2699ac9d5c664796e6fcc19`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-180-0xe6ab8.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xe6ab8.txt`

<!-- procedure-contracts: 0xe6ab8 -->

## Observed static contract
- Branches: calls_direct:5, calls_indirect:0, jumps_conditional:0, jumps_direct:0, returns:1
- Direct callees observed: 0x739f5 (__EH_prolog3), 0xa1910 (FUN_00e81910), 0x11409 (FUN_00df1409), 0xe3ee5 (FUN_00ec3ee5), 0x739be (__EH_epilog3)
- Direct callers observed (51 total, sample): 0xa7df4 (FUN_00e87dea), 0xa8c4e (unnamed), 0xa95b8 (unnamed), 0xa9613 (unnamed), 0xa9bea (unnamed), 0xa9c45 (unnamed)
- Mnemonic profile (top): mov:6, call:5, push:2, and:2, lea:1, ret:1
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 2
- Image immediates referenced (sample): 0x111f325, 0xe539f5, 0xe81910, 0x118f6e0, 0xdf1409, 0xec3ee5, 0xe539be

## Supported behavioral claims
This body a 17-instruction interface initializer. It logs token 0x111f325, calls 0xe81910 with zero, stores 0x118f6e0 into [esi], calls 0xdf1409 on esi + 0xa0 and 0xec3ee5 on esi, and clears [esi + 0x14]. The scout census records 5 direct call sites and no observed callers.

These claims are static instruction-level observations over the full decoded body, retained
disassembly and scout census. No literal string is quoted: the absolute data references in
this family did not resolve to readable NUL-terminated text in this capture, so every claim
rests on decoded operands, call targets and mnemonics only. No claim is made about behavior
at runtime. The shared helpers named above are only identified by their call edges; their
own semantics are not claimed here.

The twelve bodies form a directly observed interface-action object and selection-mask family. Five small wrappers 0xe4c8f, 0xe4cd4, 0xe4d1f, 0xe5918 and 0xe595c allocate 0x158-byte objects through 0x110c613 with distinct class pointers, zero them via 0xe5458d and call their own constructors. Two initializers 0xe6ab8 and 0xe6bc0 share 0xe81910, 0xdf1409 and 0xec3ee5, with 0xe6bc0 adding field copies from [ebx + 0x478]. The dispatcher 0xe4f28 calls the in-set helpers 0xe595c, 0xe4d1f and 0xe5918 and performs virtual dispatch; 0xe50eb applies float bounds with comiss before virtual calls. The selection routines 0xe5d58, 0xe882e and 0xe9679 walk mask arrays at [object + 0xac] bounded by [object + 0xa8], resolving entries with 0xf14818 and 0xf146cb and reporting through virtuals. All groupings rest on observed call edges, operands and mnemonics from the retained disassembly and scout census, with no runtime game behavior claimed.

## Unknowns
- The internal structure layouts and exact argument types are not established from bytes
  alone; only observed operands and call targets are reported.
- No stack layout, calling-convention detail beyond observed operands, or return-value
  contract is inferred where the disassembly does not show it.
- The absolute data references could not be read as text; no message or file tag is claimed.
- No runtime observation, allocation-size semantic or GPU/runtime equivalence is claimed.

## Disassembly excerpt (first 32 instructions of 17)
```asm
00ec6ab8 push 4
00ec6aba mov eax 0x111f325
00ec6abf call 0xe539f5
00ec6ac4 mov esi ecx
00ec6ac6 mov dword ptr [ebp - 0x10] esi
00ec6ac9 push 0
00ec6acb call 0xe81910
00ec6ad0 and dword ptr [ebp - 4] 0
00ec6ad4 lea ecx [esi + 0xa0]
00ec6ada mov dword ptr [esi] 0x118f6e0
00ec6ae0 call 0xdf1409
00ec6ae5 mov ecx esi
00ec6ae7 call 0xec3ee5
00ec6aec and dword ptr [esi + 0x14] 0
00ec6af0 mov eax esi
00ec6af2 call 0xe539be
00ec6af7 ret
```

## Acceptance
The per-RVA result in [T-180 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t180.json) binds this
page, the capture, the exact body and an independent instruction-level review.
`python tools/check_t180.py --record` reproduces the byte, decode, call and page checks; a
structural PASS is not a semantic acceptance. All twelve pages share one boundary gate run at
the batch boundary.

## Limits
No page in this family counts a GPU candidate as accepted semantics; every claim above is
static instruction-level evidence, and no runtime observation supports any statement here.
