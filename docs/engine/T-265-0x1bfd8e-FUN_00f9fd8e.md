# FUN_00f9fd8e (0x1bfd8e)

- Ticket: T-265
- RVA: `0x1bfd8e` / VA: `0xf9fd8e` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 114 bytes, decoded 114 bytes, 41 instructions
- Body SHA256: `e4783448f6ad2c38f23583aff82e8c5e5275d240eec98827bd74e3d4d2d190a4`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-265-0x1bfd8e.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1bfd8e.txt`

<!-- procedure-contracts: 0x1bfd8e -->

## Observed static contract
- Branches: calls_direct:3, calls_indirect:1, jumps_conditional:3, jumps_direct:0, returns:1
- Direct callees observed: 0x6502c (FUN_00e4502c), 0x1c049b (FUN_00fa049b), 0x72e4c (__security_check_cookie)
- Direct callers observed (1 total, sample): 0x1bfcfb (FUN_00f9f74c)
- Mnemonic profile (top): push:9, mov:6, call:4, pop:4, xor:3, lea:3, inc:2, cmp:2, je:2, sub:1, add:1, test:1
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 6
- Image immediates referenced (sample): 0x123c034, 0x1133958, 0xf9fded, 0xe4502c, 0xf9fded, 0xfa049b, 0xf9fdbf, 0xe52e4c

## Supported behavioral claims
This body a 41-instruction routine with 1 caller. It has 9 push, 6 mov, 4 call, 4 pop, 3 xor, 3 lea, 2 inc, 2 cmp; the census records 3 direct calls, 1 indirect calls, 3 conditional jumps, 1 returns. Resolved callees include 0x6502c (FUN_00e4502c), 0x1c049b (FUN_00fa049b), 0x72e4c (__security_check_cookie). The scout census records 41 decoded instructions over 114 body bytes.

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

## Disassembly excerpt (first 32 instructions of 41)
```asm
00f9fd8e push ebp
00f9fd8f mov ebp esp
00f9fd91 sub esp 0x108
00f9fd97 mov eax dword ptr [0x123c034]
00f9fd9c xor eax ebp
00f9fd9e mov dword ptr [ebp - 4] eax
00f9fda1 push ebx
00f9fda2 push esi
00f9fda3 push -1
00f9fda5 push ecx
00f9fda6 mov esi 0x100
00f9fdab lea eax [ebp - 0x108]
00f9fdb1 push esi
00f9fdb2 push eax
00f9fdb3 call dword ptr [0x1133958]
00f9fdb9 xor ebx ebx
00f9fdbb add esp 0x10
00f9fdbe inc ebx
00f9fdbf cmp byte ptr [ebx + 0x129a420] 0
00f9fdc6 je 0xf9fded
00f9fdc8 lea eax [ebp - 0x108]
00f9fdce mov byte ptr [ebp - 0x108] bl
00f9fdd4 push eax
00f9fdd5 call 0xe4502c
00f9fdda pop ecx
00f9fddb test al al
00f9fddd je 0xf9fded
00f9fddf push 3
00f9fde1 pop edx
00f9fde2 lea ecx [ebp - 0x108]
00f9fde8 call 0xfa049b
00f9fded inc ebx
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
