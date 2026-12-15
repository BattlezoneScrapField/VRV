# FUN_00fb51ca (0x1d51ca)

- Ticket: T-177
- RVA: `0x1d51ca` / VA: `0xfb51ca` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 100 bytes, decoded 100 bytes, 38 instructions
- Body SHA256: `556f6c83c08cd108c9ad780f1d049e370f1fe962b963f3301efd2f4a4c925daa`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-177-0x1d51ca.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1d51ca.txt`

<!-- procedure-contracts: 0x1d51ca -->

## Observed static contract
- Branches: calls_direct:2, calls_indirect:0, jumps_conditional:7, jumps_direct:2, returns:1
- Direct callees observed: 0x33344a (FUN_0111344a), 0x33344a (FUN_0111344a)
- Direct callers observed (3 total, sample): 0x118b80 (FUN_00ef8a0c), 0x191eb0 (FUN_00f71d81), 0x1d0769 (FUN_00fb04d6)
- Mnemonic profile (top): je:5, push:4, mov:4, pop:4, test:4, cmp:3, call:2, or:2, jmp:2, and:2, jl:2, xor:1
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 0
- Image immediates referenced (sample): 0x111344a, 0xfb51f4, 0xfb51eb, 0xfb51f4, 0xfb51f4, 0xfb51d0, 0x111344a, 0xfb5220

## Supported behavioral claims
This body a 38-instruction flag-setting pass over two hash-populated tables. It saves bl = cl, loops esi from 0 to 0x80 reading [esi*4 + 0x129b910] through hash helper 0x111344a and, when the returned object is nonzero, sets bit 0 at [eax + 0x18] when bl is nonzero, or clears that bit with and 0xfffffffe when bl is zero and esi is not 0xa. It then loops from [0x129b090] to [0x129b310] in steps of 4, applying the same or 1 / and 0xfffffffe to [eax + 0x18]. The scout census records 2 distinct direct call targets (both 0x33344a) and no observed callers.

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

## Disassembly excerpt (first 32 instructions of 38)
```asm
00fb51ca push ebx
00fb51cb push esi
00fb51cc mov bl cl
00fb51ce xor esi esi
00fb51d0 push dword ptr [esi*4 + 0x129b910]
00fb51d7 call 0x111344a
00fb51dc pop ecx
00fb51dd test eax eax
00fb51df je 0xfb51f4
00fb51e1 test bl bl
00fb51e3 je 0xfb51eb
00fb51e5 or dword ptr [eax + 0x18] 1
00fb51e9 jmp 0xfb51f4
00fb51eb cmp esi 0xa
00fb51ee je 0xfb51f4
00fb51f0 and dword ptr [eax + 0x18] 0xfffffffe
00fb51f4 inc esi
00fb51f5 cmp esi 0x80
00fb51fb jl 0xfb51d0
00fb51fd mov esi 0x129b090
00fb5202 push dword ptr [esi]
00fb5204 call 0x111344a
00fb5209 pop ecx
00fb520a test eax eax
00fb520c je 0xfb5220
00fb520e mov ecx dword ptr [eax + 0x18]
00fb5211 test bl bl
00fb5213 je 0xfb521a
00fb5215 or ecx 1
00fb5218 jmp 0xfb521d
00fb521a and ecx 0xfffffffe
00fb521d mov dword ptr [eax + 0x18] ecx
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
