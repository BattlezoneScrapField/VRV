# FUN_00ecb70e (0xeb70e)

- Ticket: T-222
- RVA: `0xeb70e` / VA: `0xecb70e` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 427 bytes, decoded 427 bytes, 120 instructions
- Body SHA256: `9cd8ef2a59ee78fc25892b42269c92047cc776f069a115af12c25f8494f82415`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-222-0xeb70e.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xeb70e.txt`

<!-- procedure-contracts: 0xeb70e -->

## Observed static contract
- Branches: calls_direct:14, calls_indirect:0, jumps_conditional:13, jumps_direct:4, returns:1
- Direct callees observed: 0xb37d (FUN_00deb37d), 0xa1bb7 (FUN_00e81bb7), 0xca48 (FUN_00deca48), 0x141cfc (FUN_00f21cfc), 0xe6069 (FUN_00ec6069), 0xa3023 (FUN_00e83023), 0xabb1 (FUN_00deabb1), 0xabb1 (FUN_00deabb1)
- Direct callers observed (0 total, sample): none observed
- Mnemonic profile (top): mov:35, call:14, push:12, je:7, cmp:5, lea:5, pop:5, test:4, jne:4, movss:4, jmp:4, mulss:3
- SSE/FPU mnemonics observed: addss, comiss, movss, mulss, subss
- Stack/frame memory operands: 3
- Image immediates referenced (sample): 0xecb8b6, 0xdeb37d, 0xe81bb7, 0xecb8aa, 0xdeca48, 0xecb8aa, 0xecb8aa, 0xecb84c

## Supported behavioral claims
This body a 120-instruction routine with no observed callers. It compares [edi+0x11c] to 0x13, calls 0xb37d, 0xe81bb7, 0xca48, 0x141cfc, the in-family 0xe6069 and 0xa3023 with tests and pointer comparisons including [edi+0x158]. The scout census records 120 decoded instructions and 14 call sites.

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

## Disassembly excerpt (first 32 instructions of 120)
```asm
00ecb70e push ebp
00ecb70f mov ebp esp
00ecb711 push ecx
00ecb712 push ecx
00ecb713 push edi
00ecb714 mov edi ecx
00ecb716 cmp dword ptr [edi + 0x11c] 0x13
00ecb71d je 0xecb8b6
00ecb723 push ebx
00ecb724 push esi
00ecb725 lea esi [edi + 0x124]
00ecb72b mov ecx dword ptr [esi]
00ecb72d lea ebx [edi + 0xb4]
00ecb733 call 0xdeb37d
00ecb738 mov ecx dword ptr [edi + 0x14]
00ecb73b mov edx ebx
00ecb73d push esi
00ecb73e mov dword ptr [ebx] eax
00ecb740 call 0xe81bb7
00ecb745 pop ecx
00ecb746 mov ecx dword ptr [ebx]
00ecb748 test ecx ecx
00ecb74a je 0xecb8aa
00ecb750 mov esi dword ptr [edi + 0x14]
00ecb753 push esi
00ecb754 call 0xdeca48
00ecb759 test al al
00ecb75b jne 0xecb8aa
00ecb761 xor edx edx
00ecb763 cmp dword ptr [esi + 0x4b8] edx
00ecb769 je 0xecb8aa
00ecb76f mov eax dword ptr [edi + 0x11c]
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
