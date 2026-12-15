# FUN_00df5eed (0x15eed)

- Ticket: T-165
- RVA: `0x15eed` / VA: `0xdf5eed` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 56 bytes, decoded 56 bytes, 16 instructions
- Body SHA256: `0b7333496789dae26ef7511680c3383fee7ba016e48dc66889d9f82a6074c325`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-165-0x15eed.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x15eed.txt`

<!-- procedure-contracts: 0x15eed -->

## Observed static contract
- Branches: calls_direct:3, calls_indirect:0, jumps_conditional:0, jumps_direct:0, returns:1
- Direct callees observed: 0x0x739f5 (__EH_prolog3), 0x0x15f85 (FUN_00df5f85), 0x0x739be (__EH_epilog3)
- Direct callers observed (2 total, sample): 0x0xfbc5d (FUN_00edbc34), 0x0x209485 (FUN_00fe946b)
- Mnemonic profile (top): mov:8, call:3, and:2, push:1, xor:1, ret:1
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 3
- Image immediates referenced (sample): 0x11193d4, 0xe539f5, 0xdf5f85, 0xe539be

## Supported behavioral claims
This body a 16-instruction lightweight object initializer. It reserves via `push 4` / `mov eax 0x11193d4` / `call 0xe539f5`, saves esi=ecx, zeros [esi+0x10], sets [esi+0x14]=7 and clears word [esi]. It loads the arg [ebp+8] into ecx, sets edx=esi, clears [ebp-4] and calls 0xdf5f85, then restores via 0xe539be and ret 8. No float or SSE instructions appear.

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

## Disassembly excerpt (first 32 instructions of 16)
```asm
00df5eed push 4
00df5eef mov eax 0x11193d4
00df5ef4 call 0xe539f5
00df5ef9 mov esi ecx
00df5efb mov dword ptr [ebp - 0x10] esi
00df5efe and dword ptr [esi + 0x10] 0
00df5f02 xor eax eax
00df5f04 mov dword ptr [esi + 0x14] 7
00df5f0b mov word ptr [esi] ax
00df5f0e mov ecx dword ptr [ebp + 8]
00df5f11 mov edx esi
00df5f13 and dword ptr [ebp - 4] eax
00df5f16 call 0xdf5f85
00df5f1b mov eax esi
00df5f1d call 0xe539be
00df5f22 ret 8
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
