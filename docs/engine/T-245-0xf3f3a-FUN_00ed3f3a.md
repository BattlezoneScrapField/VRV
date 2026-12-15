# FUN_00ed3f3a (0xf3f3a)

- Ticket: T-245
- RVA: `0xf3f3a` / VA: `0xed3f3a` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 81 bytes, decoded 81 bytes, 28 instructions
- Body SHA256: `1b83482d6ad6b35904ddfeb662a0678b982658e4de45ae6536fb1434eca015e9`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-245-0xf3f3a.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xf3f3a.txt`

<!-- procedure-contracts: 0xf3f3a -->

## Observed static contract
- Branches: calls_direct:2, calls_indirect:0, jumps_conditional:2, jumps_direct:0, returns:1
- Direct callees observed: 0xf3a60 (FUN_00ed3a60), 0x72ea4 (free)
- Direct callers observed (1 total, sample): 0xf4359 (FUN_00ed42ed)
- Mnemonic profile (top): push:7, mov:7, pop:3, call:2, cmp:2, xor:1, lea:1, jne:1, je:1, and:1, leave:1, ret:1
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 2
- Image immediates referenced (sample): 0x111f7a4, 0x123c034, 0xed3a60, 0xed3f7d, 0xed3f7d, 0xe52ea4

## Supported behavioral claims
This body a 28-instruction routine with one caller. It calls 0xf3a60, compares byte [esi+0x80] and dword [esi] to zero and calls 0xe52ea4, returning after restoring esp. The scout census records 28 decoded instructions and the two call edges.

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

## Disassembly excerpt (first 32 instructions of 28)
```asm
00ed3f3a push ebp
00ed3f3b mov ebp esp
00ed3f3d push -1
00ed3f3f push 0x111f7a4
00ed3f44 mov eax dword ptr fs:[0]
00ed3f4a push eax
00ed3f4b push esi
00ed3f4c mov eax dword ptr [0x123c034]
00ed3f51 xor eax ebp
00ed3f53 push eax
00ed3f54 lea eax [ebp - 0xc]
00ed3f57 mov dword ptr fs:[0] eax
00ed3f5d mov esi ecx
00ed3f5f call 0xed3a60
00ed3f64 cmp byte ptr [esi + 0x80] 0
00ed3f6b jne 0xed3f7d
00ed3f6d cmp dword ptr [esi] 0
00ed3f70 je 0xed3f7d
00ed3f72 push dword ptr [esi]
00ed3f74 call 0xe52ea4
00ed3f79 and dword ptr [esi] 0
00ed3f7c pop ecx
00ed3f7d mov ecx dword ptr [ebp - 0xc]
00ed3f80 mov dword ptr fs:[0] ecx
00ed3f87 pop ecx
00ed3f88 pop esi
00ed3f89 leave
00ed3f8a ret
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
