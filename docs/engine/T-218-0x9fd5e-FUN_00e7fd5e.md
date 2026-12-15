# FUN_00e7fd5e (0x9fd5e)

- Ticket: T-218
- RVA: `0x9fd5e` / VA: `0xe7fd5e` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 282 bytes, decoded 282 bytes, 99 instructions
- Body SHA256: `a627bc80b6df13fb30effa2feaa6df0ce818235efde97f7ddeec0d327d310fc0`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-218-0x9fd5e.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x9fd5e.txt`

<!-- procedure-contracts: 0x9fd5e -->

## Observed static contract
- Branches: calls_direct:2, calls_indirect:7, jumps_conditional:10, jumps_direct:2, returns:1
- Direct callees observed: 0x18024c (FUN_00f6024c), 0x72e4c (__security_check_cookie)
- Direct callers observed (1 total, sample): 0xa0051 (FUN_00e7fff1)
- Mnemonic profile (top): mov:33, push:23, call:9, cmp:6, jne:6, je:4, test:4, xor:3, pop:3, jmp:2, lea:2, sub:1
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 7
- Image immediates referenced (sample): 0x123c034, 0x1185c68, 0xe7fe6b, 0xe7fdb4, 0xe7fdad, 0xe7fdad, 0xe7fdb1, 0xe7fd97

## Supported behavioral claims
This body a 99-instruction interface-dispatch routine. It pushes the data VA 0x1185c68 and calls through the vtable slot [eax+0x50], compares [edi+8] against 0 and 3, tests [edx+0x2e8] against 0x20 and [ebx+0xc], then pushes 0x1185c74 and calls through [eax+0x3c]. Direct callees 0x18024c and the stack-check 0xe52e4c are recorded; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 instructions of 99)
```asm
00e7fd5e push ebp
00e7fd5f mov ebp esp
00e7fd61 sub esp 0xc
00e7fd64 mov eax dword ptr [0x123c034]
00e7fd69 xor eax ebp
00e7fd6b mov dword ptr [ebp - 4] eax
00e7fd6e push edi
00e7fd6f mov edi ecx
00e7fd71 push 0x1185c68
00e7fd76 mov eax dword ptr [edi]
00e7fd78 call dword ptr [eax + 0x50]
00e7fd7b cmp dword ptr [edi + 8] 0
00e7fd7f je 0xe7fe6b
00e7fd85 push ebx
00e7fd86 mov ebx dword ptr [0x1263dbc]
00e7fd8c xor ecx ecx
00e7fd8e push esi
00e7fd8f mov dword ptr [ebp - 0xc] ecx
00e7fd92 mov eax dword ptr [ebx + 4]
00e7fd95 jmp 0xe7fdb4
00e7fd97 cmp dword ptr [edi + 8] 3
00e7fd9b jne 0xe7fdad
00e7fd9d mov edx dword ptr [edx + 0x14]
00e7fda0 test edx edx
00e7fda2 je 0xe7fdad
00e7fda4 test byte ptr [edx + 0x2e8] 0x20
00e7fdab jne 0xe7fdb1
00e7fdad inc ecx
00e7fdae mov dword ptr [ebp - 0xc] ecx
00e7fdb1 mov eax dword ptr [eax + 4]
00e7fdb4 mov edx dword ptr [eax + 0xc]
00e7fdb7 cmp edx dword ptr [ebx + 0xc]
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
