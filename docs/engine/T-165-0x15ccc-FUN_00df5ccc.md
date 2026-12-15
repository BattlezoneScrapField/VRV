# FUN_00df5ccc (0x15ccc)

- Ticket: T-165
- RVA: `0x15ccc` / VA: `0xdf5ccc` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 119 bytes, decoded 119 bytes, 41 instructions
- Body SHA256: `158faaacc4dd882e1e8fb0b5f36d331858c6f3ffc0191148e0b63e72676a28a1`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-165-0x15ccc.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x15ccc.txt`

<!-- procedure-contracts: 0x15ccc -->

## Observed static contract
- Branches: calls_direct:3, calls_indirect:0, jumps_conditional:4, jumps_direct:1, returns:1
- Direct callees observed: 0x0x739f5 (__EH_prolog3), 0x0x121d8 (FUN_00df21d8), 0x0x739be (__EH_epilog3)
- Direct callers observed (29 total, sample): 0x0x1573d (FUN_00df5734), 0x0xfbe5b (FUN_00edbc34), 0x0xfbf47 (FUN_00edbc34), 0x0xfbfe1 (FUN_00edbc34), 0x0x1d021d (FUN_00fb0094), 0x0x1d0326 (FUN_00fb0094)
- Mnemonic profile (top): mov:18, push:4, test:4, call:3, jne:2, je:2, sub:2, xor:1, cmp:1, cmovb:1, jmp:1, add:1
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 4
- Image immediates referenced (sample): 0x111938e, 0xe539f5, 0xdf5d14, 0xdf5d14, 0xdf5d30, 0xdf5d39, 0xdf5d39, 0xdf21d8

## Supported behavioral claims
This body a 41-instruction range/iterator initializer. It reserves a frame via `push 4` / `mov eax 0x111938e` / `call 0xe539f5`, saves the arg in esi and zeros [esi+0x10], byte [esi], [esi+0x14]=0xf and [ebp-0x10]. `test byte [ecx+0x3c] 2` / `jne 0xdf5d14` selects a path that reads edx=[ecx+0x20], tests it, and `cmp edx [ecx+0x38]` with `cmovb edx [ecx+0x38]` before `sub edx [eax]` and `push edx`; the alternate path `test byte [ecx+0x3c] 4` / `jne 0xdf5d39` reads [ecx+0x1c] and [ecx+0x2c], computes `sub ecx [eax]` / `add ecx edx` and pushes it. Both push [eax] and call 0xdf21d8 with ecx=esi; it returns via 0xe539be and ret 4.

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

## Disassembly excerpt (first 32 instructions of 41)
```asm
00df5ccc push 4
00df5cce mov eax 0x111938e
00df5cd3 call 0xe539f5
00df5cd8 xor eax eax
00df5cda mov dword ptr [ebp - 0x10] eax
00df5cdd mov esi dword ptr [ebp + 8]
00df5ce0 mov dword ptr [esi + 0x10] eax
00df5ce3 mov dword ptr [esi + 0x14] 0xf
00df5cea mov byte ptr [esi] al
00df5cec mov dword ptr [ebp - 4] eax
00df5cef test byte ptr [ecx + 0x3c] 2
00df5cf3 mov dword ptr [ebp - 0x10] 1
00df5cfa jne 0xdf5d14
00df5cfc mov eax dword ptr [ecx + 0x20]
00df5cff mov edx dword ptr [eax]
00df5d01 test edx edx
00df5d03 je 0xdf5d14
00df5d05 cmp edx dword ptr [ecx + 0x38]
00df5d08 mov eax dword ptr [ecx + 0x10]
00df5d0b cmovb edx dword ptr [ecx + 0x38]
00df5d0f sub edx dword ptr [eax]
00df5d11 push edx
00df5d12 jmp 0xdf5d30
00df5d14 test byte ptr [ecx + 0x3c] 4
00df5d18 jne 0xdf5d39
00df5d1a mov eax dword ptr [ecx + 0x1c]
00df5d1d mov edx dword ptr [eax]
00df5d1f test edx edx
00df5d21 je 0xdf5d39
00df5d23 mov eax dword ptr [ecx + 0xc]
00df5d26 mov ecx dword ptr [ecx + 0x2c]
00df5d29 mov ecx dword ptr [ecx]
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
