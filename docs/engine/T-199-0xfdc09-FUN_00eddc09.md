# FUN_00eddc09 (0xfdc09)

- Ticket: T-199
- RVA: `0xfdc09` / VA: `0xeddc09` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 980 bytes, decoded 980 bytes, 298 instructions
- Body SHA256: `b092b00f58abb80f7374596e5940a777c3883271f52d583b52d11258d2ae390c`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-199-0xfdc09.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xfdc09.txt`

<!-- procedure-contracts: 0xfdc09 -->

## Observed static contract
- Branches: calls_direct:16, calls_indirect:12, jumps_conditional:10, jumps_direct:4, returns:1
- Direct callees observed: 0xfe990 (FUN_00ede990), 0x318e7e (FUN_010f8e7e), 0x318e7e (FUN_010f8e7e), 0xfe065 (FUN_00ede065), 0x333987 (FUN_01113987), 0xfe990 (FUN_00ede990), 0x318e7e (FUN_010f8e7e), 0x318e7e (FUN_010f8e7e)
- Direct callers observed (0 total, sample): none observed
- Mnemonic profile (top): push:73, mov:69, lea:45, call:28, movsd:24, add:12, cmp:7, and:6, inc:6, xor:5, je:4, jmp:4
- SSE/FPU mnemonics observed: movsd
- Stack/frame memory operands: 59
- Image immediates referenced (sample): 0x123c034, 0xeddfce, 0x1194840, 0x124699f, 0xede990, 0xeddfc7, 0x113370c, 0x11336f4

## Supported behavioral claims
This body a 298-instruction cookie-framed state machine with a 0x13c-byte stack. It reads the pointer [0x129a574], tests byte [eax+0x28] with an exit at 0xeddfce, loads the singleton [0x12a2ec0] and continues with extensive flag-dependent processing. The scout census records 298 decoded instructions, the null/byte gates and all call edges.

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

## Disassembly excerpt (first 32 instructions of 298)
```asm
00eddc09 push ebp
00eddc0a mov ebp esp
00eddc0c sub esp 0x13c
00eddc12 mov eax dword ptr [0x123c034]
00eddc17 xor eax ebp
00eddc19 mov dword ptr [ebp - 4] eax
00eddc1c mov eax dword ptr [0x129a574]
00eddc21 push ebx
00eddc22 push esi
00eddc23 push edi
00eddc24 cmp byte ptr [eax + 0x28] 0
00eddc28 je 0xeddfce
00eddc2e mov esi dword ptr [0x12a2ec0]
00eddc34 lea edi [ebp - 0x13c]
00eddc3a mov ecx 0x1194840
00eddc3f mov byte ptr [0x124699f] 0
00eddc46 lea esi [esi + 0x8dc]
00eddc4c movsd dword ptr es:[edi] dword ptr [esi]
00eddc4d movsd dword ptr es:[edi] dword ptr [esi]
00eddc4e movsd dword ptr es:[edi] dword ptr [esi]
00eddc4f movsd dword ptr es:[edi] dword ptr [esi]
00eddc50 call 0xede990
00eddc55 mov esi eax
00eddc57 mov dword ptr [ebp - 0x12c] esi
00eddc5d test esi esi
00eddc5f je 0xeddfc7
00eddc65 mov eax dword ptr [0x129a574]
00eddc6a mov ebx dword ptr [0x113370c]
00eddc70 push 0xa
00eddc72 mov dword ptr [ebp - 0x128] eax
00eddc78 lea eax [ebp - 0x14]
00eddc7b push 0x10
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
