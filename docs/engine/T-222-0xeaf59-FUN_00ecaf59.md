# FUN_00ecaf59 (0xeaf59)

- Ticket: T-222
- RVA: `0xeaf59` / VA: `0xecaf59` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 434 bytes, decoded 434 bytes, 121 instructions
- Body SHA256: `5b3b3035c6d5fb478d6b0b4979b91f0d6d4937991a47b224b0b5d18c1da1ac92`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-222-0xeaf59.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xeaf59.txt`

<!-- procedure-contracts: 0xeaf59 -->

## Observed static contract
- Branches: calls_direct:12, calls_indirect:0, jumps_conditional:14, jumps_direct:5, returns:1
- Direct callees observed: 0xb37d (FUN_00deb37d), 0xa1bb7 (FUN_00e81bb7), 0xca48 (FUN_00deca48), 0xabb1 (FUN_00deabb1), 0xe6069 (FUN_00ec6069), 0xa3023 (FUN_00e83023), 0xabb1 (FUN_00deabb1), 0xabb1 (FUN_00deabb1)
- Direct callers observed (0 total, sample): none observed
- Mnemonic profile (top): mov:36, push:12, call:12, je:8, cmp:6, lea:5, pop:5, jmp:5, test:4, jne:4, movss:4, mulss:3
- SSE/FPU mnemonics observed: addss, comiss, movss, mulss, subss
- Stack/frame memory operands: 5
- Image immediates referenced (sample): 0xecb108, 0xdeb37d, 0xe81bb7, 0xecb0fc, 0xdeca48, 0xecb0fc, 0xecb0fc, 0xecb0a7

## Supported behavioral claims
This body a 121-instruction routine with no observed callers. It compares [edi+0x11c] to 0x13, calls 0xb37d, 0xe81bb7, 0xca48, 0xabb1, the in-family 0xe6069 and 0xa3023 with intervening tests and pointer comparisons, including a byte [eax+0x33be] check. The scout census records 121 decoded instructions and 12 call sites.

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

## Disassembly excerpt (first 32 instructions of 121)
```asm
00ecaf59 push ebp
00ecaf5a mov ebp esp
00ecaf5c push ecx
00ecaf5d push ecx
00ecaf5e push edi
00ecaf5f mov edi ecx
00ecaf61 cmp dword ptr [edi + 0x11c] 0x13
00ecaf68 je 0xecb108
00ecaf6e push ebx
00ecaf6f push esi
00ecaf70 lea esi [edi + 0x124]
00ecaf76 mov ecx dword ptr [esi]
00ecaf78 lea ebx [edi + 0xb4]
00ecaf7e call 0xdeb37d
00ecaf83 mov ecx dword ptr [edi + 0x14]
00ecaf86 mov edx ebx
00ecaf88 push esi
00ecaf89 mov dword ptr [ebx] eax
00ecaf8b call 0xe81bb7
00ecaf90 mov eax dword ptr [ebx]
00ecaf92 mov dword ptr [ebp - 4] eax
00ecaf95 pop ecx
00ecaf96 test eax eax
00ecaf98 je 0xecb0fc
00ecaf9e mov esi dword ptr [edi + 0x14]
00ecafa1 mov ecx eax
00ecafa3 push esi
00ecafa4 call 0xdeca48
00ecafa9 test al al
00ecafab jne 0xecb0fc
00ecafb1 xor ecx ecx
00ecafb3 cmp dword ptr [esi + 0x4b8] ecx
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
