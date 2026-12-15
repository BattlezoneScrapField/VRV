# FUN_00ede9a9 (0xfe9a9)

- Ticket: T-199
- RVA: `0xfe9a9` / VA: `0xede9a9` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 87 bytes, decoded 87 bytes, 25 instructions
- Body SHA256: `01ba6469ab31bfb70b6261e59a8b38618c66dbd583b8ed7573d153b57f70bb3b`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-199-0xfe9a9.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xfe9a9.txt`

<!-- procedure-contracts: 0xfe9a9 -->

## Observed static contract
- Branches: calls_direct:4, calls_indirect:0, jumps_conditional:2, jumps_direct:0, returns:1
- Direct callees observed: 0x21f83f (FUN_00fff83f), 0x21f53a (FUN_00fff53a), 0x21f83f (FUN_00fff83f), 0x21f83f (FUN_00fff83f)
- Direct callers observed (1 total, sample): 0x1012d3 (FUN_00ee129b)
- Mnemonic profile (top): mov:12, call:4, push:2, test:2, je:2, pop:2, ret:1
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 0
- Image immediates referenced (sample): 0xede9d8, 0xede9d7, 0xfff83f, 0xfff53a, 0xfff83f, 0xfff83f

## Supported behavioral claims
This body a 25-instruction singleton-field writer. It reads globals [0x13dc094] and [0x13dc090], exits when either is null, calls 0xfff83f on [0x12a2ec0] and stores the two globals into the result fields +0x64 and +0x68. The scout census records 25 decoded instructions, both null gates and the call edge.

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

## Disassembly excerpt (first 32 instructions of 25)
```asm
00ede9a9 push esi
00ede9aa mov esi dword ptr [0x13dc094]
00ede9b0 test esi esi
00ede9b2 je 0xede9d8
00ede9b4 push edi
00ede9b5 mov edi dword ptr [0x13dc090]
00ede9bb test edi edi
00ede9bd je 0xede9d7
00ede9bf mov ecx dword ptr [0x12a2ec0]
00ede9c5 call 0xfff83f
00ede9ca mov ecx eax
00ede9cc mov dword ptr [eax + 0x64] esi
00ede9cf mov dword ptr [eax + 0x68] edi
00ede9d2 call 0xfff53a
00ede9d7 pop edi
00ede9d8 mov ecx dword ptr [0x12a2ec0]
00ede9de call 0xfff83f
00ede9e3 mov ecx dword ptr [0x12a2ec0]
00ede9e9 mov eax dword ptr [eax + 0x64]
00ede9ec mov dword ptr [0x13dc094] eax
00ede9f1 call 0xfff83f
00ede9f6 pop esi
00ede9f7 mov eax dword ptr [eax + 0x68]
00ede9fa mov dword ptr [0x13dc090] eax
00ede9ff ret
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
