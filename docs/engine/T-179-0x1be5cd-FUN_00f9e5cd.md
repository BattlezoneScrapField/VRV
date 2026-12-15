# FUN_00f9e5cd (0x1be5cd)

- Ticket: T-179
- RVA: `0x1be5cd` / VA: `0xf9e5cd` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 576 bytes, decoded 576 bytes, 166 instructions
- Body SHA256: `3cbc0f762020f9c5b75a4f899aac46f57fab8694cbdc2e5110e8e619906a4b3c`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-179-0x1be5cd.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1be5cd.txt`

<!-- procedure-contracts: 0x1be5cd -->

## Observed static contract
- Branches: calls_direct:24, calls_indirect:0, jumps_conditional:8, jumps_direct:3, returns:1
- Direct callees observed: 0x73a29 (__EH_prolog3_GS), 0x1bef36 (FUN_00f9ef36), 0x1bf1e2 (FUN_00f9f1e2), 0x1e0187 (FUN_00fc0187), 0x10844 (FUN_00df0844), 0x16406 (FUN_00df6406), 0x1bee17 (FUN_00f9ee17), 0x1bf1e2 (FUN_00f9f1e2)
- Direct callers observed (0 total, sample): none observed
- Mnemonic profile (top): push:41, mov:31, call:24, cmp:8, and:8, pop:8, lea:8, add:8, movzx:5, jmp:3, test:3, je:3
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 11
- Image immediates referenced (sample): 0x1123fb0, 0xe53a29, 0xf9ef36, 0xf9e602, 0xf9f1e2, 0xf9e807, 0xf9e807, 0xfc0187

## Supported behavioral claims
This body a 166-instruction cell-description formatter. It allocates 0x120 bytes via 0xe53a29, normalizes the name through 0x1bef36 and hashes it with 0xfc0187. It formats the field at cell + 0x14 and byte [cell + 0x11] through 0xdf0844 with literal [0xb65cc40], builds a small descriptor at [ebp - 0x128] through 0x1bee17 and reports it via 0xf9f1e2. It formats dword [cell + 0x68], the pair at +0x50/+0x54, bytes +0x11/+0x12, dwords +4/+8/+0xc, and values from 0x1dd3ea/0x1dd416 through 0xdf0844 with literals 0x11aa330, 0x11adbc0, 0x11adbe4 and 0x11adc00, gated by bytes [0x129a9fb] and [0x129aa29] and the range tables [0x117a050]/[0x117a060]. It closes with 0xdf20ed and 0xe539d3. The scout census records 24 direct call sites and no observed callers.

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

## Disassembly excerpt (first 32 instructions of 166)
```asm
00f9e5cd push 0x120
00f9e5d2 mov eax 0x1123fb0
00f9e5d7 call 0xe53a29
00f9e5dc mov ecx dword ptr [ebp + 8]
00f9e5df call 0xf9ef36
00f9e5e4 cmp eax 0x100
00f9e5e9 jne 0xf9e602
00f9e5eb push ecx
00f9e5ec mov ecx dword ptr [0xb65cc3c]
00f9e5f2 mov eax esp
00f9e5f4 and dword ptr [eax] 0
00f9e5f7 call 0xf9f1e2
00f9e5fc pop ecx
00f9e5fd jmp 0xf9e807
00f9e602 cmp eax 0xf0
00f9e607 jae 0xf9e807
00f9e60d mov cl al
00f9e60f call 0xfc0187
00f9e614 mov edi eax
00f9e616 test edi edi
00f9e618 js 0xf9e807
00f9e61e mov edx dword ptr [0x129aa54]
00f9e624 mov ebx 0x129aa60
00f9e629 imul esi edi 0xf70
00f9e62f lea ecx [edx + 0x14]
00f9e632 add ecx esi
00f9e634 push ecx
00f9e635 movzx ecx byte ptr [esi + edx + 0x11]
00f9e63a push ecx
00f9e63b push dword ptr [0xb65cc40]
00f9e641 push ebx
00f9e642 call 0xdf0844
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
