# FUN_00fba4f9 (0x1da4f9)

- Ticket: T-177
- RVA: `0x1da4f9` / VA: `0xfba4f9` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 174 bytes, decoded 174 bytes, 61 instructions
- Body SHA256: `18d934925c99db5495148bb6df360282ce93d9ec8f3c5ab6f92f09d7604a9d48`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-177-0x1da4f9.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1da4f9.txt`

<!-- procedure-contracts: 0x1da4f9 -->

## Observed static contract
- Branches: calls_direct:3, calls_indirect:0, jumps_conditional:5, jumps_direct:0, returns:1
- Direct callees observed: 0x1da6b8 (FUN_00fba6b8), 0x1dd3ea (FUN_00fbd3ea), 0x1daf6a (FUN_00fbaf6a)
- Direct callers observed (1 total, sample): 0x1dc17e (FUN_00fbbfa1)
- Mnemonic profile (top): mov:17, push:13, cmp:6, pop:4, imul:3, call:3, inc:2, ja:1, xor:1, movzx:1, cmove:1, lea:1
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 11
- Image immediates referenced (sample): 0xfba5a0, 0xfba5a0, 0xfba59a, 0xfba6b8, 0xfbd3ea, 0xfba597, 0xfbaf6a, 0xfba54f

## Supported behavioral claims
This body a 61-instruction bounded grid write with a 0xf cap. It checks edi against 0xf and returns without change when above. It computes row offset edx = edi*0xf70, selects al = 5 when byte [0x129aa0d] is zero, and stores the argument ecx into [edx + [0x129aa54] + 0x7c]. It loops esi from the third argument to esi + 2, computing ring slot (esi & 0x1ff)*0x1f0 plus edi*0x3e010 and testing byte [ecx + [ebx + 0x1f0] + 0x2b]. On a clear byte it increments dword [edx + [0x129aa54] + 0xc0], calls 0x1da6b8 and 0x1dd3ea with edi, and when esi exceeds the returned bound calls 0x1daf6a with esi and edi. The scout census records 3 distinct direct call targets and no observed callers.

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

## Disassembly excerpt (first 32 instructions of 61)
```asm
00fba4f9 push ebp
00fba4fa mov ebp esp
00fba4fc push ecx
00fba4fd push ecx
00fba4fe push ebx
00fba4ff push esi
00fba500 push edi
00fba501 mov edi dword ptr [ebp + 0xc]
00fba504 mov ebx ecx
00fba506 cmp edi 0xf
00fba509 ja 0xfba5a0
00fba50f mov esi dword ptr [ebp + 0x10]
00fba512 xor al al
00fba514 cmp byte ptr [0x129aa0d] 0
00fba51b movzx eax al
00fba51e push 5
00fba520 pop ecx
00fba521 cmove eax ecx
00fba524 mov ecx dword ptr [ebp + 8]
00fba527 imul edx edi 0xf70
00fba52d mov byte ptr [ebp - 4] al
00fba530 mov eax dword ptr [0x129aa54]
00fba535 mov dword ptr [ebp + 0xc] edx
00fba538 mov dword ptr [edx + eax + 0x7c] ecx
00fba53c lea eax [esi + 2]
00fba53f mov dword ptr [ebp + 0x10] eax
00fba542 cmp esi eax
00fba544 jge 0xfba5a0
00fba546 imul eax edi 0x3e010
00fba54c mov dword ptr [ebp + 8] eax
00fba54f mov eax esi
00fba551 and eax 0x1ff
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
