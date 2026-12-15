# FUN_00fe9ccd (0x209ccd)

- Ticket: T-176
- RVA: `0x209ccd` / VA: `0xfe9ccd` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 50 bytes, decoded 50 bytes, 14 instructions
- Body SHA256: `aaa599777ff8b0eb1af3e228da591e83dc5b62488838fbd8c1fc6e6255d18545`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-176-0x209ccd.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x209ccd.txt`

<!-- procedure-contracts: 0x209ccd -->

## Observed static contract
- Branches: calls_direct:4, calls_indirect:0, jumps_conditional:0, jumps_direct:1, returns:0
- Direct callees observed: 0x18787 (FUN_00df8787), 0x18787 (FUN_00df8787), 0x120ed (FUN_00df20ed), 0x120ed (FUN_00df20ed)
- Direct callers observed (2 total, sample): 0x321a1 (FUN_00e1219b), 0x33c0b (FUN_00e13bd2)
- Mnemonic profile (top): lea:5, call:4, mov:2, push:1, pop:1, jmp:1
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 0
- Image immediates referenced (sample): 0x11bc1bc, 0xdf8787, 0xdf8787, 0xdf20ed, 0xdf20ed, 0xdf20ed

## Supported behavioral claims
This body a 14-instruction destructor chain for the vtable 0x11bc1bc. It saves esi = ecx, stores 0x11bc1bc into [esi], calls 0xdf8787 on [esi + 0x6c] and [esi + 0x50], calls 0xdf20ed on [esi + 0x38] and [esi + 0x1c], then tail-jumps to 0xdf20ed on [esi + 4]. The scout census records 2 distinct direct call targets and no observed callers.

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

## Disassembly excerpt (first 32 instructions of 14)
```asm
00fe9ccd push esi
00fe9cce mov esi ecx
00fe9cd0 lea ecx [esi + 0x6c]
00fe9cd3 mov dword ptr [esi] 0x11bc1bc
00fe9cd9 call 0xdf8787
00fe9cde lea ecx [esi + 0x50]
00fe9ce1 call 0xdf8787
00fe9ce6 lea ecx [esi + 0x38]
00fe9ce9 call 0xdf20ed
00fe9cee lea ecx [esi + 0x1c]
00fe9cf1 call 0xdf20ed
00fe9cf6 lea ecx [esi + 4]
00fe9cf9 pop esi
00fe9cfa jmp 0xdf20ed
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
