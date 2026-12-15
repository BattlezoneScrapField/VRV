# FUN_00ed6a8d (0xf6a8d)

- Ticket: T-245
- RVA: `0xf6a8d` / VA: `0xed6a8d` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 33 bytes, decoded 33 bytes, 17 instructions
- Body SHA256: `fa5802181117b7613af3f44c6f870758cfa08e75c8a039f575c54e16de8f0ba1`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-245-0xf6a8d.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xf6a8d.txt`

<!-- procedure-contracts: 0xf6a8d -->

## Observed static contract
- Branches: calls_direct:2, calls_indirect:0, jumps_conditional:1, jumps_direct:0, returns:1
- Direct callees observed: 0xf6a14 (FUN_00ed6a14), 0x72e8d (FUN_00e52e8d)
- Direct callers observed (0 total, sample): none observed
- Mnemonic profile (top): push:4, pop:4, mov:3, call:2, test:1, je:1, and:1, ret:1
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 0
- Image immediates referenced (sample): 0xed6aab, 0xed6a14, 0xe52e8d

## Supported behavioral claims
This body a 17-instruction routine. It tests esi, calls 0xf6a14 and 0xe52e8d, and returns after restoring esi/ebx. The scout census records 17 decoded instructions and the two call edges.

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

## Disassembly excerpt (first 32 instructions of 17)
```asm
00ed6a8d push esi
00ed6a8e push edi
00ed6a8f mov edi ecx
00ed6a91 mov esi dword ptr [edi]
00ed6a93 test esi esi
00ed6a95 je 0xed6aab
00ed6a97 mov ecx esi
00ed6a99 call 0xed6a14
00ed6a9e push 0x20
00ed6aa0 push esi
00ed6aa1 call 0xe52e8d
00ed6aa6 and dword ptr [edi] 0
00ed6aa9 pop ecx
00ed6aaa pop ecx
00ed6aab pop edi
00ed6aac pop esi
00ed6aad ret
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
