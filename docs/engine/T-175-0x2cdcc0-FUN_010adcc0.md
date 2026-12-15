# FUN_010adcc0 (0x2cdcc0)

- Ticket: T-175
- RVA: `0x2cdcc0` / VA: `0x10adcc0` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 407 bytes, decoded 407 bytes, 135 instructions
- Body SHA256: `62e4b6542bcfcc3babe870874683bb15064d842faed7d6450f477d1cf0a575e6`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-175-0x2cdcc0.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x2cdcc0.txt`

<!-- procedure-contracts: 0x2cdcc0 -->

## Observed static contract
- Branches: calls_direct:5, calls_indirect:0, jumps_conditional:7, jumps_direct:2, returns:3
- Direct callees observed: 0x32c613 (FUN_0110c613), 0x4dd30 (FUN_00e2dd30), 0x4dd30 (FUN_00e2dd30), 0x2cd270 (FUN_010ad270), 0x2cc1c0 (FUN_010ac1c0)
- Direct callers observed (38 total, sample): 0x1c328 (FUN_00dfc1df), 0x105617 (FUN_00ee557e), 0x1077f4 (FUN_00ee7776), 0x1091ed (FUN_00ee9158), 0x10af1a (FUN_00eeae9e), 0x10b1ce (FUN_00eeb0b1)
- Mnemonic profile (top): mov:60, push:16, pop:15, cmp:5, call:5, xor:4, sub:3, lea:3, test:3, jne:3, ret:3, add:2
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 19
- Image immediates referenced (sample): 0x112c46f, 0x123c034, 0x1258a30, 0x10add36, 0x1258a38, 0x10addc9, 0x10add20, 0x110c613

## Supported behavioral claims
This body a 135-instruction SEH- and cookie-framed allocator parallel to 0x2cc4b0 but with a different registration list. It scans count [0x1258a30] and array [0x1258a38] from index [0x13dc3ac], comparing [node + 0xc] with edi; on a hit at 0x10addc9 it copies [esi + 4] to the output. Otherwise it allocates 0x20 bytes through 0x110c613 with token 0x67801c8, clears the object, sets [esi + 0x14] = 0x11cce78 and [esi + 0x18] = 2, and calls 0xe2dd30 with tokens 0x1258a10 and 0x1258a30. It registers the object through 0xe2dd30 with 0x1258a30, uses cmovb against 0xfff00, calls 0x10ad270, updates [esi + 0xc], [esi + 4], stores esi into the output and calls 0x10ac1c0. The scout census records 4 distinct direct call targets and 38 callers.

These claims are static instruction-level observations over the full decoded body, retained
disassembly and scout census. No literal string is quoted: the absolute data references in
this family did not resolve to readable NUL-terminated text in this capture, so every claim
rests on decoded operands, call targets and mnemonics only. No claim is made about behavior
at runtime. The shared helpers named above are only identified by their call edges; their
own semantics are not claimed here.

The twelve bodies form a directly observed reference-counted handle and resource family. Small wrappers (0x2ca0f0, 0x2cb560) use the string helper 0x110dd81 as a lookup key and reach the constructor 0x2cb390, which shares a fixed initialization shape with 0x2cbdf0: SEH frame, stack cookie [0x123c034], vtable 0x11ccdfc and a cleared run of fields at +0x150..+0x16c and +0x1e0..+0x1fc. Two parallel SEH-framed allocators 0x2cc4b0 and 0x2cdcc0 allocate a 0x20-byte descriptor through 0x110c613 with token 0x67801c8, register it via 0xe2dd30 and return the descriptor through a [esi + 4] adjustment; 0x2cd1e0 and 0x2cd170 initialize and release such descriptors, the latter with lock xadd on [0x65ff2b0] and 26 callers. A large-object constructor 0x2ce7f0 is wrapped by a lazy singleton getter 0x2cf800; 0x2cfcb0 and 0x2d0230 (263 instructions) populate and validate configuration records with a guarded global lock at [0x1245d01] and the lock/unlock pair at [0x1133140]/[0x1133144]. All groupings rest on observed call edges, operands and mnemonics from the retained disassembly and scout census, with no runtime game behavior claimed.

## Unknowns
- The internal structure layouts and exact argument types are not established from bytes
  alone; only observed operands and call targets are reported.
- No stack layout, calling-convention detail beyond observed operands, or return-value
  contract is inferred where the disassembly does not show it.
- The absolute data references could not be read as text; no message or file tag is claimed.
- No runtime observation, allocation-size semantic or GPU/runtime equivalence is claimed.

## Disassembly excerpt (first 32 instructions of 135)
```asm
010adcc0 push ebx
010adcc1 mov ebx esp
010adcc3 sub esp 8
010adcc6 and esp 0xfffffff8
010adcc9 add esp 4
010adccc push ebp
010adccd mov ebp dword ptr [ebx + 4]
010adcd0 mov dword ptr [esp + 4] ebp
010adcd4 mov ebp esp
010adcd6 push -1
010adcd8 push 0x112c46f
010adcdd mov eax dword ptr fs:[0]
010adce3 push eax
010adce4 push ebx
010adce5 sub esp 0x10
010adce8 push esi
010adce9 push edi
010adcea mov eax dword ptr [0x123c034]
010adcef xor eax ebp
010adcf1 push eax
010adcf2 lea eax [ebp - 0xc]
010adcf5 mov dword ptr fs:[0] eax
010adcfb mov dword ptr [ebp - 0x14] edx
010adcfe mov edi ecx
010add00 mov eax dword ptr [ebx + 8]
010add03 mov ecx dword ptr [0x1258a30]
010add09 mov dword ptr [ebp - 0x1c] eax
010add0c mov eax dword ptr [0x13dc3ac]
010add11 cmp eax ecx
010add13 jae 0x10add36
010add15 mov edx dword ptr [0x1258a38]
010add1b nop dword ptr [eax + eax]
```

## Acceptance
The per-RVA result in [T-175 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t175.json) binds this
page, the capture, the exact body and an independent instruction-level review.
`python tools/check_t175.py --record` reproduces the byte, decode, call and page checks; a
structural PASS is not a semantic acceptance. All twelve pages share one boundary gate run at
the batch boundary.

## Limits
No page in this family counts a GPU candidate as accepted semantics; every claim above is
static instruction-level evidence, and no runtime observation supports any statement here.
