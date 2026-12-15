# FUN_00faa22e (0x1ca22e)

- Ticket: T-203
- RVA: `0x1ca22e` / VA: `0xfaa22e` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 80 bytes, decoded 80 bytes, 25 instructions
- Body SHA256: `a0984f1fb844ceca95e20b2280693477ad358a88f0787def76ab8b21a48ca010`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-203-0x1ca22e.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1ca22e.txt`

<!-- procedure-contracts: 0x1ca22e -->

## Observed static contract
- Branches: calls_direct:1, calls_indirect:2, jumps_conditional:3, jumps_direct:1, returns:1
- Direct callees observed: 0x326e78 (FUN_01106e78)
- Direct callers observed (7 total, sample): 0x1c834e (FUN_00fa81a4), 0x1c8512 (FUN_00fa835c), 0x1c913c (FUN_00fa8c86), 0x1c951b (FUN_00fa8c86), 0x1ca834 (FUN_00faa792), 0x1caf60 (FUN_00faa792)
- Mnemonic profile (top): mov:6, push:4, call:3, test:2, je:2, cmp:2, cmovne:1, jmp:1, add:1, jl:1, pop:1, ret:1
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 0
- Image immediates referenced (sample): 0x11b1240, 0x1106e78, 0xfaa271, 0xfaa26e, 0xfaa271, 0x11b124c, 0xfaa24d

## Supported behavioral claims
This body a 25-instruction global-selector helper. It selects between [0xb673b1c] and [0x129b31c] with cmovne based on cl, writes cl to [0x129a617], stores the selection to [0xb673b1c], pushes the string pointer [0x11b1240] to 0x1106e78 and calls it again with the result. The scout census records 25 decoded instructions, the cmovne selection and the one call edge.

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

## Disassembly excerpt (first 32 instructions of 25)
```asm
00faa22e mov eax dword ptr [0xb673b1c]
00faa233 test cl cl
00faa235 push esi
00faa236 cmovne eax dword ptr [0x129b31c]
00faa23d mov esi 0x11b1240
00faa242 mov byte ptr [0x129a617] cl
00faa248 mov dword ptr [0xb673b1c] eax
00faa24d push 0
00faa24f push dword ptr [esi]
00faa251 call 0x1106e78
00faa256 test eax eax
00faa258 je 0xfaa271
00faa25a cmp byte ptr [0x129a617] 0
00faa261 mov ecx eax
00faa263 mov edx dword ptr [eax]
00faa265 push 1
00faa267 je 0xfaa26e
00faa269 call dword ptr [edx + 0x38]
00faa26c jmp 0xfaa271
00faa26e call dword ptr [edx + 0x34]
00faa271 add esi 4
00faa274 cmp esi 0x11b124c
00faa27a jl 0xfaa24d
00faa27c pop esi
00faa27d ret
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
