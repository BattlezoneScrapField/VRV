# FUN_00deb6fb (0xb6fb)

- Ticket: T-248
- RVA: `0xb6fb` / VA: `0xdeb6fb` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 129 bytes, decoded 129 bytes, 54 instructions
- Body SHA256: `01ba52c3b4953c70f41e8bd4bf0842451cdb674df75aa6cd5836d2c7f23ce7d8`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-248-0xb6fb.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xb6fb.txt`

<!-- procedure-contracts: 0xb6fb -->

## Observed static contract
- Branches: calls_direct:2, calls_indirect:0, jumps_conditional:3, jumps_direct:2, returns:1
- Direct callees observed: 0xb9f9 (_Fnv1a_append_bytes), 0xb26e (FUN_00deb26e)
- Direct callers observed (22 total, sample): 0xb93a (unnamed), 0xdfbc (unnamed), 0x2fc12 (unnamed), 0xa117d (FUN_00e810f3), 0xb173c (FUN_00e916c5), 0xb26f6 (FUN_00e9267f)
- Mnemonic profile (top): mov:23, push:10, pop:5, cmp:3, jne:3, call:2, jmp:2, lea:1, and:1, add:1, dec:1, leave:1
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 4
- Image immediates referenced (sample): 0xdeb9f9, 0xdeb74a, 0xdeb741, 0xdeb744, 0xdeb754, 0xdeb754, 0xdeb26e

## Supported behavioral claims
This body a 54-instruction routine with 22 callers. It calls 0xb9f9, scans an 8-byte-stride table at [ecx+edx*8] comparing both dwords to esi, and calls 0xb26e, returning ret 8 after restoring ecx. The scout census records 54 decoded instructions and the call edges.

These claims are static instruction-level observations over the full decoded body, retained
disassembly and scout census. Absolute data references are reported as image-base-relative
addresses; no quoted message or decoded parameter-name text is claimed unless the text itself
is present in the retained evidence. No claim is made about runtime behavior. The shared
helpers named above are identified only by their call edges; their own semantics are not
claimed here.

The twelve bodies form one directly evidenced pointer-list lookup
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

## Disassembly excerpt (first 32 instructions of 54)
```asm
00deb6fb push ebp
00deb6fc mov ebp esp
00deb6fe push ecx
00deb6ff mov eax dword ptr [ebp + 8]
00deb702 push ebx
00deb703 push esi
00deb704 mov esi dword ptr [ebp + 0xc]
00deb707 mov ebx ecx
00deb709 push edi
00deb70a mov dword ptr [ebp - 4] eax
00deb70d push 4
00deb70f lea eax [esi + 8]
00deb712 push eax
00deb713 push 0x811c9dc5
00deb718 call 0xdeb9f9
00deb71d mov ecx dword ptr [ebx + 0xc]
00deb720 mov edx eax
00deb722 and edx dword ptr [ebx + 0x18]
00deb725 add esp 0xc
00deb728 cmp dword ptr [ecx + edx*8 + 4] esi
00deb72c jne 0xdeb74a
00deb72e cmp dword ptr [ecx + edx*8] esi
00deb731 jne 0xdeb741
00deb733 mov eax dword ptr [ebx + 4]
00deb736 mov dword ptr [ecx + edx*8] eax
00deb739 mov ecx dword ptr [ebx + 0xc]
00deb73c mov eax dword ptr [ebx + 4]
00deb73f jmp 0xdeb744
00deb741 mov eax dword ptr [esi + 4]
00deb744 mov dword ptr [ecx + edx*8 + 4] eax
00deb748 jmp 0xdeb754
00deb74a cmp dword ptr [ecx + edx*8] esi
```

## Acceptance
The per-RVA result in [T-248 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t248.json) binds this
page, the capture, the exact body and an independent instruction-level review.
`python tools/check_t248.py --record` reproduces the byte, decode, call and page checks; a
structural PASS is not a semantic acceptance. All twelve pages share one boundary gate run at
the batch boundary.

## Limits
No page in this family counts a GPU candidate as accepted semantics; every claim above is
static instruction-level evidence, and no runtime observation supports any statement here.
