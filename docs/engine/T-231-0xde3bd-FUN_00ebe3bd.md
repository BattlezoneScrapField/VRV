# FUN_00ebe3bd (0xde3bd)

- Ticket: T-231
- RVA: `0xde3bd` / VA: `0xebe3bd` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 888 bytes, decoded 888 bytes, 218 instructions
- Body SHA256: `ea9c4c6911df0d25972aa9a8c9e4011cbb45da121c723b1a922dd6c87f9acab0`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-231-0xde3bd.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xde3bd.txt`

<!-- procedure-contracts: 0xde3bd -->

## Observed static contract
- Branches: calls_direct:24, calls_indirect:3, jumps_conditional:3, jumps_direct:0, returns:1
- Direct callees observed: 0xde77 (FUN_00dede77), 0x1a0030 (FUN_00f80030), 0xde77 (FUN_00dede77), 0x1a0030 (FUN_00f80030), 0x156c88 (FUN_00f36c88), 0xde77 (FUN_00dede77), 0x1a0030 (FUN_00f80030), 0xe692 (FUN_00dee692)
- Direct callers observed (0 total, sample): none observed
- Mnemonic profile (top): push:52, mov:32, call:27, lea:22, movss:16, cvtps2pd:16, movsd:16, pop:12, add:9, sub:3, xor:3, test:3
- SSE/FPU mnemonics observed: cvtps2pd, movsd, movss
- Stack/frame memory operands: 40
- Image immediates referenced (sample): 0x123c034, 0x1178e7c, 0x118e384, 0xdede77, 0x124a498, 0x124a494, 0xf80030, 0xebe714

## Supported behavioral claims
This body a 218-instruction 8-byte-aligned routine with a 0x30c-byte local frame. It calls 0xdede77 twice and 0xf80030, calls through vtable slots [eax+0xcc] and [eax+0x88] with an al test, and reaches 0x156c88/0xabb1 with 27 calls and a cvtps2pd/movsd/movss profile. The scout census records 218 decoded instructions and the call edges.

These claims are static instruction-level observations over the full decoded body, retained
disassembly and scout census. Absolute data references are reported as image-base-relative
addresses; no quoted message or decoded parameter-name text is claimed unless the text itself
is present in the retained evidence. No claim is made about runtime behavior. The shared
helpers named above are identified only by their call edges; their own semantics are not
claimed here.

The twelve bodies form one directly evidenced SSE resolver/vtable family of
BZCC 2.0.185. Several bodies call the shared resolver 0xdeabb1 and load float
fields from resolved objects; others are vtable dispatchers or float helpers
(0xdeee3 squares a float from [edx]). All groupings rest on observed call
edges, operands and mnemonics
from the retained disassembly and scout census; no runtime game behavior is
claimed.

## Unknowns
- The internal structure layouts and exact argument types are not established from bytes
  alone; only observed operands and call targets are reported.
- No stack layout, calling-convention detail beyond observed operands, or return-value
  contract is inferred where the disassembly does not show it.
- Several absolute data references (jump tables, pointer tables) are not readable text;
  they remain as addresses only and carry no quoted message.
- No runtime observation, allocation-size semantic or GPU/runtime equivalence is claimed.

## Disassembly excerpt (first 32 instructions of 218)
```asm
00ebe3bd push ebp
00ebe3be mov ebp esp
00ebe3c0 and esp 0xfffffff8
00ebe3c3 sub esp 0x30c
00ebe3c9 mov eax dword ptr [0x123c034]
00ebe3ce xor eax esp
00ebe3d0 mov dword ptr [esp + 0x308] eax
00ebe3d7 push ebx
00ebe3d8 push esi
00ebe3d9 push edi
00ebe3da mov edi ecx
00ebe3dc mov eax dword ptr [edi + 0x1c]
00ebe3df push dword ptr [eax*4 + 0x1178e7c]
00ebe3e6 lea eax [esp + 0x14]
00ebe3ea push 0x118e384
00ebe3ef push eax
00ebe3f0 call 0xdede77
00ebe3f5 mov edx dword ptr [0x124a498]
00ebe3fb lea ecx [esp + 0x1c]
00ebe3ff add esp 0xc
00ebe402 push 0
00ebe404 push dword ptr [0x124a494]
00ebe40a call 0xf80030
00ebe40f pop ecx
00ebe410 pop ecx
00ebe411 mov ecx dword ptr [edi + 0x24]
00ebe414 mov eax dword ptr [ecx]
00ebe416 call dword ptr [eax + 0xcc]
00ebe41c test al al
00ebe41e je 0xebe714
00ebe424 mov ecx dword ptr [edi + 0x24]
00ebe427 mov eax dword ptr [ecx]
```

## Acceptance
The per-RVA result in [T-231 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t231.json) binds this
page, the capture, the exact body and an independent instruction-level review.
`python tools/check_t231.py --record` reproduces the byte, decode, call and page checks; a
structural PASS is not a semantic acceptance. All twelve pages share one boundary gate run at
the batch boundary.

## Limits
No page in this family counts a GPU candidate as accepted semantics; every claim above is
static instruction-level evidence, and no runtime observation supports any statement here.
