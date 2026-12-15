# FUN_00fb9cb5 (0x1d9cb5)

- Ticket: T-177
- RVA: `0x1d9cb5` / VA: `0xfb9cb5` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 361 bytes, decoded 361 bytes, 124 instructions
- Body SHA256: `2f0fe4cd1a7ced64e0cfe38eef9cdf012c5e51ae39a2841621a6a49d1f31873d`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-177-0x1d9cb5.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1d9cb5.txt`

<!-- procedure-contracts: 0x1d9cb5 -->

## Observed static contract
- Branches: calls_direct:8, calls_indirect:0, jumps_conditional:14, jumps_direct:3, returns:1
- Direct callees observed: 0x1d9c0d (FUN_00fb9c0d), 0x1de5f1 (FUN_00fbe5f1), 0x1dd3ea (FUN_00fbd3ea), 0x1dd416 (FUN_00fbd416), 0x1e0858 (FUN_00fc0858), 0x1d9e1e (FUN_00fb9e1e), 0x1e07bc (FUN_00fc07bc), 0x1da2e9 (FUN_00fba2e9)
- Direct callers observed (1 total, sample): 0x1dbf75 (FUN_00fbbf50)
- Mnemonic profile (top): mov:29, push:18, cmp:12, call:8, add:8, lea:5, je:5, inc:5, pop:5, xor:4, shr:3, jmp:3
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 27
- Image immediates referenced (sample): 0xfb9c0d, 0xfb9e15, 0xfb9d15, 0xfbe5f1, 0xfb9d1d, 0xfb9d42, 0xfb9d42, 0xfb9d35

## Supported behavioral claims
This body a 124-instruction threshold filter that calls the in-set counter 0x1d9c0d. It zeroes two out parameters and calls 0x1d9c0d with [ebp + 0x10]; when the first count is zero it returns false. It computes a threshold as 0x3e8 divided by [0x12a8e18] + 0xc4, optionally adjusted through 0x1de5f1 with shifts and an idiv, then compares the two counts against the threshold and 0xfa. When the thresholds are satisfied it loops over count [0x129aa58], skips cells whose byte [ecx + [0x129aa54] + 0xc] equals 1, obtains a range via 0x1dd3ea / 0x1dd416, calls 0x1e0858 and 0x1da2e9, sets bl with mov bl 1 and calls 0x1e07bc on matched cells, then calls 0x1daf6a with the output. The scout census records 8 distinct direct call targets and no observed callers.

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

## Disassembly excerpt (first 32 instructions of 124)
```asm
00fb9cb5 push ebp
00fb9cb6 mov ebp esp
00fb9cb8 sub esp 0x10
00fb9cbb push ebx
00fb9cbc push esi
00fb9cbd push edi
00fb9cbe push dword ptr [ebp + 0x10]
00fb9cc1 lea eax [ebp - 4]
00fb9cc4 mov edi ecx
00fb9cc6 push eax
00fb9cc7 lea eax [ebp - 0xc]
00fb9cca push eax
00fb9ccb call 0xfb9c0d
00fb9cd0 cmp dword ptr [ebp - 4] 0
00fb9cd4 je 0xfb9e15
00fb9cda mov ecx dword ptr [0x12a8e18]
00fb9ce0 mov eax 0x3e8
00fb9ce5 cdq
00fb9ce6 idiv dword ptr [ecx + 0xc4]
00fb9cec cmp byte ptr [0x129aa0d] 0
00fb9cf3 mov esi eax
00fb9cf5 je 0xfb9d15
00fb9cf7 call 0xfbe5f1
00fb9cfc mov ecx eax
00fb9cfe xor edx edx
00fb9d00 shr ecx 1
00fb9d02 push 3
00fb9d04 lea ebx [eax + 1]
00fb9d07 inc ecx
00fb9d08 shr ebx 1
00fb9d0a add ebx eax
00fb9d0c mov eax esi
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
