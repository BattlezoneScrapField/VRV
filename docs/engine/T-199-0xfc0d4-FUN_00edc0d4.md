# FUN_00edc0d4 (0xfc0d4)

- Ticket: T-199
- RVA: `0xfc0d4` / VA: `0xedc0d4` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 314 bytes, decoded 314 bytes, 82 instructions
- Body SHA256: `9e14a6d0eef8f1ed1b8f2571f73da014234ed0143cdafd6235da67efabd61f32`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-199-0xfc0d4.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xfc0d4.txt`

<!-- procedure-contracts: 0xfc0d4 -->

## Observed static contract
- Branches: calls_direct:25, calls_indirect:2, jumps_conditional:7, jumps_direct:2, returns:1
- Direct callees observed: 0x3169f0 (FUN_010f69f0), 0x222130 (FUN_01002130), 0x336540 (FUN_01116540), 0x281fee (FUN_01061fee), 0x14f069 (FUN_00f2f069), 0x14f2bb (FUN_00f2f2bb), 0x103ee7 (FUN_00ee3ee7), 0x103ee7 (FUN_00ee3ee7)
- Direct callers observed (1 total, sample): 0xfc27b (FUN_00edc20e)
- Mnemonic profile (top): call:27, mov:18, push:8, test:5, pop:4, jne:4, cmp:3, je:3, xor:2, and:2, jmp:2, movzx:1
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 0
- Image immediates referenced (sample): 0x10f69f0, 0xedc044, 0x113398c, 0xedc134, 0x1002130, 0x1116540, 0x113398c, 0x1061fee

## Supported behavioral claims
This body an 82-instruction global-initialization routine. It reads byte [0x1263521] into bl, calls 0x10f69f0, stores the constant 0xedc044 into the global [0x13dc098], zeroes [0x12a241c] and calls through the indirect pointer [0x113398c]. The scout census records 82 decoded instructions, the two global stores and the observed call edges.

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

## Disassembly excerpt (first 32 instructions of 82)
```asm
00edc0d4 push ebp
00edc0d5 mov ebp esp
00edc0d7 push ecx
00edc0d8 push ecx
00edc0d9 push ebx
00edc0da mov bl byte ptr [0x1263521]
00edc0e0 push edi
00edc0e1 call 0x10f69f0
00edc0e6 xor edi edi
00edc0e8 mov dword ptr [0x13dc098] 0xedc044
00edc0f2 push edi
00edc0f3 mov dword ptr [0x12a241c] edi
00edc0f9 call dword ptr [0x113398c]
00edc0ff mov dword ptr [0x12a2ecc] eax
00edc104 and eax 0xfff
00edc109 mov dword ptr [0x12a2ec8] eax
00edc10e pop ecx
00edc10f test bl bl
00edc111 jne 0xedc134
00edc113 call 0x1002130
00edc118 call 0x1116540
00edc11d push edi
00edc11e call dword ptr [0x113398c]
00edc124 mov dword ptr [0x12a2ecc] eax
00edc129 and eax 0xfff
00edc12e pop ecx
00edc12f mov dword ptr [0x12a2ec8] eax
00edc134 call 0x1061fee
00edc139 call 0xf2f069
00edc13e call 0xf2f2bb
00edc143 mov ecx 0x1192c5c
00edc148 call 0xee3ee7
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
