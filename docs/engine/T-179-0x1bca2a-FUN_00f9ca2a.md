# FUN_00f9ca2a (0x1bca2a)

- Ticket: T-179
- RVA: `0x1bca2a` / VA: `0xf9ca2a` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 157 bytes, decoded 157 bytes, 52 instructions
- Body SHA256: `2ab76f4406353b255c16e5614406dbc0f3625f323eab097eca3781004474a2c6`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-179-0x1bca2a.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1bca2a.txt`

<!-- procedure-contracts: 0x1bca2a -->

## Observed static contract
- Branches: calls_direct:8, calls_indirect:0, jumps_conditional:8, jumps_direct:1, returns:2
- Direct callees observed: 0x33344a (FUN_0111344a), 0x33426b (FUN_0111426b), 0x1d356b (FUN_00fb356b), 0x1e0187 (FUN_00fc0187), 0x1bf1e2 (FUN_00f9f1e2), 0x33344a (FUN_0111344a), 0x3341a8 (FUN_011141a8), 0x1eb6d3 (FUN_00fcb6d3)
- Direct callers observed (1 total, sample): 0x1c1c49 (FUN_00fa1b55)
- Mnemonic profile (top): mov:12, call:8, pop:5, test:5, push:4, cmp:3, jne:3, je:2, ret:2, movzx:1, js:1, jle:1
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 0
- Image immediates referenced (sample): 0x111344a, 0x111426b, 0xf9ca52, 0xf9ca54, 0xf9cac3, 0xf9ca6e, 0xf9ca6a, 0xfb356b

## Supported behavioral claims
This body a 52-instruction cell byte selector by named category. It hashes constant 0x7b2fbcea via 0x111344a/0x111426b into an index restricted to 0..2, and for index 1 calls 0xfb356b when byte [0x129aa29] is zero, returning bl=0xfe on success; for index 2 it reads byte [0x123d9e5], calls 0xfc0187 and, when the result is negative, reports through 0xf9f1e2 with ecx set to [0xb65cc38], hashes constant 0xf4aecafc via 0x111344a and 0x11141a8 and returns 0xfd. On a nonnegative index it multiplies by 0xf70, adds [0x129aa54] and reads byte [eax + 0x11] into bl. The scout census records 8 direct call sites and no observed callers.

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

## Disassembly excerpt (first 32 instructions of 52)
```asm
00f9ca2a push ebx
00f9ca2b push 0x7b2fbcea
00f9ca30 mov ebx 0xff
00f9ca35 call 0x111344a
00f9ca3a pop ecx
00f9ca3b mov ecx eax
00f9ca3d call 0x111426b
00f9ca42 movzx ecx byte ptr [0x129aa29]
00f9ca49 test eax eax
00f9ca4b js 0xf9ca52
00f9ca4d cmp eax 2
00f9ca50 jle 0xf9ca54
00f9ca52 xor eax eax
00f9ca54 test eax eax
00f9ca56 je 0xf9cac3
00f9ca58 cmp eax 1
00f9ca5b jne 0xf9ca6e
00f9ca5d test ecx ecx
00f9ca5f jne 0xf9ca6a
00f9ca61 call 0xfb356b
00f9ca66 test al al
00f9ca68 je 0xf9cac3
00f9ca6a mov bl 0xfe
00f9ca6c jmp 0xf9cac3
00f9ca6e cmp eax 2
00f9ca71 jne 0xf9cac3
00f9ca73 mov cl byte ptr [0x123d9e5]
00f9ca79 call 0xfc0187
00f9ca7e test eax eax
00f9ca80 jns 0xf9cab4
00f9ca82 push ecx
00f9ca83 mov ecx dword ptr [0xb65cc38]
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
