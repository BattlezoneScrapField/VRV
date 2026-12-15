# FUN_00e2af7e (0x4af7e)

- Ticket: T-236
- RVA: `0x4af7e` / VA: `0xe2af7e` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 162 bytes, decoded 162 bytes, 64 instructions
- Body SHA256: `d773b4e8240e337ffe0aef9460bd40add1d3ce440027539692e2f15c31dddebb`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-236-0x4af7e.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x4af7e.txt`

<!-- procedure-contracts: 0x4af7e -->

## Observed static contract
- Branches: calls_direct:3, calls_indirect:0, jumps_conditional:7, jumps_direct:1, returns:1
- Direct callees observed: 0x72e9b (FUN_00e52e9b), 0x4c4e4 (FUN_00e2c4e4), 0x72ea4 (free)
- Direct callers observed (7 total, sample): 0x2ad9d8 (FUN_0108d83f), 0x2ae1a3 (FUN_0108e070), 0x2aee7b (FUN_0108eb68), 0x2afba5 (FUN_0108f8f5), 0x2b05cc (FUN_0108f8f5), 0x2b0653 (FUN_0108f8f5)
- Mnemonic profile (top): mov:28, push:5, cmp:5, pop:5, jne:3, call:3, add:3, xor:2, inc:2, je:2, jmp:1, test:1
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 2
- Image immediates referenced (sample): 0xe2afae, 0xe52e9b, 0xe2b01b, 0xe2afce, 0xe2b01b, 0xe2b01b, 0xe2c4e4, 0xe2b01a

## Supported behavioral claims
This body a 64-instruction routine with seven callers. It compares [esi+0xc] to ebx, calls 0xe52e9b, compares eax to ecx and [esi+4], calls 0xe2c4e4, tests edi and reaches 0x72ea4, returning ret 0xc. The scout census records 64 decoded instructions and the call edges.

These claims are static instruction-level observations over the full decoded body, retained
disassembly and scout census. Absolute data references are reported as image-base-relative
addresses; no quoted message or decoded parameter-name text is claimed unless the text itself
is present in the retained evidence. No claim is made about runtime behavior. The shared
helpers named above are identified only by their call edges; their own semantics are not
claimed here.

The twelve bodies form one directly evidenced queue/vector accessor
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

## Disassembly excerpt (first 32 instructions of 64)
```asm
00e2af7e push ebx
00e2af7f push esi
00e2af80 mov esi ecx
00e2af82 xor ebx ebx
00e2af84 cmp dword ptr [esi + 0xc] ebx
00e2af87 jne 0xe2afae
00e2af89 push 0x40
00e2af8b call 0xe52e9b
00e2af90 pop ecx
00e2af91 mov ecx dword ptr [esp + 0xc]
00e2af95 mov dword ptr [esi] eax
00e2af97 mov dword ptr [esi + 4] ebx
00e2af9a mov dword ptr [esi + 8] 1
00e2afa1 mov ecx dword ptr [ecx]
00e2afa3 mov dword ptr [eax] ecx
00e2afa5 mov dword ptr [esi + 0xc] 0x10
00e2afac jmp 0xe2b01b
00e2afae mov edx dword ptr [esi + 8]
00e2afb1 mov ecx dword ptr [esi]
00e2afb3 mov eax dword ptr [esp + 0xc]
00e2afb7 mov eax dword ptr [eax]
00e2afb9 mov dword ptr [ecx + edx*4] eax
00e2afbc inc dword ptr [esi + 8]
00e2afbf mov eax dword ptr [esi + 8]
00e2afc2 mov ecx dword ptr [esi + 0xc]
00e2afc5 cmp eax ecx
00e2afc7 jne 0xe2afce
00e2afc9 mov dword ptr [esi + 8] ebx
00e2afcc mov eax ebx
00e2afce cmp eax dword ptr [esi + 4]
00e2afd1 jne 0xe2b01b
00e2afd3 add ecx ecx
```

## Acceptance
The per-RVA result in [T-236 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t236.json) binds this
page, the capture, the exact body and an independent instruction-level review.
`python tools/check_t236.py --record` reproduces the byte, decode, call and page checks; a
structural PASS is not a semantic acceptance. All twelve pages share one boundary gate run at
the batch boundary.

## Limits
No page in this family counts a GPU candidate as accepted semantics; every claim above is
static instruction-level evidence, and no runtime observation supports any statement here.
