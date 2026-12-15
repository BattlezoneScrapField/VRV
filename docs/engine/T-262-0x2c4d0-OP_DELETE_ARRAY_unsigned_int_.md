# OP_DELETE_ARRAY<unsigned_int> (0x2c4d0)

- Ticket: T-262
- RVA: `0x2c4d0` / VA: `0xe0c4d0` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 14 bytes, decoded 14 bytes, 7 instructions
- Body SHA256: `cf41d65ac183e72d4e3ed3879fc2c4a08c6e0c888676f682c3b8f5285abe3c58`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-262-0x2c4d0.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x2c4d0.txt`

<!-- procedure-contracts: 0x2c4d0 -->

## Observed static contract
- Branches: calls_direct:1, calls_indirect:0, jumps_conditional:0, jumps_direct:0, returns:1
- Direct callees observed: 0x72ea4 (free)
- Direct callers observed (51 total, sample): 0x10672 (FUN_00df0623), 0x10710 (FUN_00df06c1), 0x107ae (FUN_00df075f), 0x282ba (FUN_00e0826e), 0x28412 (FUN_00e083c3), 0x284e0 (FUN_00e08491)
- Mnemonic profile (top): push:2, pop:2, mov:1, call:1, ret:1
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 1
- Image immediates referenced (sample): 0xe52ea4

## Supported behavioral claims
This body a 7-instruction routine with 51 callers. It has 2 push, 2 pop, 1 mov, 1 call, 1 ret; the census records 1 direct calls, 1 returns. Resolved callees include 0x72ea4 (free). The scout census records 7 decoded instructions over 14 body bytes.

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

## Disassembly excerpt (first 32 instructions of 7)
```asm
00e0c4d0 push ebp
00e0c4d1 mov ebp esp
00e0c4d3 push dword ptr [ebp + 8]
00e0c4d6 call 0xe52ea4
00e0c4db pop ecx
00e0c4dc pop ebp
00e0c4dd ret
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
