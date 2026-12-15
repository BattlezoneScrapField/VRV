# FUN_00fae9a2 (0x1ce9a2)

- Ticket: T-242
- RVA: `0x1ce9a2` / VA: `0xfae9a2` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 230 bytes, decoded 230 bytes, 69 instructions
- Body SHA256: `6164886f0906a66d5c65510b4aa56f25a797571b5618e971654b250c775082a7`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-242-0x1ce9a2.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1ce9a2.txt`

<!-- procedure-contracts: 0x1ce9a2 -->

## Observed static contract
- Branches: calls_direct:7, calls_indirect:0, jumps_conditional:5, jumps_direct:1, returns:1
- Direct callees observed: 0x7458d (memset), 0x10825 (FUN_00df0825), 0x3335b6 (FUN_011135b6), 0x3341a8 (FUN_011141a8), 0x3335b6 (FUN_011135b6), 0x3341a8 (FUN_011141a8), 0x72e4c (__security_check_cookie)
- Direct callers observed (3 total, sample): 0x1c817e (FUN_00fa808b), 0x1cc2e6 (FUN_00fac29f), 0x1ce8b4 (FUN_00fae88a)
- Mnemonic profile (top): mov:17, push:10, call:7, xor:5, lea:5, add:4, inc:3, cmp:3, pop:3, test:2, jne:2, jl:2
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 12
- Image immediates referenced (sample): 0x123c034, 0xe5458d, 0x11af7e0, 0xdf0825, 0xfaea58, 0xfaea3d, 0x11135b6, 0x11141a8

## Supported behavioral claims
This body a 69-instruction routine with three callers. It calls 0xe5458d and 0xdf0825, tests edx, compares eax to edi and calls 0x11135b6, with 7 calls and an 0x8c-byte local frame, then returns through leave/ret. The scout census records 69 decoded instructions and the call edges.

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

## Disassembly excerpt (first 32 instructions of 69)
```asm
00fae9a2 push ebp
00fae9a3 mov ebp esp
00fae9a5 sub esp 0x8c
00fae9ab mov eax dword ptr [0x123c034]
00fae9b0 xor eax ebp
00fae9b2 mov dword ptr [ebp - 4] eax
00fae9b5 push ebx
00fae9b6 push esi
00fae9b7 push edi
00fae9b8 push 0x80
00fae9bd lea eax [ebp - 0x84]
00fae9c3 push 0
00fae9c5 push eax
00fae9c6 call 0xe5458d
00fae9cb xor edi edi
00fae9cd add esp 0xc
00fae9d0 inc edi
00fae9d1 push edi
00fae9d2 lea eax [ebp - 0x84]
00fae9d8 push 0x11af7e0
00fae9dd push eax
00fae9de call 0xdf0825
00fae9e3 mov edx dword ptr [0x129aa58]
00fae9e9 xor ecx ecx
00fae9eb add esp 0xc
00fae9ee mov byte ptr [ebp - 0x85] 0
00fae9f5 mov dword ptr [ebp - 0x8c] ecx
00fae9fb test edx edx
00fae9fd jle 0xfaea58
00fae9ff xor ebx ebx
00faea01 mov esi dword ptr [0x129aa54]
00faea07 movzx eax byte ptr [ebx + esi + 0x12]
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
