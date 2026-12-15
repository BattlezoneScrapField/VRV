# FUN_00ecdbde (0xedbde)

- Ticket: T-233
- RVA: `0xedbde` / VA: `0xecdbde` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 67 bytes, decoded 67 bytes, 27 instructions
- Body SHA256: `12ba118bd2f7a1baedc41c854b42584117685954cc8442a2fd9296fdc2e12bd2`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-233-0xedbde.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xedbde.txt`

<!-- procedure-contracts: 0xedbde -->

## Observed static contract
- Branches: calls_direct:1, calls_indirect:0, jumps_conditional:6, jumps_direct:0, returns:2
- Direct callees observed: 0xf314a (FUN_00ed314a)
- Direct callers observed (54 total, sample): 0xb8ae9 (FUN_00e988fe), 0xc5f0c (FUN_00ea5c5c), 0xc6cd8 (FUN_00ea6c6a), 0x125556 (FUN_00f05527), 0x126621 (FUN_00f065f3), 0x129479 (FUN_00f09218)
- Mnemonic profile (top): push:5, mov:3, cmp:3, jne:3, test:3, je:3, pop:2, ret:2, call:1, add:1, xor:1
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 1
- Image immediates referenced (sample): 0xecdc1d, 0xecdc1d, 0xecdc1d, 0xecdc1d, 0xecdc0c, 0xecdc1d, 0xed314a

## Supported behavioral claims
This body a 27-instruction probe with 54 callers. It compares the bytes [0x1263dd6] and [0x126c337] to zero, tests ecx and the byte [ecx], tests eax twice, calls 0xf314a and returns zero. The scout census records 27 decoded instructions and the one call edge.

These claims are static instruction-level observations over the full decoded body, retained
disassembly and scout census. Absolute data references are reported as image-base-relative
addresses; no quoted message or decoded parameter-name text is claimed unless the text itself
is present in the retained evidence. No claim is made about runtime behavior. The shared
helpers named above are identified only by their call edges; their own semantics are not
claimed here.

The twelve bodies form one directly evidenced global-state/string-helper
family of BZCC 2.0.185. 0xedbde is a 54-caller probe over [0x1263dd6];
0xed41d/0xed6b8/0xedb20 share local helper 0xed36c4; 0xeeb6d/0xeee3c share
0xeede9; several bodies call 0x32c613/0xe5458d. All groupings rest on observed
call edges, operands and mnemonics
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

## Disassembly excerpt (first 32 instructions of 27)
```asm
00ecdbde push ebp
00ecdbdf mov ebp esp
00ecdbe1 cmp byte ptr [0x1263dd6] 0
00ecdbe8 jne 0xecdc1d
00ecdbea cmp byte ptr [0x126c337] 0
00ecdbf1 jne 0xecdc1d
00ecdbf3 test ecx ecx
00ecdbf5 je 0xecdc1d
00ecdbf7 cmp byte ptr [ecx] 0
00ecdbfa je 0xecdc1d
00ecdbfc mov eax dword ptr [ebp + 8]
00ecdbff test eax eax
00ecdc01 jne 0xecdc0c
00ecdc03 mov eax dword ptr [0xb684bfc]
00ecdc08 test eax eax
00ecdc0a je 0xecdc1d
00ecdc0c push 0
00ecdc0e push 0
00ecdc10 push 0
00ecdc12 push eax
00ecdc13 call 0xed314a
00ecdc18 add esp 0x10
00ecdc1b pop ebp
00ecdc1c ret
00ecdc1d xor eax eax
00ecdc1f pop ebp
00ecdc20 ret
```

## Acceptance
The per-RVA result in [T-233 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t233.json) binds this
page, the capture, the exact body and an independent instruction-level review.
`python tools/check_t233.py --record` reproduces the byte, decode, call and page checks; a
structural PASS is not a semantic acceptance. All twelve pages share one boundary gate run at
the batch boundary.

## Limits
No page in this family counts a GPU candidate as accepted semantics; every claim above is
static instruction-level evidence, and no runtime observation supports any statement here.
