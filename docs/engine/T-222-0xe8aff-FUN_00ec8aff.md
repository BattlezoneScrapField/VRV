# FUN_00ec8aff (0xe8aff)

- Ticket: T-222
- RVA: `0xe8aff` / VA: `0xec8aff` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 149 bytes, decoded 149 bytes, 39 instructions
- Body SHA256: `0140112840331de3f2234da2e4d6388a374aa5144e8c6ee97a9890b51e22be91`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-222-0xe8aff.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xe8aff.txt`

<!-- procedure-contracts: 0xe8aff -->

## Observed static contract
- Branches: calls_direct:3, calls_indirect:0, jumps_conditional:3, jumps_direct:1, returns:1
- Direct callees observed: 0x25bd23 (FUN_0103bd23), 0xe3c32 (FUN_00ec3c32), 0x25bd23 (FUN_0103bd23)
- Direct callers observed (44 total, sample): 0xa769b (FUN_00e86fd1), 0xa87b2 (unnamed), 0xa8f5f (FUN_00e88e22), 0xa99bb (FUN_00e8975d), 0xa9e17 (unnamed), 0xaab5f (FUN_00e8a92d)
- Mnemonic profile (top): mov:14, movss:8, je:3, call:3, push:2, cmp:2, pop:2, and:1, sub:1, test:1, jmp:1, ret:1
- SSE/FPU mnemonics observed: movss
- Stack/frame memory operands: 5
- Image immediates referenced (sample): 0xec8b8d, 0xec8b8d, 0xec8b6d, 0x103bd23, 0xec3c32, 0xec8b72, 0x103bd23

## Supported behavioral claims
This body a 39-instruction 8-byte-aligned routine with 44 callers. It tests ecx and [ecx+0x738] and [ebp+8], loads two floats [ecx+0x710]/[ecx+0x714] into locals, calls 0x103bd23 twice through 0x25bd23 and the in-family 0xe3c32, and returns ret 4. The scout census records 39 decoded instructions and the call edges.

These claims are static instruction-level observations over the full decoded body, retained
disassembly and scout census. Absolute data references are reported as image-base-relative
addresses; no quoted message or decoded parameter-name text is claimed unless the text itself
is present in the retained evidence. No claim is made about runtime behavior. The shared
helpers named above are identified only by their call edges; their own semantics are not
claimed here.

The twelve bodies form one directly evidenced SSE state/field-update family
of BZCC 2.0.185. Three 12-14 instruction forwarders (0xeb56d..0xeb5cd) read a
pointer from [esi+0x34/0x3c] and store a result to [esi+0x38]; 0xeaf59,
0xeb70e and 0xebb1f share the helper set 0xb37d/0xe81bb7/0xca48/0xe6069;
0xe5476, 0xe84ac and 0xec803 are SSE-heavy float-field bodies. All groupings
rest on observed call edges, operands and mnemonics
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

## Disassembly excerpt (first 32 instructions of 39)
```asm
00ec8aff push ebp
00ec8b00 mov ebp esp
00ec8b02 and esp 0xfffffff8
00ec8b05 sub esp 0xc
00ec8b08 push esi
00ec8b09 mov esi ecx
00ec8b0b mov ecx dword ptr [esi + 0x14]
00ec8b0e test ecx ecx
00ec8b10 je 0xec8b8d
00ec8b12 cmp dword ptr [ecx + 0x738] 0
00ec8b19 je 0xec8b8d
00ec8b1b cmp byte ptr [ebp + 8] 0
00ec8b1f je 0xec8b6d
00ec8b21 movss xmm0 dword ptr [ecx + 0x710]
00ec8b29 movss dword ptr [esp + 8] xmm0
00ec8b2f movss xmm0 dword ptr [ecx + 0x714]
00ec8b37 movss dword ptr [esp + 0xc] xmm0
00ec8b3d call 0x103bd23
00ec8b42 mov eax dword ptr [esi + 0x14]
00ec8b45 mov ecx esi
00ec8b47 movss xmm0 dword ptr [esp + 8]
00ec8b4d movss dword ptr [eax + 0x710] xmm0
00ec8b55 mov eax dword ptr [esi + 0x14]
00ec8b58 movss xmm0 dword ptr [esp + 0xc]
00ec8b5e movss dword ptr [eax + 0x714] xmm0
00ec8b66 call 0xec3c32
00ec8b6b jmp 0xec8b72
00ec8b6d call 0x103bd23
00ec8b72 mov ecx dword ptr [esi + 0x14]
00ec8b75 mov eax dword ptr [ecx + 0x738]
00ec8b7b mov eax dword ptr [eax + 0x20]
00ec8b7e mov dword ptr [esi + 0x1c] eax
```

## Acceptance
The per-RVA result in [T-222 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t222.json) binds this
page, the capture, the exact body and an independent instruction-level review.
`python tools/check_t222.py --record` reproduces the byte, decode, call and page checks; a
structural PASS is not a semantic acceptance. All twelve pages share one boundary gate run at
the batch boundary.

## Limits
No page in this family counts a GPU candidate as accepted semantics; every claim above is
static instruction-level evidence, and no runtime observation supports any statement here.
