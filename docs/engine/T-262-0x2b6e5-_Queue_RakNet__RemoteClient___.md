# ~Queue<RakNet::RemoteClient**> (0x2b6e5)

- Ticket: T-262
- RVA: `0x2b6e5` / VA: `0xe0b6e5` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 15 bytes, decoded 15 bytes, 6 instructions
- Body SHA256: `13b700695c851db82de9ef8aacf9625e5f9619f97adf6642ca4362813aa62851`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-262-0x2b6e5.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x2b6e5.txt`

<!-- procedure-contracts: 0x2b6e5 -->

## Observed static contract
- Branches: calls_direct:1, calls_indirect:0, jumps_conditional:1, jumps_direct:0, returns:1
- Direct callees observed: 0x72ea4 (free)
- Direct callers observed (11 total, sample): 0x28d7a (~ThreadsafeAllocatingQueue<RakNet::RemoteClient*>), 0x294a93 (FUN_01074a59), 0x297769 (FUN_0107773f), 0x299374 (FUN_01079308), 0x29937f (FUN_01079308), 0x2993cd (FUN_01079308)
- Mnemonic profile (top): cmp:1, jbe:1, push:1, call:1, pop:1, ret:1
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 0
- Image immediates referenced (sample): 0xe0b6f3, 0xe52ea4

## Supported behavioral claims
This body a 6-instruction routine with 11 callers. It has 1 cmp, 1 jbe, 1 push, 1 call, 1 pop, 1 ret; the census records 1 direct calls, 1 conditional jumps, 1 returns. Resolved callees include 0x72ea4 (free). The scout census records 6 decoded instructions over 15 body bytes.

These claims are static instruction-level observations over the full decoded body, retained
disassembly and scout census. Absolute data references are reported as image-base-relative
addresses; no quoted message or decoded parameter-name text is claimed unless the text itself
is present in the retained evidence. No claim is made about runtime behavior. The shared
helpers named above are identified only by their call edges; their own semantics are not
claimed here.

0x2f84a is the largest body at 44 instructions; 0x2c4d0 has the most callers (51). All groupings rest on observed call edges, operands and mnemonics from the retained disassembly and scout census; no runtime game behavior is claimed.

## Unknowns
- The internal structure layouts and exact argument types are not established from bytes
  alone; only observed operands and call targets are reported.
- No stack layout, calling-convention detail beyond observed operands, or return-value
  contract is inferred where the disassembly does not show it.
- Several absolute data references (jump tables, pointer tables) are not readable text;
  they remain as addresses only and carry no quoted message.
- No runtime observation, allocation-size semantic or GPU/runtime equivalence is claimed.

## Disassembly excerpt (first 32 instructions of 6)
```asm
00e0b6e5 cmp dword ptr [ecx + 0xc] 0
00e0b6e9 jbe 0xe0b6f3
00e0b6eb push dword ptr [ecx]
00e0b6ed call 0xe52ea4
00e0b6f2 pop ecx
00e0b6f3 ret
```

## Acceptance
The per-RVA result in [T-262 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t262.json) binds this
page, the capture, the exact body and an independent instruction-level review.
`python tools/check_t262.py --record` reproduces the byte, decode, call and page checks; a
structural PASS is not a semantic acceptance. All twelve pages share one boundary gate run at
the batch boundary.

## Limits
No page in this family counts a GPU candidate as accepted semantics; every claim above is
static instruction-level evidence, and no runtime observation supports any statement here.
