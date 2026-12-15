# FUN_00e7cf3d (0x9cf3d)

- Ticket: T-264
- RVA: `0x9cf3d` / VA: `0xe7cf3d` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 53 bytes, decoded 53 bytes, 19 instructions
- Body SHA256: `4ee220bffb4e36aad0549bf93b3c244d27b23cf52644cb688b1bc74196022ba6`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-264-0x9cf3d.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x9cf3d.txt`

<!-- procedure-contracts: 0x9cf3d -->

## Observed static contract
- Branches: calls_direct:3, calls_indirect:0, jumps_conditional:2, jumps_direct:0, returns:2
- Direct callees observed: 0x9ce0d (FUN_00e7ce0d), 0x9d0ce (FUN_00e7d0ce), 0x9d0b3 (FUN_00e7d0b3)
- Direct callers observed (13 total, sample): 0x9d3a2 (FUN_00e7d395), 0x9d49f (FUN_00e7d482), 0x9d501 (FUN_00e7d482), 0x9d5ab (FUN_00e7d482), 0x9d60e (FUN_00e7d482), 0x9d94d (FUN_00e7d90d)
- Mnemonic profile (top): push:4, mov:3, call:3, sub:2, pop:2, ret:2, je:1, jne:1, lea:1
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 0
- Image immediates referenced (sample): 0xe7ce0d, 0xe7cf5d, 0xe7cf70, 0x1178738, 0xe7d0ce, 0x1178738, 0xe7d0b3

## Supported behavioral claims
This body a 19-instruction routine with 13 callers. It has 4 push, 3 mov, 3 call, 2 sub, 2 pop, 2 ret, 1 je, 1 jne; the census records 3 direct calls, 2 conditional jumps, 2 returns. Resolved callees include 0x9ce0d (FUN_00e7ce0d), 0x9d0ce (FUN_00e7d0ce), 0x9d0b3 (FUN_00e7d0b3). The scout census records 19 decoded instructions over 53 body bytes.

These claims are static instruction-level observations over the full decoded body, retained
disassembly and scout census. Absolute data references are reported as image-base-relative
addresses; no quoted message or decoded parameter-name text is claimed unless the text itself
is present in the retained evidence. No claim is made about runtime behavior. The shared
helpers named above are identified only by their call edges; their own semantics are not
claimed here.

Observed in-family call edges include 0x9d395 reaches 0x9cf3d, 0x9d666, 0x9d724, 0x9d90d, 0x9d666 reaches 0x9cf72, 0x9cfa8, 0x9d724 reaches 0x9cfa8, 0x9d90d reaches 0x9cf3d, 0x9cf72, 0x9cfa8, 0x9daba reaches 0x9cf3d, 0x9db42 reaches 0x9cf3d, 0x9cfa8. 0x9d13d is the largest body at 147 instructions; 0x9cfa8 has the most callers (16). All groupings rest on observed call edges, operands and mnemonics from the retained disassembly and scout census; no runtime game behavior is claimed.

## Unknowns
- The internal structure layouts and exact argument types are not established from bytes
  alone; only observed operands and call targets are reported.
- No stack layout, calling-convention detail beyond observed operands, or return-value
  contract is inferred where the disassembly does not show it.
- Several absolute data references (jump tables, pointer tables) are not readable text;
  they remain as addresses only and carry no quoted message.
- No runtime observation, allocation-size semantic or GPU/runtime equivalence is claimed.

## Disassembly excerpt (first 32 instructions of 19)
```asm
00e7cf3d push esi
00e7cf3e mov esi ecx
00e7cf40 call 0xe7ce0d
00e7cf45 sub eax 1
00e7cf48 je 0xe7cf5d
00e7cf4a sub eax 1
00e7cf4d jne 0xe7cf70
00e7cf4f push 0x1178738
00e7cf54 mov ecx esi
00e7cf56 call 0xe7d0ce
00e7cf5b pop esi
00e7cf5c ret
00e7cf5d lea eax [esi + 0x46c]
00e7cf63 mov ecx esi
00e7cf65 push eax
00e7cf66 push 0x1178738
00e7cf6b call 0xe7d0b3
00e7cf70 pop esi
00e7cf71 ret
```

## Acceptance
The per-RVA result in [T-264 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t264.json) binds this
page, the capture, the exact body and an independent instruction-level review.
`python tools/check_t264.py --record` reproduces the byte, decode, call and page checks; a
structural PASS is not a semantic acceptance. All twelve pages share one boundary gate run at
the batch boundary.

## Limits
No page in this family counts a GPU candidate as accepted semantics; every claim above is
static instruction-level evidence, and no runtime observation supports any statement here.
