# FUN_00f31cab (0x151cab)

- Ticket: T-252
- RVA: `0x151cab` / VA: `0xf31cab` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 203 bytes, decoded 203 bytes, 77 instructions
- Body SHA256: `fff8641813b767d49bbce1331625cb8cd794d379a6482ff1f657bdb665dd0acd`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-252-0x151cab.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x151cab.txt`

<!-- procedure-contracts: 0x151cab -->

## Observed static contract
- Branches: calls_direct:2, calls_indirect:7, jumps_conditional:0, jumps_direct:0, returns:1
- Direct callees observed: 0xbee3 (FUN_00debee3), 0x72e4c (__security_check_cookie)
- Direct callers observed (1 total, sample): 0x150600 (FUN_00f30470)
- Mnemonic profile (top): push:25, mov:25, call:9, lea:7, pop:4, xor:2, sub:1, rep movsd:1, and:1, leave:1, ret:1
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 10
- Image immediates referenced (sample): 0x123c034, 0x119ee7c, 0x119bcbc, 0x11862d0, 0x1185d64, 0xdebee3, 0x119ee84, 0x119ee8c

## Supported behavioral claims
This body a 77-instruction routine with one caller. It has 25 push, 25 mov, 9 call and 7 lea instructions, one rep movsd and no SSE mnemonics; the branch census records 2 direct and 7 indirect calls plus one return, with the same resolved direct edges 0xbee3 (FUN_00debee3) and 0x72e4c (__security_check_cookie) as its 0x1518e6 sibling. The scout census records 77 decoded instructions over 203 body bytes.

These claims are static instruction-level observations over the full decoded body, retained
disassembly and scout census. Absolute data references are reported as image-base-relative
addresses; no quoted message or decoded parameter-name text is claimed unless the text itself
is present in the retained evidence. No claim is made about runtime behavior. The shared
helpers named above are identified only by their call edges; their own semantics are not
claimed here.

The twelve bodies form one directly evidenced helper-and-dispatch family of
BZCC 2.0.185, grown by observed call edges. 0x156b4d is the most-called helper
(21 callers) and is reached directly by 0x15470e, 0x15511c and 0x15516d;
0x1554b3 is the other shared callee of that group and is also called by the
large 0x155757 hub. 0x155757 is the only SSE-bearing member, with movss/mulss/
addss/comiss/cvtps2pd/cvttss2si/movsd, and has twelve callers. 0x156fa3 and
0x157161 share the callee 0x1573e1 and four 0xd32a/0xd375/0xd656/0xd676
helpers. 0x1518e6 and 0x151cab share the 0xbee3 edge and a rep movsd profile.
All groupings rest on observed call edges, operands and mnemonics from the
retained disassembly and scout census; no runtime game behavior is claimed.

## Unknowns
- The internal structure layouts and exact argument types are not established from bytes
  alone; only observed operands and call targets are reported.
- No stack layout, calling-convention detail beyond observed operands, or return-value
  contract is inferred where the disassembly does not show it.
- Several absolute data references (jump tables, pointer tables) are not readable text;
  they remain as addresses only and carry no quoted message.
- No runtime observation, allocation-size semantic or GPU/runtime equivalence is claimed.

## Disassembly excerpt (first 32 instructions of 77)
```asm
00f31cab push ebp
00f31cac mov ebp esp
00f31cae sub esp 0x4c
00f31cb1 mov eax dword ptr [0x123c034]
00f31cb6 xor eax ebp
00f31cb8 mov dword ptr [ebp - 4] eax
00f31cbb push ebx
00f31cbc push esi
00f31cbd mov esi dword ptr [ebp + 8]
00f31cc0 mov ebx edx
00f31cc2 push edi
00f31cc3 mov dword ptr [ebp - 0x4c] ecx
00f31cc6 lea edi [ebp - 0x44]
00f31cc9 push 0x10
00f31ccb mov eax dword ptr [ebx + 0x2e0]
00f31cd1 pop ecx
00f31cd2 rep movsd dword ptr es:[edi] dword ptr [esi]
00f31cd4 mov esi dword ptr [ebp - 0x4c]
00f31cd7 lea ecx [ebp - 0x48]
00f31cda and eax 0xfffff
00f31cdf push 0x119ee7c
00f31ce4 mov dword ptr [ebp - 0x48] eax
00f31ce7 mov eax dword ptr [esi]
00f31ce9 push 4
00f31ceb push ecx
00f31cec mov ecx esi
00f31cee call dword ptr [eax + 0x34]
00f31cf1 mov edx dword ptr [esi]
00f31cf3 lea eax [ebx + 0x50]
00f31cf6 push 0x119bcbc
00f31cfb push 0x40
00f31cfd push eax
```

## Acceptance
The per-RVA result in [T-252 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t252.json) binds this
page, the capture, the exact body and an independent instruction-level review.
`python tools/check_t252.py --record` reproduces the byte, decode, call and page checks; a
structural PASS is not a semantic acceptance. All twelve pages share one boundary gate run at
the batch boundary.

## Limits
No page in this family counts a GPU candidate as accepted semantics; every claim above is
static instruction-level evidence, and no runtime observation supports any statement here.
