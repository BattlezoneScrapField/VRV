# FUN_00f9daa0 (0x1bdaa0)

- Ticket: T-179
- RVA: `0x1bdaa0` / VA: `0xf9daa0` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 281 bytes, decoded 281 bytes, 87 instructions
- Body SHA256: `188ab3f689adfcb47be4e657bddd340c5d2eac0b0fa36302b63ec9bdf5d1b481`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-179-0x1bdaa0.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1bdaa0.txt`

<!-- procedure-contracts: 0x1bdaa0 -->

## Observed static contract
- Branches: calls_direct:9, calls_indirect:0, jumps_conditional:6, jumps_direct:4, returns:1
- Direct callees observed: 0x1e0187 (FUN_00fc0187), 0x1c6c51 (FUN_00fa6c51), 0x1c6c73 (FUN_00fa6c73), 0x1c2575 (FUN_00fa2575), 0x10844 (FUN_00df0844), 0x1bf1e2 (FUN_00f9f1e2), 0x1bcc5f (FUN_00f9cc5f), 0x10844 (FUN_00df0844)
- Direct callers observed (2 total, sample): 0x1c793e (unnamed), 0x1ec3ae (FUN_00fcc15b)
- Mnemonic profile (top): push:19, mov:16, call:9, pop:9, add:7, imul:5, jmp:4, cmp:4, je:3, test:2, and:2, jns:1
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 3
- Image immediates referenced (sample): 0xfc0187, 0xf9dac3, 0xf9dba9, 0x123da00, 0xf9dae9, 0xf9dba9, 0xfa6c51, 0xf9db12

## Supported behavioral claims
This body an 87-instruction validation routine parallel to 0x1bd989 but keyed on edx. It hashes ecx via 0xfc0187 with error sink [0xb65d1c4], rejects cell field dword [cell + 0x148] below 0x20 with sink [0xb65d1c0], calls 0xfa6c51 and 0xfa6c73 on cell + 0x108, and on the branches formats 0x129aa60 through 0xdf0844 with literals [0xb65d1b0], [0xb65d1e0] or [0xb65d1ac], reports via 0xf9f1e2 and calls the in-set builder 0x1bcc5f with byte [cell + 0x11]. The scout census records 9 direct call sites and no observed callers.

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

## Disassembly excerpt (first 32 instructions of 87)
```asm
00f9daa0 push ebp
00f9daa1 mov ebp esp
00f9daa3 push ecx
00f9daa4 push ebx
00f9daa5 push esi
00f9daa6 push edi
00f9daa7 mov dword ptr [ebp - 4] edx
00f9daaa mov ebx ecx
00f9daac call 0xfc0187
00f9dab1 mov edi eax
00f9dab3 test edi edi
00f9dab5 jns 0xf9dac3
00f9dab7 push ecx
00f9dab8 mov ecx dword ptr [0xb65d1c4]
00f9dabe jmp 0xf9dba9
00f9dac3 imul eax dword ptr [0x123da00] 0xf70
00f9dacd mov esi dword ptr [0x129aa54]
00f9dad3 cmp dword ptr [eax + esi + 0x148] 0x20
00f9dadb jb 0xf9dae9
00f9dadd push ecx
00f9dade mov ecx dword ptr [0xb65d1c0]
00f9dae4 jmp 0xf9dba9
00f9dae9 lea ecx [esi + 0x108]
00f9daef add ecx eax
00f9daf1 push ebx
00f9daf2 call 0xfa6c51
00f9daf7 test al al
00f9daf9 je 0xf9db12
00f9dafb imul eax edi 0xf70
00f9db01 add esi 0x14
00f9db04 add eax esi
00f9db06 push eax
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
