# FUN_00f9dbb9 (0x1bdbb9)

- Ticket: T-179
- RVA: `0x1bdbb9` / VA: `0xf9dbb9` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 264 bytes, decoded 264 bytes, 84 instructions
- Body SHA256: `39cfa416796a0c849538dd2de8c6be37d30a0fe38848bd454e184d277a77c7f5`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-179-0x1bdbb9.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1bdbb9.txt`

<!-- procedure-contracts: 0x1bdbb9 -->

## Observed static contract
- Branches: calls_direct:8, calls_indirect:0, jumps_conditional:4, jumps_direct:3, returns:1
- Direct callees observed: 0x1e0187 (FUN_00fc0187), 0x1c6cad (FUN_00fa6cad), 0x1c6cd8 (FUN_00fa6cd8), 0x10844 (FUN_00df0844), 0x1bf1e2 (FUN_00f9f1e2), 0x1bcc5f (FUN_00f9cc5f), 0x10844 (FUN_00df0844), 0x1bf1e2 (FUN_00f9f1e2)
- Direct callers observed (1 total, sample): 0x1c7efb (unnamed)
- Mnemonic profile (top): push:19, mov:17, pop:9, call:8, add:7, imul:5, jmp:3, lea:3, je:3, test:2, cmp:2, and:2
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 4
- Image immediates referenced (sample): 0xfc0187, 0xf9dbdd, 0xf9dcb1, 0x123da00, 0xfa6cad, 0xfa6cd8, 0xf9dc8a, 0xf9dc70

## Supported behavioral claims
This body an 84-instruction validation routine using field cell + 0xc4. It hashes ecx via 0xfc0187 with sink [0xb65d050], calls 0xfa6cad and 0xfa6cd8 on cell + 0xc4 with out byte [ebp - 1], then formats 0x129aa60 via 0xdf0844 using [0xb65d1ec], [0xb65d054] or [0xb65d058], reports through 0xf9f1e2 and calls the in-set builder 0x1bcc5f with byte [cell + 0x11]. The scout census records 8 direct call sites and no observed callers.

These claims are static instruction-level observations over the full decoded body, retained
disassembly and scout census. No literal string is quoted: the absolute data references in
this family did not resolve to readable NUL-terminated text in this capture, so every claim
rests on decoded operands, call targets and mnemonics only. No claim is made about behavior
at runtime. The shared helpers named above are only identified by their call edges; their
own semantics are not claimed here.

The twelve bodies form a directly observed grid-cell name lookup, validation and message family. A common 0xf70-byte cell stride from base [0x129aa54] carries field bytes at +0x11/+0x12, dwords at +4/+8/+0xc and counters at +0x104/+0x148. Name categories are selected with hashes 0x111344a, 0xfc0187 and 0xfc01ff and resolved into table slots [0x117a050]/[0x117a060] or [0x129b398]. The two byte selectors 0x1bca2a and 0x1bcac7 differ by the ecx override; the 306-instruction descriptor builder 0x1bcc5f is the shared in-set callee of the validators 0x1bd989, 0x1bdaa0, 0x1bdbb9, 0x1bdcc1 and 0x1be80d. Formatters 0x1be3e9, 0x1be5cd and 0x1bebfe normalize names through 0x1bef36 and emit messages through 0xdf0844 and 0xf9f1e2, while 0x1bd721 walks per-cell fields. All groupings rest on observed call edges, operands and mnemonics from the retained disassembly and scout census, with no runtime game behavior claimed.

## Unknowns
- The internal structure layouts and exact argument types are not established from bytes
  alone; only observed operands and call targets are reported.
- No stack layout, calling-convention detail beyond observed operands, or return-value
  contract is inferred where the disassembly does not show it.
- The absolute data references could not be read as text; no message or file tag is claimed.
- No runtime observation, allocation-size semantic or GPU/runtime equivalence is claimed.

## Disassembly excerpt (first 32 instructions of 84)
```asm
00f9dbb9 push ebp
00f9dbba mov ebp esp
00f9dbbc push ecx
00f9dbbd push ecx
00f9dbbe push ebx
00f9dbbf push esi
00f9dbc0 mov ebx ecx
00f9dbc2 push edi
00f9dbc3 mov dword ptr [ebp - 8] ebx
00f9dbc6 call 0xfc0187
00f9dbcb mov edi eax
00f9dbcd test edi edi
00f9dbcf jns 0xf9dbdd
00f9dbd1 push ecx
00f9dbd2 mov ecx dword ptr [0xb65d050]
00f9dbd8 jmp 0xf9dcb1
00f9dbdd imul esi dword ptr [0x123da00] 0xf70
00f9dbe7 lea eax [ebp - 1]
00f9dbea push eax
00f9dbeb push ebx
00f9dbec add esi dword ptr [0x129aa54]
00f9dbf2 lea ecx [esi + 0xc4]
00f9dbf8 call 0xfa6cad
00f9dbfd push dword ptr [ebp - 8]
00f9dc00 lea ecx [esi + 0xc4]
00f9dc06 mov bl al
00f9dc08 call 0xfa6cd8
00f9dc0d test bl bl
00f9dc0f je 0xf9dc8a
00f9dc11 cmp byte ptr [0x129aa0d] 0
00f9dc18 je 0xf9dc70
00f9dc1a cmp byte ptr [ebp - 1] 0
```

## Acceptance
The per-RVA result in [T-179 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t179.json) binds this
page, the capture, the exact body and an independent instruction-level review.
`python tools/check_t179.py --record` reproduces the byte, decode, call and page checks; a
structural PASS is not a semantic acceptance. All twelve pages share one boundary gate run at
the batch boundary.

## Limits
No page in this family counts a GPU candidate as accepted semantics; every claim above is
static instruction-level evidence, and no runtime observation supports any statement here.
