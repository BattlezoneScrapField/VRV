# FUN_00e7d0ce (0x9d0ce)

- Ticket: T-267
- RVA: `0x9d0ce` / VA: `0xe7d0ce` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 24 bytes, decoded 24 bytes, 9 instructions
- Body SHA256: `99dd787a03539dd0c245beb83651c9632e3201b33bf64ec9491aa22627bd8c5f`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-267-0x9d0ce.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x9d0ce.txt`

<!-- procedure-contracts: 0x9d0ce -->

## Observed static contract
- Branches: calls_direct:1, calls_indirect:0, jumps_conditional:0, jumps_direct:0, returns:1
- Direct callees observed: 0x9d0e6 (FUN_00e7d0e6)
- Direct callers observed (6 total, sample): 0x9cf56 (FUN_00e7cf3d), 0x9cf8c (FUN_00e7cf72), 0x9cfc6 (FUN_00e7cfa8), 0x9d46a (FUN_00e7d395), 0x9d8e4 (FUN_00e7d86e), 0x9dc26 (FUN_00e7dbe7)
- Mnemonic profile (top): push:4, mov:1, call:1, add:1, pop:1, ret:1
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 1
- Image immediates referenced (sample): 0x11787d0, 0xe7d0e6

## Supported behavioral claims
This body a 9-instruction routine with 6 callers. It has 4 push, 1 mov, 1 call, 1 add, 1 pop, 1 ret; the census records 1 direct calls, 1 returns. Resolved callees include 0x9d0e6 (FUN_00e7d0e6). The scout census records 9 decoded instructions over 24 body bytes.

These claims are static instruction-level observations over the full decoded body, retained
disassembly and scout census. Absolute data references are reported as image-base-relative
addresses; no quoted message or decoded parameter-name text is claimed unless the text itself
is present in the retained evidence. No claim is made about runtime behavior. The shared
helpers named above are identified only by their call edges; their own semantics are not
claimed here.

Observed in-family call edges include 0x9cc51 reaches 0x9d0e6, 0x9ce0d reaches 0x9cc51, 0x9d0e6, 0x9cf20 reaches 0x9ce0d, 0x9d01a reaches 0x9d0e6, 0x9d0b3 reaches 0x9d0e6, 0x9d0ce reaches 0x9d0e6. 0x9bee0 is the largest body at 255 instructions; 0x9d0e6 has the most callers (27). All groupings rest on observed call edges, operands and mnemonics from the retained disassembly and scout census; no runtime game behavior is claimed.

## Unknowns
- The internal structure layouts and exact argument types are not established from bytes
  alone; only observed operands and call targets are reported.
- No stack layout, calling-convention detail beyond observed operands, or return-value
  contract is inferred where the disassembly does not show it.
- Several absolute data references (jump tables, pointer tables) are not readable text;
  they remain as addresses only and carry no quoted message.
- No runtime observation, allocation-size semantic or GPU/runtime equivalence is claimed.

## Disassembly excerpt (first 32 instructions of 9)
```asm
00e7d0ce push ebp
00e7d0cf mov ebp esp
00e7d0d1 push dword ptr [ebp + 8]
00e7d0d4 push 0x11787d0
00e7d0d9 push ecx
00e7d0da call 0xe7d0e6
00e7d0df add esp 0xc
00e7d0e2 pop ebp
00e7d0e3 ret 4
```

## Acceptance
The per-RVA result in [T-267 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t267.json) binds this
page, the capture, the exact body and an independent instruction-level review.
`python tools/check_t267.py --record` reproduces the byte, decode, call and page checks; a
structural PASS is not a semantic acceptance. All twelve pages share one boundary gate run at
the batch boundary.

## Limits
No page in this family counts a GPU candidate as accepted semantics; every claim above is
static instruction-level evidence, and no runtime observation supports any statement here.
