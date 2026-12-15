# FUN_00f9ebfe (0x1bebfe)

- Ticket: T-179
- RVA: `0x1bebfe` / VA: `0xf9ebfe` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 179 bytes, decoded 179 bytes, 57 instructions
- Body SHA256: `d6bc7d1f352aff3b9161969afb0810bafc827221d595fe506c7d28a2f0c73b7d`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-179-0x1bebfe.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1bebfe.txt`

<!-- procedure-contracts: 0x1bebfe -->

## Observed static contract
- Branches: calls_direct:3, calls_indirect:0, jumps_conditional:9, jumps_direct:5, returns:1
- Direct callees observed: 0x1bf1e2 (FUN_00f9f1e2), 0x1bef36 (FUN_00f9ef36), 0x1e0187 (FUN_00fc0187)
- Direct callers observed (0 total, sample): none observed
- Mnemonic profile (top): mov:13, cmp:8, push:7, pop:5, jmp:5, jne:3, call:3, je:2, jl:2, add:2, and:1, ret:1
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 1
- Image immediates referenced (sample): 0xf9ec2f, 0x123da00, 0xf9ec2f, 0xf9ec32, 0xf9f1e2, 0x123dc48, 0xf9ec47, 0xf9ec24

## Supported behavioral claims
This body a 57-instruction guarded per-cell audit. It requires byte [0x12a229a] nonzero, [0x123da00] nonnegative and byte [0x129aa0d] zero, compares dword [0x123dc48] with 0xfffffc22, normalizes [ebp + 8] via 0x1bef36 and hashes it with 0xfc0187, rejects a match with [0x123da00], then scans cells at stride 0xf70 counting those whose dword at +0xc equals 5. It tail-calls 0xfb33a7 with the count; failure sinks are [0xb65ce68], [0xb65ce80], [0xb65ce78], [0xb65ce74] and [0xb65ce6c] through 0xf9f1e2. The scout census records 3 direct call sites and no observed callers.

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

## Disassembly excerpt (first 32 instructions of 57)
```asm
00f9ebfe push ebp
00f9ebff mov ebp esp
00f9ec01 cmp byte ptr [0x12a229a] 0
00f9ec08 push esi
00f9ec09 je 0xf9ec2f
00f9ec0b cmp dword ptr [0x123da00] 0
00f9ec12 jl 0xf9ec2f
00f9ec14 cmp byte ptr [0x129aa0d] 0
00f9ec1b jne 0xf9ec32
00f9ec1d push ecx
00f9ec1e mov ecx dword ptr [0xb65ce68]
00f9ec24 mov eax esp
00f9ec26 and dword ptr [eax] 0
00f9ec29 call 0xf9f1e2
00f9ec2e pop ecx
00f9ec2f pop esi
00f9ec30 pop ebp
00f9ec31 ret
00f9ec32 cmp dword ptr [0x123dc48] 0xfffffc22
00f9ec3c je 0xf9ec47
00f9ec3e push ecx
00f9ec3f mov ecx dword ptr [0xb65ce80]
00f9ec45 jmp 0xf9ec24
00f9ec47 mov ecx dword ptr [ebp + 8]
00f9ec4a call 0xf9ef36
00f9ec4f cmp eax 0x100
00f9ec54 jb 0xf9ec5f
00f9ec56 push ecx
00f9ec57 mov ecx dword ptr [0xb65ce78]
00f9ec5d jmp 0xf9ec24
00f9ec5f mov cl al
00f9ec61 call 0xfc0187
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
