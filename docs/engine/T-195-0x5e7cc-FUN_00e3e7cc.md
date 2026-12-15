# FUN_00e3e7cc (0x5e7cc)

- Ticket: T-195
- RVA: `0x5e7cc` / VA: `0xe3e7cc` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 330 bytes, decoded 330 bytes, 126 instructions
- Body SHA256: `6e8af1bcfcb6d19b4d7503c1004c8fd244298f861167e87ce8a361e3163dfb64`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-195-0x5e7cc.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x5e7cc.txt`

<!-- procedure-contracts: 0x5e7cc -->

## Observed static contract
- Branches: calls_direct:3, calls_indirect:4, jumps_conditional:13, jumps_direct:2, returns:1
- Direct callees observed: 0x61890 (FUN_00e41890), 0x623a3 (FUN_00e423a3), 0x72e4c (__security_check_cookie)
- Direct callers observed (0 total, sample): none observed
- Mnemonic profile (top): mov:34, push:25, pop:11, cmp:8, call:7, test:7, jne:6, xor:5, lea:5, je:4, sub:2, jmp:2
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 23
- Image immediates referenced (sample): 0x123c034, 0xe3e909, 0x11338f4, 0x1185e00, 0xe3e856, 0xe3e82a, 0xe3e832, 0xe3e856

## Supported behavioral claims
This body a 126-instruction cookie-framed mode-2 handler. It reads the object [ebp+0xc] into ecx, zeroes a local [ebp-0x24], takes edi=[ebp+8], compares [ecx+0x24] against 2 and on a match loads [ecx+0x20] before further calls; a mismatch branches to 0xe3e909. The scout census records 126 decoded instructions, the mode gate and the observed call edges.

These claims are static instruction-level observations over the full decoded body, retained
disassembly and scout census. Absolute data references are reported as image-base-relative
addresses; no quoted message or decoded parameter-name text is claimed unless the text itself
is present in the retained evidence. No claim is made about runtime behavior. The shared
helpers named above are identified only by their call edges; their own semantics are not
claimed here.

The twelve bodies form one directly evidenced mode-dispatch and argument-copy
family of BZCC 2.0.185. Most members open with a stack cookie [0x123c034] and
read the object argument to test a mode: 0x5c013 mode 1 on [esi+0x20], 0x5e7cc,
0x5e916, 0x5e9d8 and 0x5f280 mode 2 on [object+0x24], and 0x5c22d checks
[edi+0x928] against 3. On a matched mode they load the adjacent field
[object+0x20] and continue with further calls. 0x5bdfe and 0x5cb22 copy 24 bytes
from the stack argument area with three movsd stores. 0x5c2f2 is gated on the
global byte [0x123d8e0] and calls through the indirect pointer [0x12593a0];
0x5c4dc dispatches through an object vtable entry at [esi+0x7fc]; 0x5c5d1 walks
the global list [0x129a56c]; 0x5c67b is a null-check routine. All groupings rest
on observed call edges, operands and mnemonics from the retained disassembly and
scout census; no runtime game behavior is claimed.

## Unknowns
- The internal structure layouts and exact argument types are not established from bytes
  alone; only observed operands and call targets are reported.
- No stack layout, calling-convention detail beyond observed operands, or return-value
  contract is inferred where the disassembly does not show it.
- Several absolute data references (jump tables, pointer tables) are not readable text;
  they remain as addresses only and carry no quoted message.
- No runtime observation, allocation-size semantic or GPU/runtime equivalence is claimed.

## Disassembly excerpt (first 32 instructions of 126)
```asm
00e3e7cc push ebp
00e3e7cd mov ebp esp
00e3e7cf sub esp 0x24
00e3e7d2 mov eax dword ptr [0x123c034]
00e3e7d7 xor eax ebp
00e3e7d9 mov dword ptr [ebp - 4] eax
00e3e7dc mov ecx dword ptr [ebp + 0xc]
00e3e7df and dword ptr [ebp - 0x24] 0
00e3e7e3 push edi
00e3e7e4 mov edi dword ptr [ebp + 8]
00e3e7e7 cmp dword ptr [ecx + 0x24] 2
00e3e7eb jne 0xe3e909
00e3e7f1 mov eax dword ptr [ecx + 0x20]
00e3e7f4 push ebx
00e3e7f5 push esi
00e3e7f6 mov edx dword ptr [eax]
00e3e7f8 mov esi dword ptr [eax + 4]
00e3e7fb mov eax dword ptr [ecx + 8]
00e3e7fe push esi
00e3e7ff mov dword ptr [ebp - 0x18] edx
00e3e802 mov dword ptr [ebp - 0x1c] eax
00e3e805 call dword ptr [0x11338f4]
00e3e80b cmp byte ptr [esi] 1
00e3e80e mov edx eax
00e3e810 pop ecx
00e3e811 mov ebx 0x1185e00
00e3e816 jne 0xe3e856
00e3e818 lea eax [esi + 1]
00e3e81b mov cl byte ptr [eax]
00e3e81d mov dword ptr [ebp - 0x20] eax
00e3e820 cmp cl 0x41
00e3e823 jl 0xe3e82a
```

## Acceptance
The per-RVA result in [T-195 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t195.json) binds this
page, the capture, the exact body and an independent instruction-level review.
`python tools/check_t195.py --record` reproduces the byte, decode, call and page checks; a
structural PASS is not a semantic acceptance. All twelve pages share one boundary gate run at
the batch boundary.

## Limits
No page in this family counts a GPU candidate as accepted semantics; every claim above is
static instruction-level evidence, and no runtime observation supports any statement here.
