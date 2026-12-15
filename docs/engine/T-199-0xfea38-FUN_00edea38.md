# FUN_00edea38 (0xfea38)

- Ticket: T-199
- RVA: `0xfea38` / VA: `0xedea38` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 159 bytes, decoded 159 bytes, 33 instructions
- Body SHA256: `d3e55f081291b6c3bbd2b3e1ab756e3f3b96cf9b5ce61849e013c61f2db46dc1`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-199-0xfea38.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xfea38.txt`

<!-- procedure-contracts: 0xfea38 -->

## Observed static contract
- Branches: calls_direct:9, calls_indirect:0, jumps_conditional:0, jumps_direct:1, returns:0
- Direct callees observed: 0xfed4d (FUN_00eded4d), 0xfed2f (FUN_00eded2f), 0x102820 (FUN_00ee2820), 0xfec85 (FUN_00edec85), 0xfec4c (FUN_00edec4c), 0xfebe7 (FUN_00edebe7), 0xfeb8c (FUN_00edeb8c), 0xfeb4f (FUN_00edeb4f)
- Direct callers observed (2 total, sample): 0x103790 (unnamed), 0x118bfa (FUN_00ef8a0c)
- Mnemonic profile (top): movzx:10, call:9, xor:7, mov:4, push:1, pop:1, jmp:1
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 0
- Image immediates referenced (sample): 0xeded4d, 0xeded2f, 0xee2820, 0xedec85, 0xedec4c, 0xedebe7, 0xedeb8c, 0xedeb4f

## Supported behavioral claims
This body a 33-instruction flag-dispatch routine and the seed of this family. It reads the singleton [0x12a2ec0] into esi, clears dl, and calls distinct helpers with the bytes [esi+0xcb8] via 0xeded4d, [esi+0xcba] via 0xeded2f, [esi+0xcd1] via 0xee2820 and [esi+0xcbc] via 0xedec85. The scout census records 33 decoded instructions and all four dispatch calls.

These claims are static instruction-level observations over the full decoded body, retained
disassembly and scout census. Absolute data references are reported as image-base-relative
addresses; no quoted message or decoded parameter-name text is claimed unless the text itself
is present in the retained evidence. No claim is made about runtime behavior. The shared
helpers named above are identified only by their call edges; their own semantics are not
claimed here.

The twelve bodies form one directly evidenced singleton configuration/state
family of BZCC 2.0.185. The seed 0xfea38 reads byte flags at [singleton+0xcb8],
+0xcba, +0xcd1 and +0xcbc and calls four distinct helpers. 0xfd806, 0xfda30,
0xfe9a9 and 0xfedb4 obtain the same singleton [0x12a2ec0] through 0xfff83f and
read or write its fields +0x58/+0x5c/+0x64/+0x68, +0xb8 or +0x50, with 0xfda30
and 0xfe9a9 also touching the global [0x678025c]. 0xfe138, 0xfe354, 0xfe7ba and
0xfe8c4 are cookie-framed routines gated on the pointer [0x13dc08c] and byte
[eax]; 0xfdc09 is a large state machine reading [0x129a574]+0x28 and the
singleton. 0xfc0d4 initializes globals [0x13dc098]/[0x12a241c] and 0xfc20e is
a six-call chain. All groupings rest on observed call edges, operands and
mnemonics from the retained disassembly and scout census; no runtime game
behavior is claimed.

## Unknowns
- The internal structure layouts and exact argument types are not established from bytes
  alone; only observed operands and call targets are reported.
- No stack layout, calling-convention detail beyond observed operands, or return-value
  contract is inferred where the disassembly does not show it.
- Several absolute data references (jump tables, pointer tables) are not readable text;
  they remain as addresses only and carry no quoted message.
- No runtime observation, allocation-size semantic or GPU/runtime equivalence is claimed.

## Disassembly excerpt (first 32 instructions of 33)
```asm
00edea38 push esi
00edea39 mov esi dword ptr [0x12a2ec0]
00edea3f xor dl dl
00edea41 movzx ecx byte ptr [esi + 0xcb8]
00edea48 call 0xeded4d
00edea4d movzx ecx byte ptr [esi + 0xcba]
00edea54 call 0xeded2f
00edea59 movzx ecx byte ptr [esi + 0xcd1]
00edea60 call 0xee2820
00edea65 mov eax dword ptr [0x12a2ec0]
00edea6a xor dl dl
00edea6c movzx ecx byte ptr [eax + 0xcbc]
00edea73 call 0xedec85
00edea78 mov esi dword ptr [0x12a2ec0]
00edea7e xor dl dl
00edea80 movzx ecx byte ptr [esi + 0xcbd]
00edea87 call 0xedec4c
00edea8c movzx ecx byte ptr [esi + 0xcc0]
00edea93 xor dl dl
00edea95 call 0xedebe7
00edea9a mov esi dword ptr [0x12a2ec0]
00edeaa0 xor dl dl
00edeaa2 movzx ecx byte ptr [esi + 0xcbe]
00edeaa9 call 0xedeb8c
00edeaae movzx ecx byte ptr [esi + 0xcbf]
00edeab5 xor dl dl
00edeab7 call 0xedeb4f
00edeabc movzx ecx byte ptr [esi + 0xcc1]
00edeac3 xor dl dl
00edeac5 call 0xedeb1b
00edeaca movzx ecx byte ptr [esi + 0xcc2]
00edead1 pop esi
```

## Acceptance
The per-RVA result in [T-199 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t199.json) binds this
page, the capture, the exact body and an independent instruction-level review.
`python tools/check_t199.py --record` reproduces the byte, decode, call and page checks; a
structural PASS is not a semantic acceptance. All twelve pages share one boundary gate run at
the batch boundary.

## Limits
No page in this family counts a GPU candidate as accepted semantics; every claim above is
static instruction-level evidence, and no runtime observation supports any statement here.
