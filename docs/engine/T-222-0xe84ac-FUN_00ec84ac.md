# FUN_00ec84ac (0xe84ac)

- Ticket: T-222
- RVA: `0xe84ac` / VA: `0xec84ac` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 898 bytes, decoded 898 bytes, 209 instructions
- Body SHA256: `cf1e04cac05521e4c71c811996e904a9918903a1d01ba2e9ed80b30dda0af250`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-222-0xe84ac.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xe84ac.txt`

<!-- procedure-contracts: 0xe84ac -->

## Observed static contract
- Branches: calls_direct:5, calls_indirect:2, jumps_conditional:8, jumps_direct:4, returns:1
- Direct callees observed: 0xc838d (FUN_00ea838d), 0x141d23 (FUN_00f21d23), 0x2b7d70 (FUN_01097d70), 0x3372c1 (FUN_011172c1), 0x222cc5 (FUN_01002cc5)
- Direct callers observed (8 total, sample): 0xa71db (FUN_00e86fd1), 0xc5f24 (FUN_00ea5c5c), 0xc61fa (FUN_00ea5f86), 0xc65f7 (unnamed), 0xda967 (FUN_00eba93c), 0xdabf2 (FUN_00ebaa98)
- Mnemonic profile (top): movss:50, mulss:35, mov:22, addss:14, push:11, subss:9, movaps:9, pop:8, call:7, lea:5, jmp:4, sub:3
- SSE/FPU mnemonics observed: addss, comiss, cvtps2pd, maxss, minss, movsd, movss, mulss, subss
- Stack/frame memory operands: 34
- Image immediates referenced (sample): 0x11fd1d4, 0xec84dd, 0xea838d, 0xec8828, 0xec8519, 0xec8568, 0xf21d23, 0xec8608

## Supported behavioral claims
This body a 209-instruction 16-byte-aligned SSE routine with eight callers. It compares [esi+0x36c] against the global 0x11fd1d4 with comiss, calls 0xc838d, loads [esi+0x714] and [eax+0x430/0x434/0x438] into xmm registers, and reaches 0x141d23, 0x2b7d70, 0x3372c1 and 0x222cc5. The scout census records 209 decoded instructions, 50 movss/35 mulss and a wide SSE profile.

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

## Disassembly excerpt (first 32 instructions of 209)
```asm
00ec84ac push ebp
00ec84ad mov ebp esp
00ec84af and esp 0xfffffff0
00ec84b2 sub esp 0x58
00ec84b5 mov edx ecx
00ec84b7 push esi
00ec84b8 push edi
00ec84b9 mov dword ptr [esp + 0x18] edx
00ec84bd mov esi dword ptr [edx + 0x14]
00ec84c0 movss xmm0 dword ptr [esi + 0x36c]
00ec84c8 comiss xmm0 dword ptr [0x11fd1d4]
00ec84cf jbe 0xec84dd
00ec84d1 mov ecx esi
00ec84d3 call 0xea838d
00ec84d8 jmp 0xec8828
00ec84dd movss xmm0 dword ptr [esi + 0x714]
00ec84e5 lea edi [esi + 0x710]
00ec84eb xor eax eax
00ec84ed movss dword ptr [esp + 0x1c] xmm0
00ec84f3 push 6
00ec84f5 pop ecx
00ec84f6 rep stosd dword ptr es:[edi] eax
00ec84f8 mov ecx dword ptr [edx + 0x14]
00ec84fb mov eax dword ptr [ecx + 0x478]
00ec8501 mov dword ptr [esp + 0x14] eax
00ec8505 mov eax dword ptr [ecx + 0x2ec]
00ec850b dec eax
00ec850c sub eax 1
00ec850f mov eax 0x710
00ec8514 jne 0xec8519
00ec8516 add eax 8
00ec8519 lea edi [eax + esi]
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
