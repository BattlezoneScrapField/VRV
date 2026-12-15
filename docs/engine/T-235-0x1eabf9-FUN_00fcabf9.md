# FUN_00fcabf9 (0x1eabf9)

- Ticket: T-235
- RVA: `0x1eabf9` / VA: `0xfcabf9` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 298 bytes, decoded 298 bytes, 66 instructions
- Body SHA256: `e57253323c57d47c624c2e955b90086a3c1dce201e405e51e946323b485b2cbf`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-235-0x1eabf9.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1eabf9.txt`

<!-- procedure-contracts: 0x1eabf9 -->

## Observed static contract
- Branches: calls_direct:9, calls_indirect:1, jumps_conditional:0, jumps_direct:0, returns:1
- Direct callees observed: 0x1dba1d (FUN_00fbba1d), 0x33344a (FUN_0111344a), 0x334225 (FUN_01114225), 0x1e9332 (FUN_00fc9332), 0x22273e (FUN_0100273e), 0x1ea8c5 (FUN_00fca8c5), 0x1de2cf (FUN_00fbe2cf), 0x24fe6 (FUN_00e04fe6)
- Direct callers observed (2 total, sample): 0x1c4ac8 (FUN_00fa4269), 0x1d511c (FUN_00fb501e)
- Mnemonic profile (top): mov:41, call:10, push:7, pop:4, and:1, xor:1, xorps:1, ret:1
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 0
- Image immediates referenced (sample): 0xfbba1d, 0x123dc54, 0x123dc50, 0x111344a, 0x1114225, 0x123dc4c, 0x123dc54, 0xfc9332

## Supported behavioral claims
This body a 66-instruction routine with two callers. It writes globals [0xb674bb0], [0x16adcfc], [0x12a22a0], [0x12a21bc], [0x12a229c] and [0x123dc54] = 0x1869f, calls 0x1dba1d, 0x33344a, 0x334225 and 0x1e9332, and returns after restoring esp. The scout census records 66 decoded instructions and the 10 call edges.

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

## Disassembly excerpt (first 32 instructions of 66)
```asm
00fcabf9 push ebp
00fcabfa mov ebp esp
00fcabfc and esp 0xfffffff8
00fcabff push ecx
00fcac00 mov ecx dword ptr [0x12a1a50]
00fcac06 push ebx
00fcac07 xor ebx ebx
00fcac09 mov dword ptr [0xb674bb0] ebx
00fcac0f call 0xfbba1d
00fcac14 mov eax dword ptr [0x16adcf8]
00fcac19 push 0x78
00fcac1b mov dword ptr [0x16adcfc] eax
00fcac20 pop eax
00fcac21 push eax
00fcac22 push 0xb69d7393
00fcac27 mov dword ptr [0x12a22a0] ebx
00fcac2d mov byte ptr [0x12a220b] bl
00fcac33 mov byte ptr [0x12a21a8] bl
00fcac39 mov dword ptr [0x12a21bc] ebx
00fcac3f mov dword ptr [0x12a229c] ebx
00fcac45 mov dword ptr [0x123dc54] 0x1869f
00fcac4f mov dword ptr [0x123dc50] eax
00fcac54 call 0x111344a
00fcac59 pop ecx
00fcac5a mov ecx eax
00fcac5c call 0x1114225
00fcac61 mov byte ptr [0x12a1a7f] bl
00fcac67 mov dword ptr [0x12a21ac] ebx
00fcac6d mov byte ptr [0x12a21e3] bl
00fcac73 mov byte ptr [0x12a220a] bl
00fcac79 mov dword ptr [0x123dc4c] 0xffffd8f1
00fcac83 mov byte ptr [0xb674481] bl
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
