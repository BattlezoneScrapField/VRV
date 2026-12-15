# FUN_00edda30 (0xfda30)

- Ticket: T-199
- RVA: `0xfda30` / VA: `0xedda30` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 215 bytes, decoded 215 bytes, 57 instructions
- Body SHA256: `02b1117aa5a1b5fb1094489527228f64c00c846dcf540470ae768bb699029a92`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-199-0xfda30.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xfda30.txt`

<!-- procedure-contracts: 0xfda30 -->

## Observed static contract
- Branches: calls_direct:8, calls_indirect:0, jumps_conditional:0, jumps_direct:0, returns:1
- Direct callees observed: 0x21f83f (FUN_00fff83f), 0xfe8c4 (FUN_00ede8c4), 0x333987 (FUN_01113987), 0x333987 (FUN_01113987), 0x333987 (FUN_01113987), 0x333987 (FUN_01113987), 0x333987 (FUN_01113987), 0xfd806 (FUN_00edd806)
- Direct callers observed (5 total, sample): 0x6c363 (FUN_00e4bf57), 0xff8a1 (unnamed), 0x120a48 (unnamed), 0x20aa50 (FUN_00fea53b), 0x315450 (FUN_010f538a)
- Mnemonic profile (top): mov:28, push:8, call:8, movzx:3, pop:3, cdq:2, or:2, xor:2, ret:1
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 0
- Image immediates referenced (sample): 0xfff83f, 0x1247370, 0xede8c4, 0x1247370, 0x12472f0, 0x1113987, 0x1247220, 0x1113987

## Supported behavioral claims
This body a 57-instruction singleton-field routine. It calls 0xfff83f on [0x12a2ec0] into edi, reads the fields [edi+0x64], [edi+0x58], [edi+0x5c] and [edi+0x68], stores [edi+0x58] into the global [0x678025c] and uses cdq before a division. The scout census records 57 decoded instructions, the field reads and the call edge.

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

## Disassembly excerpt (first 32 instructions of 57)
```asm
00edda30 push ecx
00edda31 mov ecx dword ptr [0x12a2ec0]
00edda37 push esi
00edda38 push edi
00edda39 call 0xfff83f
00edda3e mov edi eax
00edda40 mov eax dword ptr [edi + 0x64]
00edda43 mov ecx dword ptr [edi + 0x58]
00edda46 cdq
00edda47 mov esi eax
00edda49 mov dword ptr [0x678025c] ecx
00edda4f mov ecx dword ptr [edi + 0x5c]
00edda52 mov eax dword ptr [edi + 0x68]
00edda55 cdq
00edda56 mov dword ptr [0x67802ac] ecx
00edda5c or esi edx
00edda5e xor ecx ecx
00edda60 mov dword ptr [0xb64356c] esi
00edda66 or ecx eax
00edda68 mov al byte ptr [edi + 0x60]
00edda6b mov byte ptr [0x65ee3f6] al
00edda70 mov eax dword ptr [edi + 0x84]
00edda76 mov dword ptr [0x1247370] eax
00edda7b mov eax dword ptr [edi + 0x6c]
00edda7e mov dword ptr [0x67802fc] eax
00edda83 mov eax dword ptr [edi + 0x74]
00edda86 mov dword ptr [0x678034c] eax
00edda8b mov al byte ptr [edi + 0x61]
00edda8e mov byte ptr [0x65ee3f7] al
00edda93 mov al byte ptr [edi + 0x62]
00edda96 mov dword ptr [0xb643568] ecx
00edda9c mov byte ptr [0xb6402dc] al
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
