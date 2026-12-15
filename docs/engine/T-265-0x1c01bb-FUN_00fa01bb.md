# FUN_00fa01bb (0x1c01bb)

- Ticket: T-265
- RVA: `0x1c01bb` / VA: `0xfa01bb` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 151 bytes, decoded 151 bytes, 51 instructions
- Body SHA256: `50b0faddc3ba776b99b42a6e40d3b8d26316601d62f10143d30fd5a27c874f2d`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-265-0x1c01bb.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1c01bb.txt`

<!-- procedure-contracts: 0x1c01bb -->

## Observed static contract
- Branches: calls_direct:2, calls_indirect:3, jumps_conditional:3, jumps_direct:0, returns:1
- Direct callees observed: 0x6502c (FUN_00e4502c), 0x72e4c (__security_check_cookie)
- Direct callers observed (1 total, sample): 0x1bf8cc (FUN_00f9f74c)
- Mnemonic profile (top): push:15, mov:8, call:5, lea:4, xor:3, add:3, pop:3, test:2, je:2, sub:1, inc:1, cmp:1
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 6
- Image immediates referenced (sample): 0x123c034, 0x1133958, 0x11335f0, 0xfa0245, 0x117a624, 0x1133900, 0xe4502c, 0xfa0236

## Supported behavioral claims
This body a 51-instruction routine with 1 caller. It has 15 push, 8 mov, 5 call, 4 lea, 3 xor, 3 add, 3 pop, 2 test; the census records 2 direct calls, 3 indirect calls, 3 conditional jumps, 1 returns. Resolved callees include 0x6502c (FUN_00e4502c), 0x72e4c (__security_check_cookie). The scout census records 51 decoded instructions over 151 body bytes.

These claims are static instruction-level observations over the full decoded body, retained
disassembly and scout census. Absolute data references are reported as image-base-relative
addresses; no quoted message or decoded parameter-name text is claimed unless the text itself
is present in the retained evidence. No claim is made about runtime behavior. The shared
helpers named above are identified only by their call edges; their own semantics are not
claimed here.

Observed in-family call edges include 0x1bf74c reaches 0x1bfd8e, 0x1bfe00, 0x1bff32, 0x1c000b, 0x1c00d4, 0x1c01bb, 0x1c0252, 0x1c0426, 0x1c049b, 0x1bfd8e reaches 0x1c049b, 0x1c0252 reaches 0x1c049b. 0x1bf74c is the largest body at 463 instructions; 0x1c049b has the most callers (12). All groupings rest on observed call edges, operands and mnemonics from the retained disassembly and scout census; no runtime game behavior is claimed.

## Unknowns
- The internal structure layouts and exact argument types are not established from bytes
  alone; only observed operands and call targets are reported.
- No stack layout, calling-convention detail beyond observed operands, or return-value
  contract is inferred where the disassembly does not show it.
- Several absolute data references (jump tables, pointer tables) are not readable text;
  they remain as addresses only and carry no quoted message.
- No runtime observation, allocation-size semantic or GPU/runtime equivalence is claimed.

## Disassembly excerpt (first 32 instructions of 51)
```asm
00fa01bb push ebp
00fa01bc mov ebp esp
00fa01be sub esp 0x104
00fa01c4 mov eax dword ptr [0x123c034]
00fa01c9 xor eax ebp
00fa01cb mov dword ptr [ebp - 4] eax
00fa01ce push ebx
00fa01cf push -1
00fa01d1 push 0x126af18
00fa01d6 lea eax [ebp - 0x104]
00fa01dc push 0x100
00fa01e1 push eax
00fa01e2 call dword ptr [0x1133958]
00fa01e8 lea eax [ebp - 0x104]
00fa01ee push 0x2e
00fa01f0 push eax
00fa01f1 call dword ptr [0x11335f0]
00fa01f7 mov ebx eax
00fa01f9 add esp 0x18
00fa01fc test ebx ebx
00fa01fe je 0xfa0245
00fa0200 push esi
00fa0201 push edi
00fa0202 xor edi edi
00fa0204 mov esi 0x117a624
00fa0209 push -1
00fa020b push dword ptr [esi]
00fa020d lea eax [ebp - 0x104]
00fa0213 mov byte ptr [ebx] 0
00fa0216 push 0x100
00fa021b push eax
00fa021c call dword ptr [0x1133900]
```

## Acceptance
The per-RVA result in [T-265 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t265.json) binds this
page, the capture, the exact body and an independent instruction-level review.
`python tools/check_t265.py --record` reproduces the byte, decode, call and page checks; a
structural PASS is not a semantic acceptance. All twelve pages share one boundary gate run at
the batch boundary.

## Limits
No page in this family counts a GPU candidate as accepted semantics; every claim above is
static instruction-level evidence, and no runtime observation supports any statement here.
