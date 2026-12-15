# FUN_00fa65ca (0x1c65ca)

- Ticket: T-203
- RVA: `0x1c65ca` / VA: `0xfa65ca` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 361 bytes, decoded 361 bytes, 113 instructions
- Body SHA256: `0a9c8de2c945c657f53115aa6711925cbc93a11a050e597b9220c4043f5660af`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-203-0x1c65ca.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1c65ca.txt`

<!-- procedure-contracts: 0x1c65ca -->

## Observed static contract
- Branches: calls_direct:15, calls_indirect:3, jumps_conditional:10, jumps_direct:0, returns:1
- Direct callees observed: 0x338d38 (__EH_prolog3_GS_align), 0x7458d (memset), 0x333966 (FUN_01113966), 0x318f71 (FUN_010f8f71), 0x318e53 (FUN_010f8e53), 0x21db72 (FUN_00ffdb72), 0x16406 (FUN_00df6406), 0x32db91 (FUN_0110db91)
- Direct callers observed (4 total, sample): 0x1c9e78 (FUN_00fa9df9), 0x1cbce2 (FUN_00fabc24), 0x1cbe52 (FUN_00fabde1), 0x1cf80f (FUN_00faf7e9)
- Mnemonic profile (top): mov:28, push:19, call:18, lea:11, cmp:7, je:5, test:5, add:3, xor:3, jb:3, inc:2, and:2
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 21
- Image immediates referenced (sample): 0x11243c4, 0x1118d38, 0xfa6728, 0xfa6728, 0xe5458d, 0x1113966, 0x10f8f71, 0xfa6636

## Supported behavioral claims
This body a 113-instruction SEH-framed initializer entered with __EH_prolog3_GS_align. It zeroes a 0x70-byte local with memset, checks the byte [0x160c800] and the pointer [0x129a9b4], then sets up a 0x40-byte local and calls the helpers 0x1113966, 0x10f8f71, 0x10f8e53, 0xffdb72, 0xdf6406, 0x110db91, 0x10f8e7e, 0xdf20ed, 0x1113987, 0x10f868b and 0x10f8847. The scout census records 113 decoded instructions and 15 call sites; no message text is quoted.

These claims are static instruction-level observations over the full decoded body, retained
disassembly and scout census. Absolute data references are reported as image-base-relative
addresses; no quoted message or decoded parameter-name text is claimed unless the text itself
is present in the retained evidence. No claim is made about runtime behavior. The shared
helpers named above are identified only by their call edges; their own semantics are not
claimed here.

The twelve bodies form one directly evidenced string/state registry and
global-initialization family of BZCC 2.0.185. The shared string-lookup routine
0x1106e78 is called by 0x1c7005, 0x1c81a4, 0x1c835c, 0x1c8bed, 0x1ca22e,
0x1cbaef and the bulk initializer 0x1cbe85, which stores results into the
global slots [0x129aa00]/[0x129a988]/[0x129a9a4] and adjacent addresses using
the pointers 0x11afce0/0x11af870/0x11afcf8/0x11afd24. 0x1c7005 reaches the
in-family helpers 0xfa81a4 and 0xfac29f; 0x1c81a4 reaches 0xfaa22e; 0x1c835c
reaches 0xfa8bed; and 0x1cbde1 calls 0xfa65ca and 0xfabe85. The 0x10f8exx
helper cluster is shared by 0x1c65ca and 0x1c9fba. All groupings rest on
observed call edges, operands and mnemonics from the retained disassembly and
scout census; no runtime game behavior is claimed.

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
00fa65ca push 8
00fa65cc push 0x70
00fa65ce mov eax 0x11243c4
00fa65d3 call 0x1118d38
00fa65d8 cmp byte ptr [0x160c800] 0
00fa65df mov esi dword ptr [0x129a9b4]
00fa65e5 je 0xfa6728
00fa65eb test esi esi
00fa65ed je 0xfa6728
00fa65f3 push 0x40
00fa65f5 lea eax [ebp - 0x58]
00fa65f8 push 0
00fa65fa push eax
00fa65fb call 0xe5458d
00fa6600 add esp 0xc
00fa6603 lea ecx [esi + 0x3e0]
00fa6609 call 0x1113966
00fa660e mov edi eax
00fa6610 mov ecx esi
00fa6612 lea eax [ebp - 0x74]
00fa6615 mov dword ptr [ebp - 0x7c] edi
00fa6618 push eax
00fa6619 call 0x10f8f71
00fa661e test al al
00fa6620 je 0xfa6636
00fa6622 push -1
00fa6624 push dword ptr [ebp - 0x74]
00fa6627 lea eax [ebp - 0x58]
00fa662a push 0x40
00fa662c push eax
00fa662d call dword ptr [0x1133958]
00fa6633 add esp 0x10
```

## Acceptance
The per-RVA result in [T-203 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t203.json) binds this
page, the capture, the exact body and an independent instruction-level review.
`python tools/check_t203.py --record` reproduces the byte, decode, call and page checks; a
structural PASS is not a semantic acceptance. All twelve pages share one boundary gate run at
the batch boundary.

## Limits
No page in this family counts a GPU candidate as accepted semantics; every claim above is
static instruction-level evidence, and no runtime observation supports any statement here.
