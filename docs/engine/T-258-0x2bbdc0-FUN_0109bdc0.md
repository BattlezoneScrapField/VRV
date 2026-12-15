# FUN_0109bdc0 (0x2bbdc0)

- Ticket: T-258
- RVA: `0x2bbdc0` / VA: `0x109bdc0` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 293 bytes, decoded 293 bytes, 71 instructions
- Body SHA256: `a35663fc1bec5011eb208002aaeea638953dff6e15619e4ddcdae1f0fc90c017`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-258-0x2bbdc0.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x2bbdc0.txt`

<!-- procedure-contracts: 0x2bbdc0 -->

## Observed static contract
- Branches: calls_direct:4, calls_indirect:0, jumps_conditional:4, jumps_direct:0, returns:1
- Direct callees observed: 0x336630 (FUN_01116630), 0x335d60 (FUN_01115d60), 0x336630 (FUN_01116630), 0x2bbef0 (FUN_0109bef0)
- Direct callers observed (5 total, sample): 0x1eecc5 (FUN_00fcec94), 0x1f0383 (FUN_00fd0346), 0x1f044e (FUN_00fd041b), 0x1f0c19 (FUN_00fd0ae5), 0x1f0ccb (FUN_00fd0ae5)
- Mnemonic profile (top): movups:16, mov:15, push:8, lea:8, test:4, call:4, add:3, pop:3, jne:2, or:2, je:2, and:1
- SSE/FPU mnemonics observed: movss
- Stack/frame memory operands: 6
- Image immediates referenced (sample): 0x109be3d, 0x1258280, 0x109bdff, 0x1116630, 0x1115d60, 0x109bec5, 0x1258280, 0x109be87

## Supported behavioral claims
This body a 71-instruction SSE routine with 5 callers. It has 16 movups, 15 mov, 8 push, 8 lea, 4 test, 4 call, 3 add, 3 pop with a movss SSE profile; the census records 4 direct calls, 4 conditional jumps, 1 returns. Resolved callees include 0x336630 (FUN_01116630), 0x335d60 (FUN_01115d60), 0x336630 (FUN_01116630), 0x2bbef0 (FUN_0109bef0). The scout census records 71 decoded instructions over 293 body bytes.

These claims are static instruction-level observations over the full decoded body, retained
disassembly and scout census. Absolute data references are reported as image-base-relative
addresses; no quoted message or decoded parameter-name text is claimed unless the text itself
is present in the retained evidence. No claim is made about runtime behavior. The shared
helpers named above are identified only by their call edges; their own semantics are not
claimed here.

0x2bdb80 is the largest body at 267 instructions; 0x2bdb80 has the most callers (17). All groupings rest on observed call edges, operands and mnemonics from the retained disassembly and scout census; no runtime game behavior is claimed.

## Unknowns
- The internal structure layouts and exact argument types are not established from bytes
  alone; only observed operands and call targets are reported.
- No stack layout, calling-convention detail beyond observed operands, or return-value
  contract is inferred where the disassembly does not show it.
- Several absolute data references (jump tables, pointer tables) are not readable text;
  they remain as addresses only and carry no quoted message.
- No runtime observation, allocation-size semantic or GPU/runtime equivalence is claimed.

## Disassembly excerpt (first 32 instructions of 71)
```asm
0109bdc0 push ebp
0109bdc1 mov ebp esp
0109bdc3 and esp 0xfffffff0
0109bdc6 sub esp 0x48
0109bdc9 push esi
0109bdca mov esi dword ptr [ebp + 8]
0109bdcd push edi
0109bdce mov dword ptr [esp + 0xc] ecx
0109bdd2 mov eax dword ptr [esi + 0xfc]
0109bdd8 test eax 0x400
0109bddd jne 0x109be3d
0109bddf or eax 0x400
0109bde4 mov edx 0x1258280
0109bde9 mov dword ptr [esi + 0xfc] eax
0109bdef mov eax dword ptr [esi + 0x150]
0109bdf5 test eax eax
0109bdf7 je 0x109bdff
0109bdf9 lea edx [eax + 0x2c0]
0109bdff lea eax [esi + 0x90]
0109be05 push eax
0109be06 lea ecx [esp + 0x14]
0109be0a call 0x1116630
0109be0f add esp 4
0109be12 movups xmm0 xmmword ptr [eax]
0109be15 movups xmmword ptr [esi + 0x170] xmm0
0109be1c movups xmm0 xmmword ptr [eax + 0x10]
0109be20 movups xmmword ptr [esi + 0x180] xmm0
0109be27 movups xmm0 xmmword ptr [eax + 0x20]
0109be2b movups xmmword ptr [esi + 0x190] xmm0
0109be32 movups xmm0 xmmword ptr [eax + 0x30]
0109be36 movups xmmword ptr [esi + 0x1a0] xmm0
0109be3d mov ecx dword ptr [esp + 0xc]
```

## Acceptance
The per-RVA result in [T-258 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t258.json) binds this
page, the capture, the exact body and an independent instruction-level review.
`python tools/check_t258.py --record` reproduces the byte, decode, call and page checks; a
structural PASS is not a semantic acceptance. All twelve pages share one boundary gate run at
the batch boundary.

## Limits
No page in this family counts a GPU candidate as accepted semantics; every claim above is
static instruction-level evidence, and no runtime observation supports any statement here.
