# FUN_00fabaef (0x1cbaef)

- Ticket: T-203
- RVA: `0x1cbaef` / VA: `0xfabaef` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 63 bytes, decoded 63 bytes, 19 instructions
- Body SHA256: `e6a8cee33f0fb21935a835466b4e35cec8349cc8d367ec45e3e87003bfb9b016`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-203-0x1cbaef.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1cbaef.txt`

<!-- procedure-contracts: 0x1cbaef -->

## Observed static contract
- Branches: calls_direct:3, calls_indirect:0, jumps_conditional:2, jumps_direct:0, returns:1
- Direct callees observed: 0x326e78 (FUN_01106e78), 0x32db91 (FUN_0110db91), 0x32083c (FUN_0110083c)
- Direct callers observed (2 total, sample): 0x1c794d (unnamed), 0x1c7a32 (unnamed)
- Mnemonic profile (top): push:5, mov:5, call:3, test:1, je:1, cmp:1, jne:1, pop:1, ret:1
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 0
- Image immediates referenced (sample): 0x11b03fc, 0x1106e78, 0xfabb2c, 0xfabb1f, 0x110db91, 0x110083c

## Supported behavioral claims
This body a 19-instruction string-lookup helper. It pushes 0 and the string pointer 0x11b03fc to 0x1106e78, reads the singleton [0x12a2ec0], tests its byte +0xda to select between [0xb65cd14] and [0xb65cd18], and calls 0x110db91 with that result. The scout census records 19 decoded instructions, the byte gate and the two call edges.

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

## Disassembly excerpt (first 32 instructions of 19)
```asm
00fabaef push esi
00fabaf0 push 0
00fabaf2 push 0x11b03fc
00fabaf7 call 0x1106e78
00fabafc mov esi eax
00fabafe test esi esi
00fabb00 je 0xfabb2c
00fabb02 mov ecx dword ptr [0x12a2ec0]
00fabb08 push 1
00fabb0a cmp byte ptr [ecx + 0xda] 0
00fabb11 mov ecx dword ptr [0xb65cd14]
00fabb17 jne 0xfabb1f
00fabb19 mov ecx dword ptr [0xb65cd18]
00fabb1f call 0x110db91
00fabb24 push eax
00fabb25 mov ecx esi
00fabb27 call 0x110083c
00fabb2c pop esi
00fabb2d ret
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
