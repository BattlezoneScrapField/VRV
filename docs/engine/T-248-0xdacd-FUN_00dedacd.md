# FUN_00dedacd (0xdacd)

- Ticket: T-248
- RVA: `0xdacd` / VA: `0xdedacd` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 56 bytes, decoded 56 bytes, 22 instructions
- Body SHA256: `48bc017566fb5587362a3ce2e3bca074c642bb9c055baca3d3f5396432cfe606`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-248-0xdacd.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xdacd.txt`

<!-- procedure-contracts: 0xdacd -->

## Observed static contract
- Branches: calls_direct:3, calls_indirect:0, jumps_conditional:2, jumps_direct:1, returns:1
- Direct callees observed: 0xb21c5 (FUN_00e921c5), 0x32c88b (FUN_0110c88b), 0xabb0 (guard_check_icall)
- Direct callers observed (0 total, sample): none observed
- Mnemonic profile (top): push:5, mov:4, pop:4, call:3, test:2, je:1, jne:1, jmp:1, ret:1
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 2
- Image immediates referenced (sample): 0xe921c5, 0xdedafe, 0xdedaf1, 0x110c88b, 0xdedafe, 0xdeabb0

## Supported behavioral claims
This body a 22-instruction routine. It calls 0xe921c5, tests bits 1 and 4 of [ebp+8], calls 0x32c88b and 0xdeabb0, and returns ret 4. The scout census records 22 decoded instructions and the call edges.

These claims are static instruction-level observations over the full decoded body, retained
disassembly and scout census. Absolute data references are reported as image-base-relative
addresses; no quoted message or decoded parameter-name text is claimed unless the text itself
is present in the retained evidence. No claim is made about runtime behavior. The shared
helpers named above are identified only by their call edges; their own semantics are not
claimed here.

The twelve bodies form one directly evidenced pointer-list lookup
family of BZCC 2.0.185. Every member resolves [object+0x14] through 0xdeabb1;
the field copiers 0xe6a84 and 0xe7a15 copy the three dwords at [resolved+0x30/
0x34/0x38] into different destination offsets. 0xe3777 and 0xe5182 are shared
float helpers reached by 0xe59c0, 0xe39aa and 0xe5c0f. 0xe48fa is the most
SSE-heavy body with 46 movss and 24 mulss, and 0xe7a4c reaches the in-family
0xe6069. All groupings rest on observed call edges, operands and mnemonics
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

## Disassembly excerpt (first 32 instructions of 22)
```asm
00dedacd push ebp
00dedace mov ebp esp
00dedad0 push esi
00dedad1 mov esi ecx
00dedad3 call 0xe921c5
00dedad8 test byte ptr [ebp + 8] 1
00dedadc je 0xdedafe
00dedade test byte ptr [ebp + 8] 4
00dedae2 jne 0xdedaf1
00dedae4 push esi
00dedae5 mov ecx 0x149f4a8
00dedaea call 0x110c88b
00dedaef jmp 0xdedafe
00dedaf1 push 0x17c
00dedaf6 push esi
00dedaf7 call 0xdeabb0
00dedafc pop ecx
00dedafd pop ecx
00dedafe mov eax esi
00dedb00 pop esi
00dedb01 pop ebp
00dedb02 ret 4
```

## Acceptance
The per-RVA result in [T-248 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t248.json) binds this
page, the capture, the exact body and an independent instruction-level review.
`python tools/check_t248.py --record` reproduces the byte, decode, call and page checks; a
structural PASS is not a semantic acceptance. All twelve pages share one boundary gate run at
the batch boundary.

## Limits
No page in this family counts a GPU candidate as accepted semantics; every claim above is
static instruction-level evidence, and no runtime observation supports any statement here.
