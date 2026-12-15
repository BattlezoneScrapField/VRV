# FUN_00e2ab6c (0x4ab6c)

- Ticket: T-246
- RVA: `0x4ab6c` / VA: `0xe2ab6c` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 211 bytes, decoded 211 bytes, 83 instructions
- Body SHA256: `82276b2872fc56d392999359f86fed493936b37fcf205682279a7c0dfcd1d4ee`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-246-0x4ab6c.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x4ab6c.txt`

<!-- procedure-contracts: 0x4ab6c -->

## Observed static contract
- Branches: calls_direct:12, calls_indirect:0, jumps_conditional:5, jumps_direct:3, returns:1
- Direct callees observed: 0x293647 (FUN_01073647), 0x293647 (FUN_01073647), 0x476f6 (FUN_00e276f6), 0x29388f (FUN_0107388f), 0x2939f5 (FUN_010739f5), 0x293676 (FUN_01073676), 0x293647 (FUN_01073647), 0x293676 (FUN_01073676)
- Direct callers observed (3 total, sample): 0x2ad3a6 (FUN_0108d353), 0x2aed10 (FUN_0108eb68), 0x2af531 (FUN_0108eb68)
- Mnemonic profile (top): mov:18, push:16, call:12, lea:8, pop:5, cmp:3, je:3, add:3, jmp:3, and:2, sub:2, test:2
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 10
- Image immediates referenced (sample): 0x1073647, 0xe2abe5, 0x1073647, 0xe276f6, 0xe2ac39, 0x107388f, 0xe2abd7, 0xe2abbf

## Supported behavioral claims
This body an 83-instruction routine with three callers. It calls 0x293647 twice, compares a byte argument and [esi] to zero, calls 0x476f6 and 0x29388f with 12 call sites, and returns after restoring ebx/esi/edi. The scout census records 83 decoded instructions and the call edges.

These claims are static instruction-level observations over the full decoded body, retained
disassembly and scout census. Absolute data references are reported as image-base-relative
addresses; no quoted message or decoded parameter-name text is claimed unless the text itself
is present in the retained evidence. No claim is made about runtime behavior. The shared
helpers named above are identified only by their call edges; their own semantics are not
claimed here.

The twelve bodies form one directly evidenced byte-buffer/string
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

## Disassembly excerpt (first 32 instructions of 83)
```asm
00e2ab6c push ecx
00e2ab6d push ebp
00e2ab6e push edi
00e2ab6f mov edi dword ptr [esp + 0x10]
00e2ab73 mov ebp ecx
00e2ab75 mov ecx edi
00e2ab77 call 0x1073647
00e2ab7c cmp byte ptr [ebp + 8] 0
00e2ab80 mov ecx edi
00e2ab82 je 0xe2abe5
00e2ab84 push esi
00e2ab85 call 0x1073647
00e2ab8a lea esi [ebp + 0xb]
00e2ab8d mov ecx edi
00e2ab8f push esi
00e2ab90 call 0xe276f6
00e2ab95 mov ecx dword ptr [edi]
00e2ab97 lea eax [ecx - 1]
00e2ab9a and eax 7
00e2ab9d sub ecx eax
00e2ab9f add ecx 7
00e2aba2 mov dword ptr [edi] ecx
00e2aba4 cmp byte ptr [esi] 0
00e2aba7 pop esi
00e2aba8 je 0xe2ac39
00e2abae add ebp 4
00e2abb1 call 0x107388f
00e2abb6 test al al
00e2abb8 jne 0xe2abd7
00e2abba xor ecx ecx
00e2abbc lea edx [ebp + 3]
00e2abbf mov al byte ptr [edx]
```

## Acceptance
The per-RVA result in [T-246 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t246.json) binds this
page, the capture, the exact body and an independent instruction-level review.
`python tools/check_t246.py --record` reproduces the byte, decode, call and page checks; a
structural PASS is not a semantic acceptance. All twelve pages share one boundary gate run at
the batch boundary.

## Limits
No page in this family counts a GPU candidate as accepted semantics; every claim above is
static instruction-level evidence, and no runtime observation supports any statement here.
