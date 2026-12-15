# FUN_00fca4b8 (0x1ea4b8)

- Ticket: T-235
- RVA: `0x1ea4b8` / VA: `0xfca4b8` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 340 bytes, decoded 340 bytes, 89 instructions
- Body SHA256: `ad44f186fe379440d6d905d613c27f8246e7a6d1049c3f8eab805051e734e3f7`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-235-0x1ea4b8.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1ea4b8.txt`

<!-- procedure-contracts: 0x1ea4b8 -->

## Observed static contract
- Branches: calls_direct:19, calls_indirect:1, jumps_conditional:4, jumps_direct:2, returns:1
- Direct callees observed: 0x73a29 (__EH_prolog3_GS), 0x1e9494 (FUN_00fc9494), 0x24170 (FUN_00e04170), 0x21db72 (FUN_00ffdb72), 0x16406 (FUN_00df6406), 0x2f44d (FUN_00e0f44d), 0x33344a (FUN_0111344a), 0x3341a8 (FUN_011141a8)
- Direct callers observed (2 total, sample): 0x1cdabc (FUN_00fad8b5), 0x1e9809 (FUN_00fc9802)
- Mnemonic profile (top): mov:29, call:20, push:10, jne:4, lea:4, inc:3, test:3, cmp:2, and:2, add:2, jmp:2, sub:1
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 7
- Image immediates referenced (sample): 0x11250c1, 0xe53a29, 0xfca604, 0xfc9494, 0xfca4df, 0xfca550, 0xe04170, 0x11b54bc

## Supported behavioral claims
This body a 89-instruction scope-framed routine with two callers. It allocates 0x24 bytes with scope-table VA 0x11250c1, compares the byte [0x12a229a] to zero, calls 0x1e9494, 0x24170, 0x21db72 and 0x16406 with 20 call instructions, sets al=1 and closes with 0xe539d3. The scout census records 89 decoded instructions and the call edges.

These claims are static instruction-level observations over the full decoded body, retained
disassembly and scout census. Absolute data references are reported as image-base-relative
addresses; no quoted message or decoded parameter-name text is claimed unless the text itself
is present in the retained evidence. No claim is made about runtime behavior. The shared
helpers named above are identified only by their call edges; their own semantics are not
claimed here.

The twelve bodies form one directly evidenced scope-dispatcher/global-state
family of BZCC 2.0.185. Eight are scope-framed with distinct scope-table VAs;
0x1e9494 and 0x1eabf9 write overlapping global sets including [0x12a229c];
0x1e8d82 and 0x1e9119 are large call-heavy dispatchers. All groupings rest on
observed call edges, operands and mnemonics
from the retained disassembly and scout census; no runtime game behavior is
claimed.

## Unknowns
- The internal structure layouts and exact argument types are not established from bytes
  alone; only observed operands and call targets are reported.
- No stack layout, calling-convention detail beyond observed operands, or return-value
  contract is inferred where the disassembly does not show it.
- Several absolute data references (jump tables, pointer tables) are not readable text;
  they remain as addresses only and carry no quoted message.
- No runtime observation, allocation-size semantic or GPU/runtime equivalence is claimed.

## Disassembly excerpt (first 32 instructions of 89)
```asm
00fca4b8 push 0x24
00fca4ba mov eax 0x11250c1
00fca4bf call 0xe53a29
00fca4c4 mov bl dl
00fca4c6 mov edi ecx
00fca4c8 cmp byte ptr [0x12a229a] 0
00fca4cf jne 0xfca604
00fca4d5 call 0xfc9494
00fca4da mov esi edi
00fca4dc lea ecx [esi + 1]
00fca4df mov al byte ptr [esi]
00fca4e1 inc esi
00fca4e2 test al al
00fca4e4 jne 0xfca4df
00fca4e6 sub esi ecx
00fca4e8 jne 0xfca550
00fca4ea mov ecx dword ptr [0x12a1a30]
00fca4f0 call 0xe04170
00fca4f5 mov edx 0x11b54bc
00fca4fa mov ecx 0x119758c
00fca4ff mov esi eax
00fca501 call 0xffdb72
00fca506 push eax
00fca507 lea ecx [ebp - 0x2c]
00fca50a call 0xdf6406
00fca50f and dword ptr [ebp - 4] 0
00fca513 lea ecx [ebp - 0x2c]
00fca516 cmp dword ptr [ebp - 0x18] 0x10
00fca51a push esi
00fca51b cmovae ecx dword ptr [ebp - 0x2c]
00fca51f mov esi 0xb674488
00fca524 push ecx
```

## Acceptance
The per-RVA result in [T-235 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t235.json) binds this
page, the capture, the exact body and an independent instruction-level review.
`python tools/check_t235.py --record` reproduces the byte, decode, call and page checks; a
structural PASS is not a semantic acceptance. All twelve pages share one boundary gate run at
the batch boundary.

## Limits
No page in this family counts a GPU candidate as accepted semantics; every claim above is
static instruction-level evidence, and no runtime observation supports any statement here.
