# FUN_00fabe85 (0x1cbe85)

- Ticket: T-203
- RVA: `0x1cbe85` / VA: `0xfabe85` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 1050 bytes, decoded 1050 bytes, 257 instructions
- Body SHA256: `069ae7835fb658ad52059cdfc438f6b9f0efb86a5183ee55cc7526d88ec7a38b`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-203-0x1cbe85.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1cbe85.txt`

<!-- procedure-contracts: 0x1cbe85 -->

## Observed static contract
- Branches: calls_direct:67, calls_indirect:0, jumps_conditional:0, jumps_direct:0, returns:1
- Direct callees observed: 0x318e2d (FUN_010f8e2d), 0x326e78 (FUN_01106e78), 0x318e2d (FUN_010f8e2d), 0x326e78 (FUN_01106e78), 0x326e78 (FUN_01106e78), 0x326e78 (FUN_01106e78), 0x326e78 (FUN_01106e78), 0x326e78 (FUN_01106e78)
- Direct callers observed (3 total, sample): 0x1cbe37 (FUN_00fabde1), 0x1d324c (FUN_00fb323d), 0x1ea832 (FUN_00fca6d5)
- Mnemonic profile (top): push:101, mov:84, call:67, pop:3, xor:1, ret:1
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 0
- Image immediates referenced (sample): 0x11afce0, 0x10f8e2d, 0x11af870, 0x1106e78, 0x11afcf8, 0x10f8e2d, 0x11afd24, 0x1106e78

## Supported behavioral claims
This body a 257-instruction bulk string/state initializer and the largest member. It calls 0x10f8e2d and 0x1106e78 repeatedly to store the results into globals [0x129aa00], [0x129a988], [0x129a9a4] and many adjacent slots, using string pointers 0x11afce0, 0x11af870, 0x11afcf8 and 0x11afd24. It makes 67 call sites in total, then calls the in-family 0xfa9fba during cleanup. The scout census records 257 decoded instructions and the full call census; no message text is quoted.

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

## Disassembly excerpt (first 32 instructions of 257)
```asm
00fabe85 push ecx
00fabe86 push esi
00fabe87 push edi
00fabe88 mov ecx 0x11afce0
00fabe8d call 0x10f8e2d
00fabe92 xor edi edi
00fabe94 mov dword ptr [0x129aa00] eax
00fabe99 push edi
00fabe9a push 0x11af870
00fabe9f call 0x1106e78
00fabea4 mov ecx 0x11afcf8
00fabea9 mov dword ptr [0x129a988] eax
00fabeae call 0x10f8e2d
00fabeb3 push edi
00fabeb4 push 0x11afd24
00fabeb9 mov dword ptr [0x129a9a4] eax
00fabebe call 0x1106e78
00fabec3 push edi
00fabec4 push 0x11afd44
00fabec9 mov dword ptr [0x129a96c] eax
00fabece call 0x1106e78
00fabed3 push edi
00fabed4 push 0x11afd6c
00fabed9 mov dword ptr [0x129a948] eax
00fabede call 0x1106e78
00fabee3 push edi
00fabee4 push 0x11afd9c
00fabee9 mov dword ptr [0x129a93c] eax
00fabeee call 0x1106e78
00fabef3 push edi
00fabef4 push 0x11afdb4
00fabef9 mov dword ptr [0x129a970] eax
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
