# FUN_00def5c3 (0xf5c3)

- Ticket: T-220
- RVA: `0xf5c3` / VA: `0xdef5c3` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 132 bytes, decoded 132 bytes, 42 instructions
- Body SHA256: `6fa50a23bcffe0826dae919f11d00216479b162e9b8f17d80f54da1344de6f3a`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-220-0xf5c3.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xf5c3.txt`

<!-- procedure-contracts: 0xf5c3 -->

## Observed static contract
- Branches: calls_direct:2, calls_indirect:0, jumps_conditional:0, jumps_direct:0, returns:1
- Direct callees observed: 0x2806ef (FUN_010606ef), 0x72e4c (__security_check_cookie)
- Direct callers observed (7 total, sample): 0xc7d3c (FUN_00ea74eb), 0xc7d7b (FUN_00ea74eb), 0xc7dba (FUN_00ea74eb), 0x24d160 (FUN_0102d120), 0x24dac7 (FUN_0102da6f), 0x24efef (FUN_0102ef8d)
- Mnemonic profile (top): mov:7, push:6, subss:5, movaps:4, addss:3, mulss:3, pop:3, xor:2, movd:2, cvtdq2ps:2, call:2, movss:1
- SSE/FPU mnemonics observed: addss, cvtdq2ps, movss, mulss, subss
- Stack/frame memory operands: 3
- Image immediates referenced (sample): 0x123c034, 0x10606ef, 0xe52e4c

## Supported behavioral claims
This body a 42-instruction SSE routine with seven callers. It executes five subss operations against [eax+8] and [eax+0xc] and between xmm registers, stores one result to [esp+4] with movss, calls 0x2806ef and the stack-check 0xe52e4c. The scout census records 42 decoded instructions and the subss/movss profile; no runtime behavior is claimed.

These claims are static instruction-level observations over the full decoded body, retained
disassembly and scout census. Absolute data references are reported as image-base-relative
addresses; no quoted message or decoded parameter-name text is claimed unless the text itself
is present in the retained evidence. No claim is made about runtime behavior. The shared
helpers named above are identified only by their call edges; their own semantics are not
claimed here.

The nine bodies form one directly evidenced search/dispatch/SSE-helper
family of BZCC 2.0.185. 0xbee3 is a high-fan-in search body with 34 callers;
0xc1fc is a recursive dispatcher reaching 0xc528 and 0xc58e which both use
0xc6f7; 0xdc6d, 0xdd79 and 0xddab share the helper 0xde96/0xe038; and 0xf5c3
is a five-subss float helper. All groupings rest on observed call edges,
operands and mnemonics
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

## Disassembly excerpt (first 32 instructions of 42)
```asm
00def5c3 push ebp
00def5c4 mov ebp esp
00def5c6 push ecx
00def5c7 push ecx
00def5c8 mov eax dword ptr [0x123c034]
00def5cd xor eax ebp
00def5cf mov dword ptr [ebp - 4] eax
00def5d2 mov eax dword ptr [0x129a174]
00def5d7 movaps xmm4 xmm0
00def5da movaps xmm5 xmm4
00def5dd addss xmm4 xmm2
00def5e1 push ecx
00def5e2 push ecx
00def5e3 subss xmm5 dword ptr [eax + 8]
00def5e8 movd xmm3 dword ptr [eax + 0x10]
00def5ed subss xmm4 dword ptr [eax + 8]
00def5f2 subss xmm1 dword ptr [eax + 0xc]
00def5f7 movd xmm0 dword ptr [eax + 0x14]
00def5fc mulss xmm5 dword ptr [eax + 4]
00def601 mulss xmm4 dword ptr [eax + 4]
00def606 mulss xmm1 dword ptr [eax + 4]
00def60b mov eax esp
00def60d cvtdq2ps xmm3 xmm3
00def610 mov dword ptr [eax] ecx
00def612 cvtdq2ps xmm0 xmm0
00def615 addss xmm5 xmm3
00def619 addss xmm4 xmm3
00def61d subss xmm0 xmm1
00def621 movaps xmm2 xmm5
00def624 subss xmm4 xmm5
00def628 movaps xmm3 xmm0
00def62b movss dword ptr [esp + 4] xmm4
```

## Acceptance
The per-RVA result in [T-220 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t220.json) binds this
page, the capture, the exact body and an independent instruction-level review.
`python tools/check_t220.py --record` reproduces the byte, decode, call and page checks; a
structural PASS is not a semantic acceptance. All nine pages share one boundary gate run at
the batch boundary.

## Limits
No page in this family counts a GPU candidate as accepted semantics; every claim above is
static instruction-level evidence, and no runtime observation supports any statement here.
