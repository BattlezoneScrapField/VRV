# FUN_00ece9e6 (0xee9e6)

- Ticket: T-233
- RVA: `0xee9e6` / VA: `0xece9e6` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 286 bytes, decoded 286 bytes, 95 instructions
- Body SHA256: `7d7d7bb643ab8d5bc4cecda91148d39276feb47ecca140290483f8291c2f3e1c`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-233-0xee9e6.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xee9e6.txt`

<!-- procedure-contracts: 0xee9e6 -->

## Observed static contract
- Branches: calls_direct:4, calls_indirect:7, jumps_conditional:4, jumps_direct:2, returns:1
- Direct callees observed: 0x32c613 (FUN_0110c613), 0x7458d (memset), 0x1235e (FUN_00df235e), 0x72e4c (__security_check_cookie)
- Direct callers observed (1 total, sample): 0xda1d6 (FUN_00eba176)
- Mnemonic profile (top): push:30, mov:26, call:11, xor:3, lea:3, cmp:3, pop:3, sub:2, add:2, jmp:2, inc:2, and:1
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 11
- Image immediates referenced (sample): 0x123c034, 0x1185e00, 0xeceabd, 0x110c613, 0xecea4b, 0xe5458d, 0xecea4d, 0x1185e00

## Supported behavioral claims
This body a 95-instruction routine with one caller. It calls through vtable slot [eax+0x94], compares [ebp-8] to zero, calls 0x32c613 and 0xe5458d, tests edi and calls through [edx+0x94], reaching 0x1235e and 0x72e4c with 11 call instructions. The scout census records 95 decoded instructions and the call edges.

These claims are static instruction-level observations over the full decoded body, retained
disassembly and scout census. Absolute data references are reported as image-base-relative
addresses; no quoted message or decoded parameter-name text is claimed unless the text itself
is present in the retained evidence. No claim is made about runtime behavior. The shared
helpers named above are identified only by their call edges; their own semantics are not
claimed here.

The twelve bodies form one directly evidenced global-state/string-helper
family of BZCC 2.0.185. 0xedbde is a 54-caller probe over [0x1263dd6];
0xed41d/0xed6b8/0xedb20 share local helper 0xed36c4; 0xeeb6d/0xeee3c share
0xeede9; several bodies call 0x32c613/0xe5458d. All groupings rest on observed
call edges, operands and mnemonics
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

## Disassembly excerpt (first 32 instructions of 95)
```asm
00ece9e6 push ebp
00ece9e7 mov ebp esp
00ece9e9 sub esp 0x10
00ece9ec mov eax dword ptr [0x123c034]
00ece9f1 xor eax ebp
00ece9f3 mov dword ptr [ebp - 4] eax
00ece9f6 push ebx
00ece9f7 push esi
00ece9f8 mov esi ecx
00ece9fa mov ebx 0x1185e00
00ece9ff push ebx
00ecea00 push 4
00ecea02 lea ecx [ebp - 8]
00ecea05 mov eax dword ptr [esi]
00ecea07 push ecx
00ecea08 mov ecx esi
00ecea0a call dword ptr [eax + 0x94]
00ecea10 and dword ptr [ebp - 0x10] 0
00ecea14 cmp dword ptr [ebp - 8] 0
00ecea18 jle 0xeceabd
00ecea1e mov ebx 0xb6455d0
00ecea23 push edi
00ecea24 push 0x114
00ecea29 mov ecx 0x14b4400
00ecea2e call 0x110c613
00ecea33 mov edi eax
00ecea35 test edi edi
00ecea37 je 0xecea4b
00ecea39 push 0x114
00ecea3e push 0
00ecea40 push edi
00ecea41 call 0xe5458d
```

## Acceptance
The per-RVA result in [T-233 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t233.json) binds this
page, the capture, the exact body and an independent instruction-level review.
`python tools/check_t233.py --record` reproduces the byte, decode, call and page checks; a
structural PASS is not a semantic acceptance. All twelve pages share one boundary gate run at
the batch boundary.

## Limits
No page in this family counts a GPU candidate as accepted semantics; every claim above is
static instruction-level evidence, and no runtime observation supports any statement here.
