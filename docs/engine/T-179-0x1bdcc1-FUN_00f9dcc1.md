# FUN_00f9dcc1 (0x1bdcc1)

- Ticket: T-179
- RVA: `0x1bdcc1` / VA: `0xf9dcc1` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 258 bytes, decoded 258 bytes, 83 instructions
- Body SHA256: `9859f3ab7fba53ec33134b9874ffbce534e2612df0b70e0008bbc0440224f78a`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-179-0x1bdcc1.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1bdcc1.txt`

<!-- procedure-contracts: 0x1bdcc1 -->

## Observed static contract
- Branches: calls_direct:8, calls_indirect:0, jumps_conditional:5, jumps_direct:4, returns:1
- Direct callees observed: 0x1e0187 (FUN_00fc0187), 0x1c6c51 (FUN_00fa6c51), 0x1c6c73 (FUN_00fa6c73), 0x10844 (FUN_00df0844), 0x1bf1e2 (FUN_00f9f1e2), 0x1bcc5f (FUN_00f9cc5f), 0x10844 (FUN_00df0844), 0x1bf1e2 (FUN_00f9f1e2)
- Direct callers observed (2 total, sample): 0x1c7b0f (unnamed), 0x1ec385 (FUN_00fcc15b)
- Mnemonic profile (top): push:19, mov:15, pop:9, call:8, add:7, imul:5, jmp:4, cmp:3, je:3, test:2, and:2, jns:1
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 3
- Image immediates referenced (sample): 0xfc0187, 0xf9dce4, 0xf9ddb3, 0x123da00, 0xf9dd0a, 0xf9ddb3, 0xfa6c51, 0xf9dd30

## Supported behavioral claims
This body an 83-instruction validation routine parallel to 0x1bdaa0 but testing dword [cell + 0x104] below 0x20. It hashes ecx via 0xfc0187 with sink [0xb65d040], rejects with [0xb65d044], calls 0xfa6c51 and 0xfa6c73 on cell + 0xc4, formats 0x129aa60 via 0xdf0844 using [0xb65d048], [0xb65d1e8] or [0xb65d04c], reports through 0xf9f1e2 and calls the in-set builder 0x1bcc5f with byte [cell + 0x11]. The scout census records 8 direct call sites and no observed callers.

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

## Disassembly excerpt (first 32 instructions of 83)
```asm
00f9dcc1 push ebp
00f9dcc2 mov ebp esp
00f9dcc4 push ecx
00f9dcc5 push ebx
00f9dcc6 push esi
00f9dcc7 push edi
00f9dcc8 mov dword ptr [ebp - 4] edx
00f9dccb mov ebx ecx
00f9dccd call 0xfc0187
00f9dcd2 mov edi eax
00f9dcd4 test edi edi
00f9dcd6 jns 0xf9dce4
00f9dcd8 push ecx
00f9dcd9 mov ecx dword ptr [0xb65d040]
00f9dcdf jmp 0xf9ddb3
00f9dce4 imul eax dword ptr [0x123da00] 0xf70
00f9dcee mov esi dword ptr [0x129aa54]
00f9dcf4 cmp dword ptr [eax + esi + 0x104] 0x20
00f9dcfc jb 0xf9dd0a
00f9dcfe push ecx
00f9dcff mov ecx dword ptr [0xb65d044]
00f9dd05 jmp 0xf9ddb3
00f9dd0a lea ecx [esi + 0xc4]
00f9dd10 add ecx eax
00f9dd12 push ebx
00f9dd13 call 0xfa6c51
00f9dd18 test al al
00f9dd1a je 0xf9dd30
00f9dd1c imul eax edi 0xf70
00f9dd22 add esi 0x14
00f9dd25 add eax esi
00f9dd27 push eax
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
