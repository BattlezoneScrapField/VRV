# FUN_00ede8c4 (0xfe8c4)

- Ticket: T-199
- RVA: `0xfe8c4` / VA: `0xede8c4` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 204 bytes, decoded 204 bytes, 71 instructions
- Body SHA256: `1db9897425daa9793c1178e3f9fc4495b155e80700de2e8bb1a4b41a41b450d6`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-199-0xfe8c4.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xfe8c4.txt`

<!-- procedure-contracts: 0xfe8c4 -->

## Observed static contract
- Branches: calls_direct:5, calls_indirect:1, jumps_conditional:5, jumps_direct:0, returns:1
- Direct callees observed: 0xfe990 (FUN_00ede990), 0x318e7e (FUN_010f8e7e), 0x318847 (FUN_010f8847), 0xfe7ba (FUN_00ede7ba), 0x72e4c (__security_check_cookie)
- Direct callers observed (1 total, sample): 0xfdaa1 (FUN_00edda30)
- Mnemonic profile (top): mov:24, push:11, call:6, xor:4, test:3, je:3, cmp:3, lea:3, pop:3, sub:2, sar:1, jle:1
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 14
- Image immediates referenced (sample): 0x123c034, 0xede981, 0xede981, 0x1194484, 0xede990, 0xede981, 0xede974, 0x113370c

## Supported behavioral claims
This body a 71-instruction cookie-framed routine structurally parallel to 0xfe7ba: reads [0x13dc08c], exits on null, tests byte [eax] and continues. The scout census records 71 decoded instructions, the gates and the call edges.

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

## Disassembly excerpt (first 32 instructions of 71)
```asm
00ede8c4 push ebp
00ede8c5 mov ebp esp
00ede8c7 sub esp 0x24
00ede8ca mov eax dword ptr [0x123c034]
00ede8cf xor eax ebp
00ede8d1 mov dword ptr [ebp - 4] eax
00ede8d4 mov eax dword ptr [0x13dc08c]
00ede8d9 push ebx
00ede8da push esi
00ede8db push edi
00ede8dc test eax eax
00ede8de je 0xede981
00ede8e4 cmp byte ptr [eax] 0
00ede8e7 je 0xede981
00ede8ed mov ecx 0x1194484
00ede8f2 call 0xede990
00ede8f7 mov ebx eax
00ede8f9 test ebx ebx
00ede8fb je 0xede981
00ede901 mov ecx dword ptr [0x13dc08c]
00ede907 xor eax eax
00ede909 xor edx edx
00ede90b mov dword ptr [ebp - 0x20] ecx
00ede90e mov dword ptr [ebp - 0x1c] eax
00ede911 mov dword ptr [ebp - 0x18] edx
00ede914 mov edi dword ptr [ecx + 0x1c]
00ede917 sub edi dword ptr [ecx + 0x18]
00ede91a sar edi 2
00ede91d test edi edi
00ede91f jle 0xede974
00ede921 mov eax dword ptr [ecx + 0x18]
00ede924 push 0xa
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
