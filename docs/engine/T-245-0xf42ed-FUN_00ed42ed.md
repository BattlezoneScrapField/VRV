# FUN_00ed42ed (0xf42ed)

- Ticket: T-245
- RVA: `0xf42ed` / VA: `0xed42ed` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 145 bytes, decoded 145 bytes, 57 instructions
- Body SHA256: `07c6d2524088efd2a53001133420bcd942f18d97af0df4fe0af938990fa1808b`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-245-0xf42ed.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xf42ed.txt`

<!-- procedure-contracts: 0xf42ed -->

## Observed static contract
- Branches: calls_direct:3, calls_indirect:1, jumps_conditional:5, jumps_direct:0, returns:1
- Direct callees observed: 0x72ea4 (free), 0xf3f3a (FUN_00ed3f3a), 0x72e8d (FUN_00e52e8d)
- Direct callers observed (2 total, sample): 0x12680 (FUN_00df267a), 0x126a8 (FUN_00df269c)
- Mnemonic profile (top): mov:18, push:12, pop:7, call:4, cmp:3, je:3, xor:2, test:2, lea:1, jbe:1, inc:1, jb:1
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 2
- Image immediates referenced (sample): 0x111f7bf, 0x123c034, 0x1191c24, 0xed433f, 0xed4339, 0xed4323, 0xed4350, 0xe52ea4

## Supported behavioral claims
This body a 57-instruction routine with two callers. It compares [esi+0x10] and [esi+4] to ebx, tests ecx, calls through a vtable slot and reaches 0xf3f3a and 0x72e8d, returning after restoring esi/ebx. The scout census records 57 decoded instructions and the call edges.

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

## Disassembly excerpt (first 32 instructions of 57)
```asm
00ed42ed push ebp
00ed42ee mov ebp esp
00ed42f0 push -1
00ed42f2 push 0x111f7bf
00ed42f7 mov eax dword ptr fs:[0]
00ed42fd push eax
00ed42fe push ebx
00ed42ff push esi
00ed4300 push edi
00ed4301 mov eax dword ptr [0x123c034]
00ed4306 xor eax ebp
00ed4308 push eax
00ed4309 lea eax [ebp - 0xc]
00ed430c mov dword ptr fs:[0] eax
00ed4312 mov esi ecx
00ed4314 xor ebx ebx
00ed4316 mov dword ptr [esi] 0x1191c24
00ed431c mov edi ebx
00ed431e cmp dword ptr [esi + 0x10] ebx
00ed4321 jbe 0xed433f
00ed4323 mov eax dword ptr [esi + 4]
00ed4326 mov ecx dword ptr [eax + edi*4]
00ed4329 test ecx ecx
00ed432b je 0xed4339
00ed432d mov eax dword ptr [ecx]
00ed432f push ecx
00ed4330 call dword ptr [eax + 8]
00ed4333 mov eax dword ptr [esi + 4]
00ed4336 mov dword ptr [eax + edi*4] ebx
00ed4339 inc edi
00ed433a cmp edi dword ptr [esi + 0x10]
00ed433d jb 0xed4323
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
