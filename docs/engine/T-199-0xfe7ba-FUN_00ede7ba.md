# FUN_00ede7ba (0xfe7ba)

- Ticket: T-199
- RVA: `0xfe7ba` / VA: `0xede7ba` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 266 bytes, decoded 266 bytes, 90 instructions
- Body SHA256: `94d7ba26c3540b38742e941fe9ac3fcbb83ae819085f27983a62e1b12ddd1c56`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-199-0xfe7ba.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xfe7ba.txt`

<!-- procedure-contracts: 0xfe7ba -->

## Observed static contract
- Branches: calls_direct:7, calls_indirect:1, jumps_conditional:5, jumps_direct:1, returns:1
- Direct callees observed: 0xfe990 (FUN_00ede990), 0x10268a (FUN_00ee268a), 0x16709 (FUN_00df6709), 0x318e7e (FUN_010f8e7e), 0x318847 (FUN_010f8847), 0xfe354 (FUN_00ede354), 0x72e4c (__security_check_cookie)
- Direct callers observed (2 total, sample): 0xfe97c (FUN_00ede8c4), 0xff81a (unnamed)
- Mnemonic profile (top): mov:29, push:13, call:8, xor:4, test:4, je:4, cmp:4, lea:4, and:3, add:3, pop:3, sub:2
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 20
- Image immediates referenced (sample): 0x123c034, 0xede8b5, 0xede8b5, 0x1194550, 0xede990, 0xede8b5, 0xee268a, 0xede8a7

## Supported behavioral claims
This body a 90-instruction cookie-framed routine. It reads the global [0x13dc08c], exits when null, and tests byte [eax] before further work under cookie [ebp-4]. The scout census records 90 decoded instructions, the two gates and the observed call edges.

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

## Disassembly excerpt (first 32 instructions of 90)
```asm
00ede7ba push ebp
00ede7bb mov ebp esp
00ede7bd sub esp 0x2c
00ede7c0 mov eax dword ptr [0x123c034]
00ede7c5 xor eax ebp
00ede7c7 mov dword ptr [ebp - 4] eax
00ede7ca mov eax dword ptr [0x13dc08c]
00ede7cf push ebx
00ede7d0 push esi
00ede7d1 push edi
00ede7d2 test eax eax
00ede7d4 je 0xede8b5
00ede7da cmp byte ptr [eax] 0
00ede7dd je 0xede8b5
00ede7e3 mov ecx 0x1194550
00ede7e8 call 0xede990
00ede7ed mov dword ptr [ebp - 0x28] eax
00ede7f0 test eax eax
00ede7f2 je 0xede8b5
00ede7f8 mov eax dword ptr [0x67802ac]
00ede7fd xor esi esi
00ede7ff mov dword ptr [ebp - 0x18] esi
00ede802 mov dword ptr [ebp - 0x2c] eax
00ede805 call 0xee268a
00ede80a mov ecx dword ptr [0x14b4fb4]
00ede810 mov dword ptr [0x14b4fb8] ecx
00ede816 test eax eax
00ede818 je 0xede8a7
00ede81e mov ecx dword ptr [eax + 0x230]
00ede824 xor edx edx
00ede826 mov eax dword ptr [eax + 0x234]
00ede82c mov ebx eax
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
