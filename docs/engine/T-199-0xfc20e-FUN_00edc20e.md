# FUN_00edc20e (0xfc20e)

- Ticket: T-199
- RVA: `0xfc20e` / VA: `0xedc20e` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 354 bytes, decoded 354 bytes, 88 instructions
- Body SHA256: `068963db41ac1150c6d7043c1f3e800f57ea37f3cd50a985ba62a9aeaede7cb7`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-199-0xfc20e.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xfc20e.txt`

<!-- procedure-contracts: 0xfc20e -->

## Observed static contract
- Branches: calls_direct:34, calls_indirect:1, jumps_conditional:9, jumps_direct:2, returns:1
- Direct callees observed: 0x70f4e (FUN_00e50f4e), 0x2b4390 (FUN_01094390), 0x208a1a (FUN_00fe8a1a), 0x2089b6 (FUN_00fe89b6), 0x102718 (FUN_00ee2718), 0x711e1 (FUN_00e511e1), 0x64af5 (FUN_00e44af5), 0x729fb (FUN_00e529fb)
- Direct callers observed (1 total, sample): 0xfc9ad (FUN_00edc76a)
- Mnemonic profile (top): call:35, mov:19, je:9, push:6, test:5, pop:4, cmp:4, jmp:2, xor:2, and:1, ret:1
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 0
- Image immediates referenced (sample): 0xe50f4e, 0x1094390, 0xfe8a1a, 0xfe89b6, 0xee2718, 0xe511e1, 0xedc366, 0xedc271

## Supported behavioral claims
This body an 88-instruction 8-byte-aligned call chain. It calls 0xe50f4e, 0x1094390, 0xfe8a1a, then 0xfe89b6 on the result of 0xfe8a1a, followed by 0xee2718 and 0xe511e1 with argument 1. The scout census records 88 decoded instructions and the full call sequence; no runtime meaning is assigned to the chain.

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

## Disassembly excerpt (first 32 instructions of 88)
```asm
00edc20e push ebp
00edc20f mov ebp esp
00edc211 and esp 0xfffffff8
00edc214 push ecx
00edc215 push esi
00edc216 call 0xe50f4e
00edc21b call 0x1094390
00edc220 call 0xfe8a1a
00edc225 mov ecx eax
00edc227 call 0xfe89b6
00edc22c call 0xee2718
00edc231 push 1
00edc233 call 0xe511e1
00edc238 pop ecx
00edc239 test al al
00edc23b je 0xedc366
00edc241 mov al byte ptr [0x1263521]
00edc246 mov esi 0x1263568
00edc24b mov byte ptr [0x126b05c] 0
00edc252 test al al
00edc254 je 0xedc271
00edc256 push 0x1261db0
00edc25b call dword ptr [0x1133730]
00edc261 pop ecx
00edc262 call 0xe44af5
00edc267 call 0xe529fb
00edc26c call 0x10943d0
00edc271 call 0xf9c20d
00edc276 call 0xffdb12
00edc27b call 0xedc0d4
00edc280 mov byte ptr [0x1263521] 0
00edc287 mov byte ptr [0x65ee3f5] 1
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
