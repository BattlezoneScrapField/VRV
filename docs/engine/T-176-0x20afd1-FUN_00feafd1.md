# FUN_00feafd1 (0x20afd1)

- Ticket: T-176
- RVA: `0x20afd1` / VA: `0xfeafd1` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 59 bytes, decoded 59 bytes, 23 instructions
- Body SHA256: `c48a8241f463fd12e0c701342b141e7929de979739746af9ac9fb30a2d64d837`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-176-0x20afd1.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x20afd1.txt`

<!-- procedure-contracts: 0x20afd1 -->

## Observed static contract
- Branches: calls_direct:3, calls_indirect:0, jumps_conditional:0, jumps_direct:0, returns:1
- Direct callees observed: 0x322ea (FUN_00e122ea), 0x32290 (FUN_00e12290), 0x2090b1 (FUN_00fe90b1)
- Direct callers observed (1 total, sample): 0x11f722 (FUN_00eff6f4)
- Mnemonic profile (top): push:8, mov:5, call:3, pop:2, imul:1, add:1, lea:1, leave:1, ret:1
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 2
- Image immediates referenced (sample): 0xe122ea, 0xe12290, 0xfe90b1

## Supported behavioral claims
This body a 23-instruction fixed-stride record accessor mirroring 0x20ae07. It computes esi = [ebp + 8] * 0x70 + [0x16bb548], calls 0xe122ea with ecx = 0x16bb548 and esi, calls 0xe12290 with ecx = 0x16bb53c, esi and [ebp - 4], then calls the in-family helper 0xfe90b1 (0x2090b1). The scout census records 3 distinct direct call targets and no observed callers.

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

## Disassembly excerpt (first 32 instructions of 23)
```asm
00feafd1 push ebp
00feafd2 mov ebp esp
00feafd4 push ecx
00feafd5 push esi
00feafd6 imul esi dword ptr [ebp + 8] 0x70
00feafda push edi
00feafdb mov edi ecx
00feafdd mov ecx 0x16bb548
00feafe2 add esi dword ptr [0x16bb53c]
00feafe8 push esi
00feafe9 call 0xe122ea
00feafee push esi
00feafef lea eax [ebp - 4]
00feaff2 mov ecx 0x16bb53c
00feaff7 push eax
00feaff8 call 0xe12290
00feaffd push 1
00feafff mov ecx edi
00feb001 call 0xfe90b1
00feb006 pop edi
00feb007 pop esi
00feb008 leave
00feb009 ret 4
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
