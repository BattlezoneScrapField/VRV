# FUN_010abdf0 (0x2cbdf0)

- Ticket: T-175
- RVA: `0x2cbdf0` / VA: `0x10abdf0` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 277 bytes, decoded 277 bytes, 48 instructions
- Body SHA256: `758f2a40cab2ea7354084693e172231c0f396501f2c3333dd8c1fe04b2b12f54`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-175-0x2cbdf0.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x2cbdf0.txt`

<!-- procedure-contracts: 0x2cbdf0 -->

## Observed static contract
- Branches: calls_direct:2, calls_indirect:0, jumps_conditional:0, jumps_direct:0, returns:1
- Direct callees observed: 0x2b6e10 (FUN_01096e10), 0x2cbb30 (FUN_010abb30)
- Direct callers observed (0 total, sample): none observed
- Mnemonic profile (top): mov:32, push:7, pop:3, call:2, xor:1, lea:1, and:1, ret:1
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 4
- Image immediates referenced (sample): 0x112c2a3, 0x123c034, 0x1096e10, 0x11ccdfc, 0x10abb30

## Supported behavioral claims
This body a 48-instruction SEH- and cookie-framed initializer for an existing object. It installs the SEH handler 0x112c2a3 and a stack cookie, saves esi = ecx, calls 0x1096e10 and sets [esi] to vtable 0x11ccdfc. It clears the same field ranges as the constructor at [esi + 0x150..0x16c], [0x1e0..0x1fc] and [0x1d8..0x1dc], applies and dword [esi + 0x248] 0xffffffc3, sets [esi + 0x1d8] = esi and calls 0x10abb30, then returns esi. The scout census records 2 distinct direct call targets (0x2b6e10 and 0x2cbb30) and no observed callers.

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

## Disassembly excerpt (first 32 instructions of 48)
```asm
010abdf0 push ebp
010abdf1 mov ebp esp
010abdf3 push -1
010abdf5 push 0x112c2a3
010abdfa mov eax dword ptr fs:[0]
010abe00 push eax
010abe01 push ecx
010abe02 push esi
010abe03 mov eax dword ptr [0x123c034]
010abe08 xor eax ebp
010abe0a push eax
010abe0b lea eax [ebp - 0xc]
010abe0e mov dword ptr fs:[0] eax
010abe14 mov esi ecx
010abe16 mov dword ptr [ebp - 0x10] esi
010abe19 call 0x1096e10
010abe1e mov dword ptr [ebp - 4] 0
010abe25 mov ecx esi
010abe27 mov dword ptr [esi] 0x11ccdfc
010abe2d mov dword ptr [esi + 0x150] 0
010abe37 mov dword ptr [esi + 0x154] 0
010abe41 mov dword ptr [esi + 0x158] 0
010abe4b mov dword ptr [esi + 0x15c] 0
010abe55 mov dword ptr [esi + 0x160] 0
010abe5f mov dword ptr [esi + 0x164] 0
010abe69 mov dword ptr [esi + 0x168] 0
010abe73 mov dword ptr [esi + 0x16c] 0
010abe7d mov dword ptr [esi + 0x1ec] 0
010abe87 mov dword ptr [esi + 0x1e8] 0
010abe91 mov dword ptr [esi + 0x1e4] 0
010abe9b mov dword ptr [esi + 0x1e0] 0
010abea5 mov dword ptr [esi + 0x1fc] 0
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
