# FUN_00fb17ad (0x1d17ad)

- Ticket: T-242
- RVA: `0x1d17ad` / VA: `0xfb17ad` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 838 bytes, decoded 838 bytes, 213 instructions
- Body SHA256: `391d59495163e4b815ffccefe4429841713b07aa28166623882e9c439a3aa332`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-242-0x1d17ad.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1d17ad.txt`

<!-- procedure-contracts: 0x1d17ad -->

## Observed static contract
- Branches: calls_direct:10, calls_indirect:7, jumps_conditional:15, jumps_direct:3, returns:1
- Direct callees observed: 0x7458d (memset), 0x32dbba (FUN_0110dbba), 0x1de6e1 (FUN_00fbe6e1), 0x32fdeb (FUN_0110fdeb), 0xf8ab1 (FUN_00ed8ab1), 0x7458d (memset), 0x1554c (FUN_00df554c), 0x134818 (FUN_00f14818)
- Direct callers observed (1 total, sample): 0x1d48ca (FUN_00fb4848)
- Mnemonic profile (top): mov:75, push:18, call:17, lea:15, and:10, test:8, cmp:8, movss:8, xor:7, add:6, jne:6, pop:4
- SSE/FPU mnemonics observed: cvttss2si, movss
- Stack/frame memory operands: 55
- Image immediates referenced (sample): 0x123c034, 0xe5458d, 0x110dbba, 0xfb1859, 0xfb182e, 0xfbe6e1, 0xfb189f, 0xfb188e

## Supported behavioral claims
This body a 213-instruction 16-byte-aligned routine with one caller. It calls 0xe5458d, 0x110dbba, 0xfbe6e1 and others, tests esi, compares ecx to esi, and has cvttss2si/movss recorded, returning after restoring esp. The scout census records 213 decoded instructions and the 17 call edges.

These claims are static instruction-level observations over the full decoded body, retained
disassembly and scout census. Absolute data references are reported as image-base-relative
addresses; no quoted message or decoded parameter-name text is claimed unless the text itself
is present in the retained evidence. No claim is made about runtime behavior. The shared
helpers named above are identified only by their call edges; their own semantics are not
claimed here.

The twelve bodies form one directly evidenced scope-framed dispatch/global-flag
family of BZCC 2.0.185. Every member resolves [object+0x14] through 0xdeabb1;
the field copiers 0xe6a84 and 0xe7a15 copy the three dwords at [resolved+0x30/
0x34/0x38] into different destination offsets. 0xe3777 and 0xe5182 are shared
float helpers reached by 0xe59c0, 0xe39aa and 0xe5c0f. 0xe48fa is the most
SSE-heavy body with 46 movss and 24 mulss, and 0xe7a4c reaches the in-family
0xe6069. All groupings rest on observed call edges, operands and mnemonics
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

## Disassembly excerpt (first 32 instructions of 213)
```asm
00fb17ad push ebp
00fb17ae mov ebp esp
00fb17b0 and esp 0xfffffff0
00fb17b3 sub esp 0x238
00fb17b9 mov eax dword ptr [0x123c034]
00fb17be xor eax esp
00fb17c0 mov dword ptr [esp + 0x234] eax
00fb17c7 push esi
00fb17c8 push edi
00fb17c9 mov edi 0x124
00fb17ce lea eax [esp + 0x110]
00fb17d5 push edi
00fb17d6 push 0
00fb17d8 push eax
00fb17d9 call 0xe5458d
00fb17de mov eax dword ptr [0x12a8e18]
00fb17e3 add esp 0xc
00fb17e6 mov ecx dword ptr [eax + 0x60]
00fb17e9 mov eax dword ptr [0x129aa24]
00fb17ee and ecx 0x1ff
00fb17f4 add ecx ecx
00fb17f6 mov eax dword ptr [eax + ecx*8 + 4]
00fb17fa mov dword ptr [esp + 0x110] eax
00fb1801 call 0x110dbba
00fb1806 mov esi dword ptr [0x129aa58]
00fb180c xor ecx ecx
00fb180e mov dword ptr [esp + 0x118] eax
00fb1815 mov eax dword ptr [0xb690d38]
00fb181a mov dword ptr [esp + 0x114] eax
00fb1821 test esi esi
00fb1823 jle 0xfb1859
00fb1825 mov edx dword ptr [0x129aa54]
```

## Acceptance
The per-RVA result in [T-242 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t242.json) binds this
page, the capture, the exact body and an independent instruction-level review.
`python tools/check_t242.py --record` reproduces the byte, decode, call and page checks; a
structural PASS is not a semantic acceptance. All twelve pages share one boundary gate run at
the batch boundary.

## Limits
No page in this family counts a GPU candidate as accepted semantics; every claim above is
static instruction-level evidence, and no runtime observation supports any statement here.
