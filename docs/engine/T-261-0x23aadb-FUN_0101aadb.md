# FUN_0101aadb (0x23aadb)

- Ticket: T-261
- RVA: `0x23aadb` / VA: `0x101aadb` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 1140 bytes, decoded 1140 bytes, 293 instructions
- Body SHA256: `9c4cfbf3d32117e8f71d4af55bfc9fac4ccdb0ba75b68113e82b4612634ba69d`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-261-0x23aadb.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x23aadb.txt`

<!-- procedure-contracts: 0x23aadb -->

## Observed static contract
- Branches: calls_direct:12, calls_indirect:8, jumps_conditional:31, jumps_direct:3, returns:1
- Direct callees observed: 0x2deb70 (FUN_010beb70), 0x2deb30 (FUN_010beb30), 0x1da35 (FUN_00dfda35), 0x7458d (memset), 0x1f0eb1 (FUN_00fd0eb1), 0x271d6b (FUN_01051d6b), 0x23a7d8 (FUN_0101a7d8), 0x1da35 (FUN_00dfda35)
- Direct callers observed (6 total, sample): 0x239c71 (FUN_01019c3f), 0x23c98a (FUN_0101c911), 0x23d89b (FUN_0101d83c), 0x23f1cb (FUN_0101f175), 0x240d15 (FUN_01020509), 0x2440dd (FUN_01024094)
- Mnemonic profile (top): mov:60, push:41, movss:26, call:20, lea:16, cmp:14, je:13, test:12, and:9, jne:8, add:8, xor:7
- SSE/FPU mnemonics observed: addss, comiss, cvtdq2ps, cvtps2pd, movsd, movss, mulss, subss
- Stack/frame memory operands: 63
- Image immediates referenced (sample): 0x123c034, 0x10beb70, 0x10beb30, 0x11fd0a0, 0x101af38, 0x101ab5d, 0xdfda35, 0x101aba5

## Supported behavioral claims
This body a 293-instruction SSE routine with 6 callers. It has 60 mov, 41 push, 26 movss, 20 call, 16 lea, 14 cmp, 13 je, 12 test with a addss/comiss/cvtdq2ps/cvtps2pd/movsd/movss/mulss/subss SSE profile; the census records 12 direct calls, 8 indirect calls, 31 conditional jumps, 3 direct jumps, 1 returns. Resolved callees include 0x2deb70 (FUN_010beb70), 0x2deb30 (FUN_010beb30), 0x1da35 (FUN_00dfda35), 0x7458d (memset), 0x1f0eb1 (FUN_00fd0eb1), 0x271d6b (FUN_01051d6b) and others. The scout census records 293 decoded instructions over 1140 body bytes.

These claims are static instruction-level observations over the full decoded body, retained
disassembly and scout census. Absolute data references are reported as image-base-relative
addresses; no quoted message or decoded parameter-name text is claimed unless the text itself
is present in the retained evidence. No claim is made about runtime behavior. The shared
helpers named above are identified only by their call edges; their own semantics are not
claimed here.

Observed in-family call edges include 0x239c3f reaches 0x23aadb, 0x239e21 reaches 0x23b0de, 0x23a011 reaches 0x238dd1, 0x23c911, 0x23aadb reaches 0x238dd1, 0x23a7d8, 0x23b0de reaches 0x238dd1, 0x23b6c9 reaches 0x238dd1. 0x23aadb is the largest body at 293 instructions; 0x238dd1 has the most callers (28). All groupings rest on observed call edges, operands and mnemonics from the retained disassembly and scout census; no runtime game behavior is claimed.

## Unknowns
- The internal structure layouts and exact argument types are not established from bytes
  alone; only observed operands and call targets are reported.
- No stack layout, calling-convention detail beyond observed operands, or return-value
  contract is inferred where the disassembly does not show it.
- Several absolute data references (jump tables, pointer tables) are not readable text;
  they remain as addresses only and carry no quoted message.
- No runtime observation, allocation-size semantic or GPU/runtime equivalence is claimed.

## Disassembly excerpt (first 32 instructions of 293)
```asm
0101aadb push ebp
0101aadc mov ebp esp
0101aade and esp 0xfffffff8
0101aae1 sub esp 0x16c
0101aae7 mov eax dword ptr [0x123c034]
0101aaec xor eax esp
0101aaee mov dword ptr [esp + 0x168] eax
0101aaf5 push ebx
0101aaf6 push esi
0101aaf7 push edi
0101aaf8 push dword ptr [ebp + 8]
0101aafb mov esi ecx
0101aafd lea ecx [esp + 0x2c]
0101ab01 call 0x10beb70
0101ab06 movss xmm1 dword ptr [esp + 0x28]
0101ab0c addss xmm1 dword ptr [esi + 0x410]
0101ab14 call 0x10beb30
0101ab19 movss xmm0 dword ptr [esp + 0x28]
0101ab1f movss xmm1 dword ptr [0x11fd0a0]
0101ab27 and dword ptr [esi + 0x410] 0
0101ab2e comiss xmm1 xmm0
0101ab31 movss dword ptr [esp + 0x54] xmm0
0101ab37 jae 0x101af38
0101ab3d movss xmm1 dword ptr [esi + 0x404]
0101ab45 comiss xmm0 xmm1
0101ab48 mov eax dword ptr [esi + 0x41c]
0101ab4e mov dword ptr [esp + 0x24] eax
0101ab52 jbe 0x101ab5d
0101ab54 movaps xmm0 xmm1
0101ab57 movss dword ptr [esp + 0x54] xmm0
0101ab5d or dword ptr [esi + 0xfc] 5
0101ab64 subss xmm1 xmm0
```

## Acceptance
The per-RVA result in [T-261 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t261.json) binds this
page, the capture, the exact body and an independent instruction-level review.
`python tools/check_t261.py --record` reproduces the byte, decode, call and page checks; a
structural PASS is not a semantic acceptance. All twelve pages share one boundary gate run at
the batch boundary.

## Limits
No page in this family counts a GPU candidate as accepted semantics; every claim above is
static instruction-level evidence, and no runtime observation supports any statement here.
