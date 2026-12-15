# FUN_00ecde21 (0xede21)

- Ticket: T-233
- RVA: `0xede21` / VA: `0xecde21` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 69 bytes, decoded 69 bytes, 25 instructions
- Body SHA256: `147fda9a5166fad810bd37995960a46df6c8fd7f0e8569cd9d3e41593239bcde`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-233-0xede21.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xede21.txt`

<!-- procedure-contracts: 0xede21 -->

## Observed static contract
- Branches: calls_direct:3, calls_indirect:0, jumps_conditional:2, jumps_direct:0, returns:1
- Direct callees observed: 0x12242 (FUN_00df2242), 0xee072 (FUN_00ece072), 0x72e4c (__security_check_cookie)
- Direct callers observed (1 total, sample): 0xef1df (FUN_00ecf0f9)
- Mnemonic profile (top): mov:8, push:3, call:3, xor:2, lea:2, je:2, sub:1, cmp:1, test:1, leave:1, ret:1
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 5
- Image immediates referenced (sample): 0x123c034, 0xdf2242, 0xecde5a, 0xecde5a, 0xece072, 0xe52e4c

## Supported behavioral claims
This body a 25-instruction routine with one caller. It calls 0x12242, compares eax to [ecx+4], tests ecx, calls the in-family 0xee072 and ends through 0xe52e4c. The scout census records 25 decoded instructions and the three call edges.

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

## Disassembly excerpt (first 32 instructions of 25)
```asm
00ecde21 push ebp
00ecde22 mov ebp esp
00ecde24 sub esp 0xc
00ecde27 mov eax dword ptr [0x123c034]
00ecde2c xor eax ebp
00ecde2e mov dword ptr [ebp - 4] eax
00ecde31 lea eax [ebp - 8]
00ecde34 mov dword ptr [ebp - 8] ecx
00ecde37 push eax
00ecde38 lea eax [ebp - 0xc]
00ecde3b push eax
00ecde3c call 0xdf2242
00ecde41 mov ecx dword ptr [0x126ab94]
00ecde47 mov eax dword ptr [eax]
00ecde49 cmp eax dword ptr [ecx + 4]
00ecde4c je 0xecde5a
00ecde4e mov ecx dword ptr [eax + 0xc]
00ecde51 test ecx ecx
00ecde53 je 0xecde5a
00ecde55 call 0xece072
00ecde5a mov ecx dword ptr [ebp - 4]
00ecde5d xor ecx ebp
00ecde5f call 0xe52e4c
00ecde64 leave
00ecde65 ret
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
