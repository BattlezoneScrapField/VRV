# FUN_00fe9cff (0x209cff)

- Ticket: T-176
- RVA: `0x209cff` / VA: `0xfe9cff` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 98 bytes, decoded 98 bytes, 35 instructions
- Body SHA256: `c00a5ebfff5083f4b050f6c4a6ba3619841dcd09a805244d38a83a62c29e5ab5`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-176-0x209cff.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x209cff.txt`

<!-- procedure-contracts: 0x209cff -->

## Observed static contract
- Branches: calls_direct:1, calls_indirect:0, jumps_conditional:0, jumps_direct:0, returns:1
- Direct callees observed: 0x16406 (FUN_00df6406)
- Direct callers observed (2 total, sample): 0x20b711 (FUN_00feb6f4), 0x20c5ad (FUN_00fec5a2)
- Mnemonic profile (top): mov:23, push:5, pop:2, lea:1, call:1, xor:1, leave:1, ret:1
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 1
- Image immediates referenced (sample): 0x11870d8, 0x11bc1bc, 0xdf6406

## Supported behavioral claims
This body a 35-instruction constructor sharing the vtable 0x11bc1bc with the destructor 0x209ccd. It saves esi = ecx, stores 0x11bc1bc into [esi], calls 0xdf6406 with 0x11870d8 on [esi + 4], then initializes fields: [esi + 0x2c] = 0, [esi + 0x30] = 0xf, [esi + 0x1c] = 0, [esi + 0x4c] = 0xf, [esi + 0x48] = 0, [esi + 0x38] = 0, [esi + 0x50..0x58] = 0, [esi + 0x68] = 1, [esi + 0x6c..0x74] = 0, [esi + 0x78] = 1, [esi + 0x34] = 0 and [esi + 0x5c..0x64] = 0. The scout census records 1 distinct direct call target (0x16406) and no observed callers.

These claims are static instruction-level observations over the full decoded body, retained
disassembly and scout census. No literal string is quoted: the absolute data references in
this family did not resolve to readable NUL-terminated text in this capture, so every claim
rests on decoded operands, call targets and mnemonics only. No claim is made about behavior
at runtime. The shared helpers named above are only identified by their call edges; their
own semantics are not claimed here.

The twelve bodies form a directly observed interface-object construction, string-transliteration and fixed-stride record family. Two SEH-framed constructors (0x2071ed, 0x2072b0) zero a 0xb0-byte stack buffer and build objects through 0xfe6fdb and 0xfe70a4; the thin setter 0x207322 installs vtable 0x11bb6dc. A constructor/destructor pair 0x209cff/0x209ccd shares vtable 0x11bc1bc. The string transliterator 0x2073f8 maps bytes through the word table 0x117e0a0 and explicit code ranges into literal bytes, and is forwarded to by 0x20850e. Small-string helpers 0x209a82 and 0x20ae54 and the fixed-stride 0x70 record accessors 0x20ae07 and 0x20afd1 share the in-family helper 0xfe90b1 and the global array bounds [0x16bb53c]..[0x16bb540]. The 418-instruction dispatcher 0x20a53b binds the rest together through literal recognition, switch dispatch and the same 0xfe90b1 helper. All groupings rest on observed call edges, operands and mnemonics from the retained disassembly and scout census, with no runtime game behavior claimed.

## Unknowns
- The internal structure layouts and exact argument types are not established from bytes
  alone; only observed operands and call targets are reported.
- No stack layout, calling-convention detail beyond observed operands, or return-value
  contract is inferred where the disassembly does not show it.
- The absolute data references could not be read as text; no message or file tag is claimed.
- No runtime observation, allocation-size semantic or GPU/runtime equivalence is claimed.

## Disassembly excerpt (first 32 instructions of 35)
```asm
00fe9cff push ebp
00fe9d00 mov ebp esp
00fe9d02 push ecx
00fe9d03 push esi
00fe9d04 mov esi ecx
00fe9d06 push 0x11870d8
00fe9d0b mov dword ptr [ebp - 4] esi
00fe9d0e lea ecx [esi + 4]
00fe9d11 mov dword ptr [esi] 0x11bc1bc
00fe9d17 call 0xdf6406
00fe9d1c xor ecx ecx
00fe9d1e mov dword ptr [esi + 0x2c] ecx
00fe9d21 push 0xf
00fe9d23 pop eax
00fe9d24 mov dword ptr [esi + 0x30] eax
00fe9d27 mov byte ptr [esi + 0x1c] cl
00fe9d2a mov dword ptr [esi + 0x4c] eax
00fe9d2d mov eax esi
00fe9d2f mov dword ptr [esi + 0x48] ecx
00fe9d32 mov byte ptr [esi + 0x38] cl
00fe9d35 mov dword ptr [esi + 0x50] ecx
00fe9d38 mov dword ptr [esi + 0x54] ecx
00fe9d3b mov dword ptr [esi + 0x58] ecx
00fe9d3e mov dword ptr [esi + 0x68] 1
00fe9d45 mov dword ptr [esi + 0x6c] ecx
00fe9d48 mov dword ptr [esi + 0x70] ecx
00fe9d4b mov dword ptr [esi + 0x74] ecx
00fe9d4e mov byte ptr [esi + 0x78] 1
00fe9d52 mov byte ptr [esi + 0x34] cl
00fe9d55 mov dword ptr [esi + 0x5c] ecx
00fe9d58 mov dword ptr [esi + 0x60] ecx
00fe9d5b mov byte ptr [esi + 0x64] cl
```

## Acceptance
The per-RVA result in [T-176 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t176.json) binds this
page, the capture, the exact body and an independent instruction-level review.
`python tools/check_t176.py --record` reproduces the byte, decode, call and page checks; a
structural PASS is not a semantic acceptance. All twelve pages share one boundary gate run at
the batch boundary.

## Limits
No page in this family counts a GPU candidate as accepted semantics; every claim above is
static instruction-level evidence, and no runtime observation supports any statement here.
