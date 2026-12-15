# FUN_00dedb5b (0xdb5b)

- Ticket: T-248
- RVA: `0xdb5b` / VA: `0xdedb5b` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 101 bytes, decoded 101 bytes, 45 instructions
- Body SHA256: `e2da891d84a73565533a9c009c3f0f6859650190ce843e4c5ed7759b3855274f`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-248-0xdb5b.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xdb5b.txt`

<!-- procedure-contracts: 0xdb5b -->

## Observed static contract
- Branches: calls_direct:1, calls_indirect:0, jumps_conditional:3, jumps_direct:2, returns:1
- Direct callees observed: 0xb9f9 (_Fnv1a_append_bytes)
- Direct callers observed (40 total, sample): 0xdc90 (FUN_00dedc6d), 0x196c9 (FUN_00df96a9), 0x3577d (FUN_00e1575a), 0xb1838 (FUN_00e916c5), 0xb1bcd (FUN_00e91b60), 0xb2063 (unnamed)
- Mnemonic profile (top): mov:19, push:9, cmp:3, pop:3, add:2, jmp:2, je:2, call:1, and:1, jne:1, leave:1, ret:1
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 6
- Image immediates referenced (sample): 0xdeb9f9, 0xdedb9b, 0xdedba1, 0xdedbb3, 0xdedbb5, 0xdedb92

## Supported behavioral claims
This body a 45-instruction routine with 40 callers. It calls 0xb9f9, scans [ebx+eax*4] comparing to edx, compares ecx to eax and eax to [esi], calls 0xb26e and returns ret 8. The scout census records 45 decoded instructions and the call edges.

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

## Disassembly excerpt (first 32 instructions of 45)
```asm
00dedb5b push ebp
00dedb5c mov ebp esp
00dedb5e push ecx
00dedb5f push ecx
00dedb60 mov eax dword ptr [ebp + 0xc]
00dedb63 push ebx
00dedb64 push esi
00dedb65 push edi
00dedb66 mov edi dword ptr [ebp + 8]
00dedb69 mov esi ecx
00dedb6b push 4
00dedb6d push eax
00dedb6e push 0x811c9dc5
00dedb73 mov dword ptr [ebp - 4] eax
00dedb76 call 0xdeb9f9
00dedb7b and eax dword ptr [esi + 0x18]
00dedb7e add esp 0xc
00dedb81 mov ebx dword ptr [esi + 0xc]
00dedb84 mov edx dword ptr [esi + 4]
00dedb87 mov esi dword ptr [ebp - 4]
00dedb8a mov ecx dword ptr [ebx + eax*8]
00dedb8d add eax eax
00dedb8f mov dword ptr [ebp - 8] eax
00dedb92 cmp dword ptr [ebx + eax*4] edx
00dedb95 jne 0xdedb9b
00dedb97 mov eax edx
00dedb99 jmp 0xdedba1
00dedb9b mov eax dword ptr [ebx + eax*4 + 4]
00dedb9f mov eax dword ptr [eax]
00dedba1 cmp ecx eax
00dedba3 je 0xdedbb3
00dedba5 mov eax dword ptr [ecx + 8]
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
