# FUN_00fd1cc4 (0x1f1cc4)

- Ticket: T-211
- RVA: `0x1f1cc4` / VA: `0xfd1cc4` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 775 bytes, decoded 775 bytes, 185 instructions
- Body SHA256: `62b077aefd63608ca8287b046f0a67868334ff8d4ea124eb8fc05b39053f3604`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-211-0x1f1cc4.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1f1cc4.txt`

<!-- procedure-contracts: 0x1f1cc4 -->

## Observed static contract
- Branches: calls_direct:20, calls_indirect:0, jumps_conditional:5, jumps_direct:1, returns:1
- Direct callees observed: 0x73a29 (__EH_prolog3_GS), 0x1c5f3 (FUN_00dfc5f3), 0x7458d (memset), 0x72e5d (FUN_00e52e5d), 0xb467 (FUN_00deb467), 0x2f919 (FUN_00e0f919), 0x72e5d (FUN_00e52e5d), 0xb467 (FUN_00deb467)
- Direct callers observed (4 total, sample): 0x157415 (FUN_00f373fb), 0x204c43 (FUN_00fe4c2f), 0x238ed5 (FUN_01018ec1), 0x24258f (FUN_0102257b)
- Mnemonic profile (top): mov:63, push:34, call:20, and:19, lea:14, pop:7, xor:6, add:4, cmp:4, jne:3, rep stosd:3, or:2
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 24
- Image immediates referenced (sample): 0x1125259, 0xe53a29, 0x11b6f94, 0xdfc5f3, 0xe5458d, 0xfd1d62, 0xe52e5d, 0xdeb467

## Supported behavioral claims
This body a 185-instruction SEH-framed routine using __EH_prolog3_GS. It allocates 0x120 bytes via 0xe53a29, saves three stack arguments into the object, calls memset, 0xe52e5d twice, 0xb467 twice (the in-family SEH constructor), 0xe0f919 twice, 0x110dd81 and 0xe0fa8f twice, 0xdedb5b, and more. The scout census records 185 decoded instructions and the 20 call sites.

These claims are static instruction-level observations over the full decoded body, retained
disassembly and scout census. Absolute data references are reported as image-base-relative
addresses; no quoted message or decoded parameter-name text is claimed unless the text itself
is present in the retained evidence. No claim is made about runtime behavior. The shared
helpers named above are identified only by their call edges; their own semantics are not
claimed here.

The twelve bodies form one directly evidenced SEH-framed dispatcher and
UI-handler family of BZCC 2.0.185. The resolver 0x32dd81 is shared by 0x1f07bc,
0x1f1cc4, 0x1f26af and 0x1f3204; the helper 0xdedb5b is shared by 0x1f1bdc,
0x1f1cc4, 0x1f2e7f and 0x1f3130. The trio 0x1f4c75, 0x1f5c5f and 0x1f6e60
are SEH frames with a 4-byte alloca, a 0xfe4d32 call and repeated 0x16b0a5
calls with 39/10/13 movss operations respectively. 0x1f1cc4 reaches the
in-family 0xb467 constructor twice, and 0x1f5c5f reaches 0xfd3204 twice.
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

## Disassembly excerpt (first 32 instructions of 185)
```asm
00fd1cc4 push 0x120
00fd1cc9 mov eax 0x1125259
00fd1cce call 0xe53a29
00fd1cd3 mov ebx ecx
00fd1cd5 mov ecx dword ptr [ebp + 0x10]
00fd1cd8 mov eax dword ptr [ebp + 8]
00fd1cdb mov esi dword ptr [ebp + 0xc]
00fd1cde mov dword ptr [ebx + 0x18] ecx
00fd1ce1 lea ecx [ebx + 0xd0]
00fd1ce7 mov dword ptr [ebp - 0x114] esi
00fd1ced mov dword ptr [ebx] 0x11b6f94
00fd1cf3 mov dword ptr [ebx + 0x20] eax
00fd1cf6 call 0xdfc5f3
00fd1cfb xor eax eax
00fd1cfd mov dword ptr [ebx + 0x188] esi
00fd1d03 push 0x400
00fd1d08 push eax
00fd1d09 mov byte ptr [ebx + 0x1bc] al
00fd1d0f mov dword ptr [ebx + 0x1fc] eax
00fd1d15 lea eax [ebx + 0x200]
00fd1d1b push eax
00fd1d1c call 0xe5458d
00fd1d21 add esp 0xc
00fd1d24 cmp dword ptr [0x12a23d0] 0
00fd1d2b jne 0xfd1d62
00fd1d2d push 0x20
00fd1d2f call 0xe52e5d
00fd1d34 mov edx eax
00fd1d36 pop ecx
00fd1d37 mov dword ptr [ebp - 0x118] edx
00fd1d3d and dword ptr [ebp - 4] 0
00fd1d41 xor eax eax
```

## Acceptance
The per-RVA result in [T-211 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t211.json) binds this
page, the capture, the exact body and an independent instruction-level review.
`python tools/check_t211.py --record` reproduces the byte, decode, call and page checks; a
structural PASS is not a semantic acceptance. All twelve pages share one boundary gate run at
the batch boundary.

## Limits
No page in this family counts a GPU candidate as accepted semantics; every claim above is
static instruction-level evidence, and no runtime observation supports any statement here.
