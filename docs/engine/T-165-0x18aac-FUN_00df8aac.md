# FUN_00df8aac (0x18aac)

- Ticket: T-165
- RVA: `0x18aac` / VA: `0xdf8aac` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 55 bytes, decoded 55 bytes, 18 instructions
- Body SHA256: `1659ae4ede452753a29146b7d1091215385103534228c637a3c1b4a86ca83acb`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-165-0x18aac.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x18aac.txt`

<!-- procedure-contracts: 0x18aac -->

## Observed static contract
- Branches: calls_direct:3, calls_indirect:0, jumps_conditional:1, jumps_direct:1, returns:1
- Direct callees observed: 0x0x73a60 (__EH_prolog3_catch), 0x0x18c79 (FUN_00df8c79), 0x0x739be (__EH_epilog3)
- Direct callers observed (2 total, sample): 0x0x121bc4 (unnamed), 0x0x20b544 (FUN_00feb4f5)
- Mnemonic profile (top): mov:5, call:3, push:2, and:1, cmp:1, je:1, movsx:1, movzx:1, inc:1, jmp:1, ret:1
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 4
- Image immediates referenced (sample): 0x1119579, 0xe53a60, 0xdf8adb, 0xdf8c79, 0xdf8ac4, 0xe539be

## Supported behavioral claims
This body an 18-instruction byte-range accumulator. It reserves via `push 8` / `mov eax 0x1119579` / `call 0xe53a60`, saves edi=ecx, clears [ebp-4] and reads esi=[ebp+8] and the end pointer [ebp+0xc]. `cmp esi [ebp+0xc]` / `je 0xdf8adb` exits when the range is empty; otherwise the loop loads `movsx ax byte [esi]`, zero-extends it, pushes it, calls 0xdf8c79 with ecx=edi and increments esi before repeating. It restores via 0xe539be and ret 0xc. No float or SSE instruction appears.

These claims are static instruction-level observations over the full decoded body, retained
disassembly and scout census. No literal string is quoted: the absolute data references in
this family did not resolve to readable NUL-terminated text in this capture, so every claim
rests on decoded operands, call targets and mnemonics only. No claim is made about behavior
at runtime. The shared helpers named above are only identified by their call edges; their
own semantics are not claimed here.

The twelve bodies share a directly observed tree-container and iterator spine. Four
insertion/relocation helpers (0x1679c, 0x16871, 0x17981, 0x16946) descend node chains
through `lea ebx [ecx+8]`, test the node flag `cmp byte [..+0xd] 0`, follow child
pointers at +0 and +4 (or +8), and restructure through 0xded3d5 and 0xdeb26e with roots
in globals 0x14b8270, 0x14b8268, 0x14b8544 or the instance. The lookup helper (0x17d0d)
compares a key at [..+0x10] with `setl dl` and calls 0xdf828a to insert. The iterator
initializers (0x15ccc, 0x16406, 0x15eed) set [..+0x14] to 0xf or 7 and call 0xdf21d8
or 0xdf5f85, while constructors (0x15779, 0x17141) stamp vtables and call 0xdf5d43,
0xdecb8c and 0xdeb4bb. Import slots dword ptr [0x1133270], [0x1133278], [0x113326c],
[0x11338f4] and [0x1133328] recur; no callee is statically named for these slots. No
float or SSE instruction executes in this family; all groupings rest on observed call
edges, operands
and mnemonics, with no runtime game behavior claimed.

## Unknowns
- The internal structure layouts and exact argument types are not established from bytes
  alone; only observed operands and call targets are reported.
- No stack layout, calling-convention detail beyond observed operands, or return-value
  contract is inferred where the disassembly does not show it.
- The absolute data references could not be read as text; no message or file tag is claimed.
- No runtime observation, allocation-size semantic or GPU/runtime equivalence is claimed.

## Disassembly excerpt (first 32 instructions of 18)
```asm
00df8aac push 8
00df8aae mov eax 0x1119579
00df8ab3 call 0xe53a60
00df8ab8 mov edi ecx
00df8aba mov dword ptr [ebp - 0x14] edi
00df8abd and dword ptr [ebp - 4] 0
00df8ac1 mov esi dword ptr [ebp + 8]
00df8ac4 cmp esi dword ptr [ebp + 0xc]
00df8ac7 je 0xdf8adb
00df8ac9 movsx ax byte ptr [esi]
00df8acd mov ecx edi
00df8acf movzx eax ax
00df8ad2 push eax
00df8ad3 call 0xdf8c79
00df8ad8 inc esi
00df8ad9 jmp 0xdf8ac4
00df8adb call 0xe539be
00df8ae0 ret 0xc
```

## Acceptance
The per-RVA result in [T-165 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t165.json) binds this
page, the capture, the exact body and an independent instruction-level review.
`python tools/check_t165.py --record` reproduces the byte, decode, call and page checks; a
structural PASS is not a semantic acceptance. All twelve pages share one boundary gate run at
the batch boundary.

## Limits
No page in this family counts a GPU candidate as accepted semantics; every claim above is
static instruction-level evidence, and no runtime observation supports any statement here.
