# FUN_00e7fed4 (0x9fed4)

- Ticket: T-218
- RVA: `0x9fed4` / VA: `0xe7fed4` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 285 bytes, decoded 285 bytes, 88 instructions
- Body SHA256: `65c35b11fe291129851989f1ca102aec9e7c1a63acf265633f005b20afe3bbe0`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-218-0x9fed4.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x9fed4.txt`

<!-- procedure-contracts: 0x9fed4 -->

## Observed static contract
- Branches: calls_direct:5, calls_indirect:7, jumps_conditional:8, jumps_direct:0, returns:1
- Direct callees observed: 0x1a633c (FUN_00f8633c), 0x1a63c7 (FUN_00f863c7), 0x1800ed (FUN_00f600ed), 0x1a63c7 (FUN_00f863c7), 0x72e4c (__security_check_cookie)
- Direct callers observed (1 total, sample): 0xa0178 (FUN_00e8008d)
- Mnemonic profile (top): mov:24, push:22, call:12, cmp:8, xor:5, je:3, lea:3, jne:2, jl:2, pop:2, sub:1, jle:1
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 9
- Image immediates referenced (sample): 0x123c034, 0x1185c68, 0xe7ffe3, 0x1185c74, 0xe7ff30, 0x1185c7c, 0xf8633c, 0xf863c7

## Supported behavioral claims
This body an 88-instruction routine that pushes 0x1185c68 and calls [eax+0xa8], compares [esi+8] to zero, pushes 0x1185c74 and calls [eax+0x94], then calls the shared helpers 0x1a633c, 0x1a63c7 and 0x1800ed with comparisons against edi. The scout census records 88 decoded instructions and the observed call edges.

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

## Disassembly excerpt (first 32 instructions of 88)
```asm
00e7fed4 push ebp
00e7fed5 mov ebp esp
00e7fed7 sub esp 0x10
00e7feda mov eax dword ptr [0x123c034]
00e7fedf xor eax ebp
00e7fee1 mov dword ptr [ebp - 4] eax
00e7fee4 push esi
00e7fee5 mov esi ecx
00e7fee7 push edi
00e7fee8 push 0x1185c68
00e7feed mov eax dword ptr [esi]
00e7feef call dword ptr [eax + 0xa8]
00e7fef5 cmp dword ptr [esi + 8] 0
00e7fef9 je 0xe7ffe3
00e7feff mov eax dword ptr [esi]
00e7ff01 lea ecx [ebp - 0xc]
00e7ff04 push 0x1185c74
00e7ff09 push 4
00e7ff0b push ecx
00e7ff0c mov ecx esi
00e7ff0e call dword ptr [eax + 0x94]
00e7ff14 cmp dword ptr [esi + 8] 0
00e7ff18 jne 0xe7ff30
00e7ff1a xor dl dl
00e7ff1c mov ecx 0x1185c7c
00e7ff21 call 0xf8633c
00e7ff26 mov edx dword ptr [ebp - 0xc]
00e7ff29 xor ecx ecx
00e7ff2b call 0xf863c7
00e7ff30 xor edi edi
00e7ff32 cmp dword ptr [ebp - 0xc] edi
00e7ff35 jle 0xe7ff5f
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
