# FUN_00fb5bc9 (0x1d5bc9)

- Ticket: T-177
- RVA: `0x1d5bc9` / VA: `0xfb5bc9` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 231 bytes, decoded 231 bytes, 69 instructions
- Body SHA256: `5ef9f75b9c0b1d4c7ce90fddaab989108ae558e3ff3209af7439c7ea6630a612`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-177-0x1d5bc9.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1d5bc9.txt`

<!-- procedure-contracts: 0x1d5bc9 -->

## Observed static contract
- Branches: calls_direct:8, calls_indirect:0, jumps_conditional:5, jumps_direct:0, returns:1
- Direct callees observed: 0x181f6b (FUN_00f61f6b), 0x33344a (FUN_0111344a), 0x334225 (FUN_01114225), 0x1d8c57 (FUN_00fb8c57), 0x1cb230 (FUN_00fab230), 0x1cf816 (FUN_00faf816), 0x1cf885 (FUN_00faf885), 0x72e4c (__security_check_cookie)
- Direct callers observed (1 total, sample): 0xea603 (FUN_00eca49d)
- Mnemonic profile (top): mov:25, push:9, call:8, xor:4, cmp:4, pop:4, jne:2, movzx:2, add:2, sub:1, test:1, jle:1
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 12
- Image immediates referenced (sample): 0x123c034, 0x123d730, 0xfb5ca1, 0xfb5c92, 0xfb5c80, 0xfb5c80, 0xf61f6b, 0x111344a

## Supported behavioral claims
This body a 69-instruction cookie-framed field-update scan over the 0xf70-stride grid. It installs the stack cookie [0x123c034] xor ebp, tests global [0x123d730] and saves edx and ecx. When the global is zero, it loops over count [0x129aa58] reading byte [esi + edx + 0x12] with edx = [0x129aa54], compares it with the ecx argument, and on a match writes byte [esi + edx + 0x12] = al and, when byte [0x129aa0d] is nonzero, calls 0x1cb230 with the value, then hash-looks-up [ebx] with 0x111344a / 0x1114225 and builds a 6-byte packet at [ebp - 0xc] with byte 0x92 and the two field bytes [esi + edx + 0x11] and [esi + edx + 0x12], passing it to 0x1d8c57 with 6 and 0xedededed. It sets byte [0x129a9fc] = 1, advances esi by 0xf70 and ebx by 0x40, then calls 0x1cb230, 0x1cf816 and 0x1cf885 before the cookie check. The scout census records 8 distinct direct call targets and no observed callers.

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

## Disassembly excerpt (first 32 instructions of 69)
```asm
00fb5bc9 push ebp
00fb5bca mov ebp esp
00fb5bcc sub esp 0x14
00fb5bcf mov eax dword ptr [0x123c034]
00fb5bd4 xor eax ebp
00fb5bd6 mov dword ptr [ebp - 4] eax
00fb5bd9 cmp dword ptr [0x123d730] 0
00fb5be0 push ebx
00fb5be1 push esi
00fb5be2 push edi
00fb5be3 mov dword ptr [ebp - 0x14] edx
00fb5be6 mov dword ptr [ebp - 0x10] ecx
00fb5be9 jne 0xfb5ca1
00fb5bef mov ecx dword ptr [0x129aa58]
00fb5bf5 xor eax eax
00fb5bf7 mov edi eax
00fb5bf9 test ecx ecx
00fb5bfb jle 0xfb5c92
00fb5c01 mov esi eax
00fb5c03 mov ebx 0x129bb18
00fb5c08 mov edx dword ptr [0x129aa54]
00fb5c0e movzx eax byte ptr [esi + edx + 0x12]
00fb5c13 cmp eax dword ptr [ebp - 0x10]
00fb5c16 jne 0xfb5c80
00fb5c18 cmp byte ptr [0x129aa0d] 0
00fb5c1f mov eax dword ptr [ebp - 0x14]
00fb5c22 mov byte ptr [esi + edx + 0x12] al
00fb5c26 je 0xfb5c80
00fb5c28 mov ecx eax
00fb5c2a call 0xf61f6b
00fb5c2f movzx eax al
00fb5c32 push eax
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
