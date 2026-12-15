# FUN_00ed5df1 (0xf5df1)

- Ticket: T-245
- RVA: `0xf5df1` / VA: `0xed5df1` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 180 bytes, decoded 180 bytes, 71 instructions
- Body SHA256: `25327c940ada478b0ddd2d6b47836b816a22a3ed37bb1faa477a8b012e770d51`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-245-0xf5df1.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xf5df1.txt`

<!-- procedure-contracts: 0xf5df1 -->

## Observed static contract
- Branches: calls_direct:1, calls_indirect:3, jumps_conditional:8, jumps_direct:3, returns:1
- Direct callees observed: 0x7458d (memset)
- Direct callers observed (2 total, sample): 0xf600b (FUN_00ed5ee3), 0xf634f (FUN_00ed62ab)
- Mnemonic profile (top): push:18, mov:12, add:7, cmp:5, pop:5, je:4, lea:4, call:4, jmp:3, jne:2, test:2, xor:1
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 5
- Image immediates referenced (sample): 0xed5e83, 0xed5e83, 0xed5e83, 0x1133cb0, 0xed5e3f, 0xed5e95, 0xed5e68, 0xed5e5f

## Supported behavioral claims
This body a 71-instruction routine with two callers. It compares bytes [esi+0x28] and [edx+0x14] and dword [esi+0x24] to zero, calls through [0x1133cb0], tests eax and reaches further helpers with 18 push instructions, returning through the epilogue. The scout census records 71 decoded instructions and the observed call edges.

These claims are static instruction-level observations over the full decoded body, retained
disassembly and scout census. Absolute data references are reported as image-base-relative
addresses; no quoted message or decoded parameter-name text is claimed unless the text itself
is present in the retained evidence. No claim is made about runtime behavior. The shared
helpers named above are identified only by their call edges; their own semantics are not
claimed here.

The twelve bodies form one directly evidenced global registry/state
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

## Disassembly excerpt (first 32 instructions of 71)
```asm
00ed5df1 push ebp
00ed5df2 mov ebp esp
00ed5df4 push ebx
00ed5df5 mov ebx dword ptr [ebp + 8]
00ed5df8 push esi
00ed5df9 push edi
00ed5dfa mov esi ecx
00ed5dfc xor edi edi
00ed5dfe mov ecx dword ptr [ebp + 0xc]
00ed5e01 sub ecx edi
00ed5e03 cmp byte ptr [esi + 0x28] 0
00ed5e07 je 0xed5e83
00ed5e09 mov edx dword ptr [esi + 0x2c]
00ed5e0c cmp byte ptr [edx + 0x14] 0
00ed5e10 je 0xed5e83
00ed5e12 cmp dword ptr [esi + 0x24] 0
00ed5e16 jne 0xed5e83
00ed5e18 lea eax [esi + 0x30]
00ed5e1b push eax
00ed5e1c push 1
00ed5e1e push 2
00ed5e20 push 0
00ed5e22 push ecx
00ed5e23 lea eax [edi + ebx]
00ed5e26 push eax
00ed5e27 lea eax [edx + 0x28]
00ed5e2a push eax
00ed5e2b call dword ptr [0x1133cb0]
00ed5e31 add esp 0x1c
00ed5e34 test eax eax
00ed5e36 jle 0xed5e3f
00ed5e38 add edi eax
```

## Acceptance
The per-RVA result in [T-245 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t245.json) binds this
page, the capture, the exact body and an independent instruction-level review.
`python tools/check_t245.py --record` reproduces the byte, decode, call and page checks; a
structural PASS is not a semantic acceptance. All twelve pages share one boundary gate run at
the batch boundary.

## Limits
No page in this family counts a GPU candidate as accepted semantics; every claim above is
static instruction-level evidence, and no runtime observation supports any statement here.
