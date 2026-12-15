# FUN_00ededb4 (0xfedb4)

- Ticket: T-199
- RVA: `0xfedb4` / VA: `0xededb4` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 1023 bytes, decoded 1023 bytes, 235 instructions
- Body SHA256: `ef33c20467a546abe391a742f761650b3c2178cfd6487a0cf2ea2c84d872071a`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-199-0xfedb4.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xfedb4.txt`

<!-- procedure-contracts: 0xfedb4 -->

## Observed static contract
- Branches: calls_direct:53, calls_indirect:0, jumps_conditional:1, jumps_direct:0, returns:1
- Direct callees observed: 0x21f83f (FUN_00fff83f), 0x333987 (FUN_01113987), 0x333987 (FUN_01113987), 0x333987 (FUN_01113987), 0x333987 (FUN_01113987), 0x333987 (FUN_01113987), 0x333987 (FUN_01113987), 0x333987 (FUN_01113987)
- Direct callers observed (3 total, sample): 0x1025ba (FUN_00ee129b), 0x11ad10 (FUN_00efacc0), 0x21ec26 (FUN_00ffeb89)
- Mnemonic profile (top): push:56, mov:56, call:53, movzx:50, cmp:5, pop:5, xor:2, cmovb:2, sete:1, movsx:1, je:1, setne:1
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 0
- Image immediates referenced (sample): 0xfff83f, 0x1246d90, 0x1113987, 0x1246da0, 0x1113987, 0x1246dd0, 0x1113987, 0x1246de0

## Supported behavioral claims
This body a 235-instruction singleton-field routine. It calls 0xfff83f on [0x12a2ec0], reads byte [esi+0xb8] and passes it to 0x1113987 with ecx=0x1246d90, then pushes [edi+0x50] and uses ecx=0x1246da0 in further calls. The scout census records 235 decoded instructions, the helper calls and the field operands.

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

## Disassembly excerpt (first 32 instructions of 235)
```asm
00ededb4 push ecx
00ededb5 push esi
00ededb6 mov esi dword ptr [0x12a2ec0]
00ededbc mov ecx esi
00ededbe push edi
00ededbf call 0xfff83f
00ededc4 movzx ecx byte ptr [esi + 0xb8]
00ededcb mov edi eax
00ededcd push ecx
00ededce mov ecx 0x1246d90
00ededd3 call 0x1113987
00ededd8 push dword ptr [edi + 0x50]
00ededdb mov ecx 0x1246da0
00edede0 call 0x1113987
00edede5 movzx ecx byte ptr [esi + 0xbb]
00ededec push ecx
00ededed mov ecx 0x1246dd0
00ededf2 call 0x1113987
00ededf7 movzx eax byte ptr [esi + 0xbc]
00ededfe mov ecx 0x1246de0
00edee03 push eax
00edee04 call 0x1113987
00edee09 movzx eax byte ptr [esi + 0xbd]
00edee10 mov ecx 0x1246df0
00edee15 push eax
00edee16 call 0x1113987
00edee1b movzx eax byte ptr [esi + 0xbe]
00edee22 mov ecx 0x1246e00
00edee27 push eax
00edee28 call 0x1113987
00edee2d movzx eax byte ptr [esi + 0xbf]
00edee34 mov ecx 0x1246e10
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
