# FUN_00fb9c0d (0x1d9c0d)

- Ticket: T-177
- RVA: `0x1d9c0d` / VA: `0xfb9c0d` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 168 bytes, decoded 168 bytes, 62 instructions
- Body SHA256: `ad0df59b030f3fe93478a060f08032783f2fec551aa623d05f6a94ca7b95dade`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-177-0x1d9c0d.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1d9c0d.txt`

<!-- procedure-contracts: 0x1d9c0d -->

## Observed static contract
- Branches: calls_direct:3, calls_indirect:0, jumps_conditional:8, jumps_direct:0, returns:1
- Direct callees observed: 0x1dd3ea (FUN_00fbd3ea), 0x1dd416 (FUN_00fbd416), 0x1e0858 (FUN_00fc0858)
- Direct callers observed (1 total, sample): 0x1d9ccb (FUN_00fb9cb5)
- Mnemonic profile (top): mov:18, push:7, cmp:7, add:4, inc:4, call:3, pop:3, jle:2, jne:2, sub:1, xor:1, jg:1
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 19
- Image immediates referenced (sample): 0xfb9cae, 0xfbd3ea, 0xfbd416, 0xfb9c9b, 0xfc0858, 0xfb9c8c, 0xfb9c7e, 0xfb9c8a

## Supported behavioral claims
This body a 62-instruction two-counter scan helper. It zeroes output dwords [ebx] and [edi], loops over count [0x129aa58] with row stride 0x3e010, and for each row calls 0x1dd3ea and the in-family range helper 0x1dd416 to obtain an inclusive index range. For each index it computes ring slot (index & 0x1ff)*0xf70 and calls 0x1e0858 with a 4-byte out parameter; on a true result it increments [ebx] when the output dword equals 0, and increments [edi] unless byte [ebp + 0x10] is nonzero and the output dword is at least 5. It returns with ret 0xc. The scout census records 3 distinct direct call targets and no observed callers; the in-set caller is 0x1d9cb5.

These claims are static instruction-level observations over the full decoded body, retained
disassembly and scout census. No literal string is quoted: the absolute data references in
this family did not resolve to readable NUL-terminated text in this capture, so every claim
rests on decoded operands, call targets and mnemonics only. No claim is made about behavior
at runtime. The shared helpers named above are only identified by their call edges; their
own semantics are not claimed here.

The twelve bodies form a directly observed grid/cell spatial tracking family. The shared layout uses 0xf70-byte cells, 0x3e010-byte rows and a 0x1ff ring index with 0x1f0-byte ring slots, reached through globals [0x129aa54] (cell base) and [0x129aa58] (cell count). Two lazy singleton getters 0x1d6c85 and 0x1d6d91 build import-backed objects guarded by [0xb673d33]/[0xb673f3c] and [0xb673d32]/[0xb673d34]; 0x1d8d1f calls 0x1d6d91. Flag helpers 0x1d51ca and 0x1d5851 toggle bit 0 of hash-lookup results, while 0x1d5bc9 and 0x1d33a7 update and serialize cell fields through the shared 0x1d8c57 packet writer. The 369-instruction serializer 0x1d790f writes name and ring-slot records, and 0x1d9c0d/0x1d9cb5/0x1da4f9 scan, filter and write cells, with in-set edges 0x1d8d1f -> 0x1d6d91 and 0x1d9cb5 -> 0x1d9c0d. All groupings rest on observed call edges, operands and mnemonics from the retained disassembly and scout census, with no runtime game behavior claimed.

## Unknowns
- The internal structure layouts and exact argument types are not established from bytes
  alone; only observed operands and call targets are reported.
- No stack layout, calling-convention detail beyond observed operands, or return-value
  contract is inferred where the disassembly does not show it.
- The absolute data references could not be read as text; no message or file tag is claimed.
- No runtime observation, allocation-size semantic or GPU/runtime equivalence is claimed.

## Disassembly excerpt (first 32 instructions of 62)
```asm
00fb9c0d push ebp
00fb9c0e mov ebp esp
00fb9c10 sub esp 0x10
00fb9c13 push ebx
00fb9c14 mov ebx dword ptr [ebp + 8]
00fb9c17 push esi
00fb9c18 push edi
00fb9c19 mov edi dword ptr [ebp + 0xc]
00fb9c1c xor esi esi
00fb9c1e mov dword ptr [ebp - 0x10] ecx
00fb9c21 mov dword ptr [ebp - 8] esi
00fb9c24 mov dword ptr [ebx] esi
00fb9c26 mov dword ptr [edi] esi
00fb9c28 cmp dword ptr [0x129aa58] esi
00fb9c2e jle 0xfb9cae
00fb9c30 mov dword ptr [ebp + 8] esi
00fb9c33 push esi
00fb9c34 call 0xfbd3ea
00fb9c39 push esi
00fb9c3a mov dword ptr [ebp - 4] eax
00fb9c3d call 0xfbd416
00fb9c42 mov edx eax
00fb9c44 cmp edx dword ptr [ebp - 4]
00fb9c47 jg 0xfb9c9b
00fb9c49 mov ecx dword ptr [ecx + 0x1f0]
00fb9c4f mov esi dword ptr [ebp + 8]
00fb9c52 mov dword ptr [ebp - 0xc] ecx
00fb9c55 lea eax [ebp + 0xc]
00fb9c58 add ecx 0x10
00fb9c5b push eax
00fb9c5c mov eax edx
00fb9c5e and eax 0x1ff
```

## Acceptance
The per-RVA result in [T-177 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t177.json) binds this
page, the capture, the exact body and an independent instruction-level review.
`python tools/check_t177.py --record` reproduces the byte, decode, call and page checks; a
structural PASS is not a semantic acceptance. All twelve pages share one boundary gate run at
the batch boundary.

## Limits
No page in this family counts a GPU candidate as accepted semantics; every claim above is
static instruction-level evidence, and no runtime observation supports any statement here.
