# FUN_00f9cac7 (0x1bcac7)

- Ticket: T-179
- RVA: `0x1bcac7` / VA: `0xf9cac7` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 166 bytes, decoded 166 bytes, 56 instructions
- Body SHA256: `4234c14dff7ba34ea243434e882e061dec7b7c23214c3980e33e751ed84d23ee`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-179-0x1bcac7.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1bcac7.txt`

<!-- procedure-contracts: 0x1bcac7 -->

## Observed static contract
- Branches: calls_direct:8, calls_indirect:0, jumps_conditional:8, jumps_direct:2, returns:1
- Direct callees observed: 0x33344a (FUN_0111344a), 0x33426b (FUN_0111426b), 0x1d356b (FUN_00fb356b), 0x1e0187 (FUN_00fc0187), 0x1bf1e2 (FUN_00f9f1e2), 0x33344a (FUN_0111344a), 0x3341a8 (FUN_011141a8), 0x1eb6d3 (FUN_00fcb6d3)
- Direct callers observed (1 total, sample): 0x1bc8c2 (FUN_00f9c78b)
- Mnemonic profile (top): mov:13, call:8, test:6, push:5, pop:5, cmp:3, jne:3, je:2, jmp:2, movzx:1, cmovns:1, js:1
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 0
- Image immediates referenced (sample): 0x111344a, 0x111426b, 0xf9caf7, 0xf9caf9, 0xf9cb68, 0xf9cb13, 0xf9cb0f, 0xfb356b

## Supported behavioral claims
This body a 56-instruction ecx-override variant of 0x1bca2a. It saves esi = ecx, hashes 0x7dca4afd into the category index and uses cmovns to replace the index with esi when esi is nonnegative; otherwise the body mirrors 0x1bca2a, with the same 0xfb356b guard, 0xfc0187 lookup, 0xf9f1e2 error report, 0xf4aecafc hash and byte [0x129aa54] + index*0xf70 + 0x11 result. The scout census records 8 direct call sites and no observed callers.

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

## Disassembly excerpt (first 32 instructions of 56)
```asm
00f9cac7 push ebx
00f9cac8 push esi
00f9cac9 push 0x7dca4afd
00f9cace mov esi ecx
00f9cad0 mov ebx 0xff
00f9cad5 call 0x111344a
00f9cada pop ecx
00f9cadb mov ecx eax
00f9cadd call 0x111426b
00f9cae2 movzx ecx byte ptr [0x129aa29]
00f9cae9 test esi esi
00f9caeb cmovns eax esi
00f9caee test eax eax
00f9caf0 js 0xf9caf7
00f9caf2 cmp eax 2
00f9caf5 jle 0xf9caf9
00f9caf7 xor eax eax
00f9caf9 test eax eax
00f9cafb je 0xf9cb68
00f9cafd cmp eax 1
00f9cb00 jne 0xf9cb13
00f9cb02 test ecx ecx
00f9cb04 jne 0xf9cb0f
00f9cb06 call 0xfb356b
00f9cb0b test al al
00f9cb0d je 0xf9cb68
00f9cb0f mov bl 0xfe
00f9cb11 jmp 0xf9cb68
00f9cb13 cmp eax 2
00f9cb16 jne 0xf9cb68
00f9cb18 mov cl byte ptr [0x123d9e5]
00f9cb1e call 0xfc0187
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
