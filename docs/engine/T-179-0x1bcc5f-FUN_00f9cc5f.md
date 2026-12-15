# FUN_00f9cc5f (0x1bcc5f)

- Ticket: T-179
- RVA: `0x1bcc5f` / VA: `0xf9cc5f` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 1135 bytes, decoded 1135 bytes, 306 instructions
- Body SHA256: `94aaea855b778a924c1155650bf648b56f6c927d9ee49f5730e2076e0c49a72a`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-179-0x1bcc5f.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1bcc5f.txt`

<!-- procedure-contracts: 0x1bcc5f -->

## Observed static contract
- Branches: calls_direct:15, calls_indirect:1, jumps_conditional:44, jumps_direct:6, returns:1
- Direct callees observed: 0x74575 (memcpy), 0x74575 (memcpy), 0x1e01ff (FUN_00fc01ff), 0x1e01ff (FUN_00fc01ff), 0x1bc406 (FUN_00f9c406), 0x74575 (memcpy), 0x1e0187 (FUN_00fc0187), 0x1e0187 (FUN_00fc0187)
- Direct callers observed (29 total, sample): 0x1bc9e8 (FUN_00f9c78b), 0x1bd658 (unnamed), 0x1bd671 (unnamed), 0x1bda51 (FUN_00f9d989), 0x1bdb81 (FUN_00f9daa0), 0x1bdc68 (FUN_00f9dbb9)
- Mnemonic profile (top): mov:88, push:35, cmp:28, jne:16, call:16, xor:15, lea:13, test:13, inc:11, je:8, sub:7, add:6
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 54
- Image immediates referenced (sample): 0x123c034, 0xf9ccbd, 0xf9ccbd, 0x123da00, 0xf9ccc2, 0xf9d0bf, 0xf9cce0, 0xe54575

## Supported behavioral claims
This body a 306-instruction cookie-framed cell-name descriptor builder, the largest in this family. It copies the two arguments cl and dl, substitutes byte [0x129aa54] + [0x123da00]*0xf70 + 0x11 for cl when cl equals dl and byte [0x129aa0d] is zero, measures the name at [ebp + 8] up to 0xfa bytes into a zeroed 0xfa-byte buffer, formats it into a 0x12c-byte structure through import [0x1133d68], hashes the category bytes through 0xfc01ff twice and xors with [ecx + 0x68c] from [0x12a21a0]. It allocates a 0x86-byte object through 0xf9c406, stores bytes 4..7 and the string at offset 8, then branches on byte [0x129aa0d]: when zero it sends a descriptor through 0xfb8c57; otherwise it resolves the category with 0xfc0187 and, on bl 0xfe, checks 0xfb356b and byte [0x129aa29], scans cells comparing byte +0x12 against table [0x129b398] via 0xfb8c57 or 0xeb2ee7, or on bl 0xff matches range tables [0x117a050] and [0x117a060]. Tail zeroes both scratch buffers and unwinds through 0xe52e4c. The scout census records 15 direct call sites and no observed callers.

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

## Disassembly excerpt (first 32 instructions of 306)
```asm
00f9cc5f push ebp
00f9cc60 mov ebp esp
00f9cc62 sub esp 0x248
00f9cc68 mov eax dword ptr [0x123c034]
00f9cc6d xor eax ebp
00f9cc6f mov dword ptr [ebp - 4] eax
00f9cc72 push ebx
00f9cc73 mov al cl
00f9cc75 mov byte ptr [ebp - 0x232] dl
00f9cc7b push esi
00f9cc7c mov esi dword ptr [ebp + 8]
00f9cc7f mov edx 0xfa
00f9cc84 mov byte ptr [ebp - 0x23d] al
00f9cc8a mov dword ptr [ebp - 0x238] esi
00f9cc90 mov byte ptr [ebp - 0x231] al
00f9cc96 push edi
00f9cc97 cmp al dl
00f9cc99 jne 0xf9ccbd
00f9cc9b cmp byte ptr [0x129aa0d] 0
00f9cca2 jne 0xf9ccbd
00f9cca4 imul ecx dword ptr [0x123da00] 0xf70
00f9ccae mov eax dword ptr [0x129aa54]
00f9ccb3 mov al byte ptr [ecx + eax + 0x11]
00f9ccb7 mov byte ptr [ebp - 0x231] al
00f9ccbd mov ecx esi
00f9ccbf lea edi [ecx + 1]
00f9ccc2 mov al byte ptr [ecx]
00f9ccc4 inc ecx
00f9ccc5 test al al
00f9ccc7 jne 0xf9ccc2
00f9ccc9 sub ecx edi
00f9cccb mov ebx edx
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
