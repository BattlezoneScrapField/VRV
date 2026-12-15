# FUN_00e3cbab (0x5cbab)

- Ticket: T-213
- RVA: `0x5cbab` / VA: `0xe3cbab` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 19 bytes, decoded 19 bytes, 7 instructions
- Body SHA256: `3c41a7e03e3979847727f7e16b74e0fad19b0caeced5a135674da192b9e8d6a8`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-213-0x5cbab.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x5cbab.txt`

<!-- procedure-contracts: 0x5cbab -->

## Observed static contract
- Branches: calls_direct:1, calls_indirect:0, jumps_conditional:0, jumps_direct:1, returns:0
- Direct callees observed: 0x5b265 (FUN_00e3b265)
- Direct callers observed (1 total, sample): 0x5bf22 (FUN_00e3bdfe)
- Mnemonic profile (top): mov:3, push:1, call:1, pop:1, jmp:1
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 0
- Image immediates referenced (sample): 0xe3b265, 0xe3b265

## Supported behavioral claims
This body a 7-instruction forwarding helper. It loads [esi+0x68] into ecx, calls the shared helper 0x5b265, then reloads ecx=esi and tail-jumps to 0x5b265. The scout census records 7 decoded instructions and the two call edges.

These claims are static instruction-level observations over the full decoded body, retained
disassembly and scout census. Absolute data references are reported as image-base-relative
addresses; no quoted message or decoded parameter-name text is claimed unless the text itself
is present in the retained evidence. No claim is made about runtime behavior. The shared
helpers named above are identified only by their call edges; their own semantics are not
claimed here.

The twelve bodies form one directly evidenced object/container lifecycle
family of BZCC 2.0.185. The 6-instruction seed 0xe3b265 null-checks ecx and calls
through [0x12593a4]; it is called by every other member, up to eleven times in
0xe3d37f. 0xe3cbab tail-jumps to it, 0xe3d22c is a 0x350-byte constructor, and
0xe3ddfa walks a linked list at [object+0x814] following [node+0x24]. 0xe3c8b6
is a global teardown routine, and 0xe3d87b, 0xe3db33 and 0xe3de5e are large
state machines. All groupings rest on observed call edges, operands and
mnemonics from the retained disassembly and scout census; no runtime game
behavior is claimed.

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
00e3cbab push esi
00e3cbac mov esi ecx
00e3cbae mov ecx dword ptr [esi + 0x68]
00e3cbb1 call 0xe3b265
00e3cbb6 mov ecx esi
00e3cbb8 pop esi
00e3cbb9 jmp 0xe3b265
```

## Acceptance
The per-RVA result in [T-213 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t213.json) binds this
page, the capture, the exact body and an independent instruction-level review.
`python tools/check_t213.py --record` reproduces the byte, decode, call and page checks; a
structural PASS is not a semantic acceptance. All twelve pages share one boundary gate run at
the batch boundary.

## Limits
No page in this family counts a GPU candidate as accepted semantics; every claim above is
static instruction-level evidence, and no runtime observation supports any statement here.
