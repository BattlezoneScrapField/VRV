# FUN_00e7fff1 (0x9fff1)

- Ticket: T-218
- RVA: `0x9fff1` / VA: `0xe7fff1` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 114 bytes, decoded 114 bytes, 42 instructions
- Body SHA256: `b297daa6c266ba63375da7a91d0d4c64f9e62bf60d9dfb98947048fa8f8bb5da`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-218-0x9fff1.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x9fff1.txt`

<!-- procedure-contracts: 0x9fff1 -->

## Observed static contract
- Branches: calls_direct:3, calls_indirect:3, jumps_conditional:2, jumps_direct:0, returns:1
- Direct callees observed: 0x333a35 (FUN_01113a35), 0x9fd5e (FUN_00e7fd5e), 0x72e4c (__security_check_cookie)
- Direct callers observed (1 total, sample): 0x21b821 (FUN_00ffb531)
- Mnemonic profile (top): mov:10, push:9, call:6, xor:2, cmp:2, je:2, lea:2, pop:2, sub:1, add:1, test:1, sete:1
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 4
- Image immediates referenced (sample): 0x123c034, 0xe8004f, 0x1246908, 0x1113a35, 0x1133958, 0x1185c58, 0xe8004f, 0xe7fd5e

## Supported behavioral claims
This body a 42-instruction bridge routine. It compares [esi+8] to 3, calls 0x1113a35 and an indirect slot [0x1133958], pushes 0x1185c58 and calls [eax+0x58], tests ecx and calls [ecx+0x10], then calls the in-family 0x9fd5e and the stack-check 0xe52e4c. The scout census records 42 decoded instructions and the call edges.

These claims are static instruction-level observations over the full decoded body, retained
disassembly and scout census. Absolute data references are reported as image-base-relative
addresses; no quoted message or decoded parameter-name text is claimed unless the text itself
is present in the retained evidence. No claim is made about runtime behavior. The shared
helpers named above are identified only by their call edges; their own semantics are not
claimed here.

The twelve bodies form one directly evidenced interface-dispatch/global-update
family of BZCC 2.0.185. Several routines push the shared data VAs 0x1185c58/
0x1185c68/0x1185c74/0x1185e00 and call through vtable slots; 0xa0621 is a
high-fan-in helper with 37 callers, 0xa074b updates global range words and
reaches 0xa0621, and 0xa30ea is an SSE initializer reaching 0xa3170 which
reaches 0xa0621. All groupings rest on observed call edges, operands and
mnemonics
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

## Disassembly excerpt (first 32 instructions of 42)
```asm
00e7fff1 push ebp
00e7fff2 mov ebp esp
00e7fff4 sub esp 0x4c
00e7fff7 mov eax dword ptr [0x123c034]
00e7fffc xor eax ebp
00e7fffe mov dword ptr [ebp - 4] eax
00e80001 push esi
00e80002 mov esi ecx
00e80004 cmp dword ptr [esi + 8] 3
00e80008 je 0xe8004f
00e8000a mov ecx 0x1246908
00e8000f call 0x1113a35
00e80014 push -1
00e80016 push eax
00e80017 lea eax [ebp - 0x48]
00e8001a push 0x40
00e8001c push eax
00e8001d call dword ptr [0x1133958]
00e80023 mov eax dword ptr [esi]
00e80025 lea ecx [ebp - 0x48]
00e80028 add esp 0x10
00e8002b push 0x1185c58
00e80030 push ecx
00e80031 mov ecx esi
00e80033 call dword ptr [eax + 0x58]
00e80036 mov ecx dword ptr [0x1263da4]
00e8003c test ecx ecx
00e8003e je 0xe8004f
00e80040 cmp dword ptr [esi + 8] 0
00e80044 sete al
00e80047 movzx eax al
00e8004a push eax
```

## Acceptance
The per-RVA result in [T-218 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t218.json) binds this
page, the capture, the exact body and an independent instruction-level review.
`python tools/check_t218.py --record` reproduces the byte, decode, call and page checks; a
structural PASS is not a semantic acceptance. All twelve pages share one boundary gate run at
the batch boundary.

## Limits
No page in this family counts a GPU candidate as accepted semantics; every claim above is
static instruction-level evidence, and no runtime observation supports any statement here.
