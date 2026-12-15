# FUN_010afcb0 (0x2cfcb0)

- Ticket: T-175
- RVA: `0x2cfcb0` / VA: `0x10afcb0` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 450 bytes, decoded 450 bytes, 121 instructions
- Body SHA256: `e32f00166ddd859d0b67adf5bc76d46d39664705fccab172f3f503fd5e93fdfa`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-175-0x2cfcb0.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x2cfcb0.txt`

<!-- procedure-contracts: 0x2cfcb0 -->

## Observed static contract
- Branches: calls_direct:6, calls_indirect:10, jumps_conditional:10, jumps_direct:0, returns:1
- Direct callees observed: 0x7458d (memset), 0x2d6710 (FUN_010b6710), 0x2d6710 (FUN_010b6710), 0x2d6710 (FUN_010b6710), 0x2d6710 (FUN_010b6710), 0x2d6710 (FUN_010b6710)
- Direct callers observed (0 total, sample): none observed
- Mnemonic profile (top): mov:59, push:18, call:16, test:10, je:10, pop:4, add:1, cmp:1, cmovb:1, ret:1
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 16
- Image immediates referenced (sample): 0xe5458d, 0x10b6710, 0x1245d01, 0x1133140, 0x10afcea, 0x1245d01, 0x1133144, 0x10afd07

## Supported behavioral claims
This body a 121-instruction configuration-population routine with guarded global reads. It allocates 0x60 bytes through 0xe5458d into esi and repeatedly calls 0x10b6710 to obtain a config object. Around each field read it checks byte [0x1245d01] and, when set, calls the lock function at [0x1133140] with 0x13dc3c8 before the read and the unlock at [0x1133144] after. It copies config fields into esi: [edi + 0x120] into [esi + 0x58], [eax + 0x11c] into [esi + 0x20], [eax + 0x58] into [esi + 0x3c], [eax + 0x124] clamped to at least 1 into [esi + 0x2c], and [eax + 0x128] into [esi + 0x30]. It also stores constants [esi + 8] = 1, [esi + 0x14] = 0x258, [esi + 0x10] = 0x320, [esi + 0x34] = 0x20, [esi + 0x38] = 2, [esi + 0x48] = 2, [esi + 0x40] = 1, and zeroes [esi + 0x4c], [0xc], [0x54], [0x18], [0x1c], [0x28], [0x24], [0x44] and [0x50]. The scout census records 2 distinct direct call targets (0x2d6710 and 0x7458d) and no observed callers.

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

## Disassembly excerpt (first 32 instructions of 121)
```asm
010afcb0 push ebp
010afcb1 mov ebp esp
010afcb3 push ecx
010afcb4 push ebx
010afcb5 push esi
010afcb6 push edi
010afcb7 push 0x60
010afcb9 mov esi ecx
010afcbb push 0
010afcbd push esi
010afcbe call 0xe5458d
010afcc3 add esp 0xc
010afcc6 call 0x10b6710
010afccb mov cl byte ptr [0x1245d01]
010afcd1 mov edi eax
010afcd3 mov ebx dword ptr [0x1133140]
010afcd9 test cl cl
010afcdb je 0x10afcea
010afcdd push 0x13dc3c8
010afce2 call ebx
010afce4 mov cl byte ptr [0x1245d01]
010afcea mov eax dword ptr [edi + 0x120]
010afcf0 mov edi dword ptr [0x1133144]
010afcf6 mov dword ptr [ebp - 4] eax
010afcf9 test cl cl
010afcfb je 0x10afd07
010afcfd push 0x13dc3c8
010afd02 call edi
010afd04 mov eax dword ptr [ebp - 4]
010afd07 mov dword ptr [esi + 0x58] eax
010afd0a mov dword ptr [esi + 0x4c] 0
010afd11 mov dword ptr [esi + 8] 1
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
