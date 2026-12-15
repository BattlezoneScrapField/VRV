# FUN_0110dbba (0x32dbba)

- Ticket: T-341
- RVA: `0x32dbba` / VA: `0x110dbba` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 47 bytes, decoded 47 bytes, 19 instructions
- Body SHA256: `266eb240df1d9cb0209ff114c5741835806638fa4d3a1839b767fe0af813759b`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-341-0x32dbba.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x32dbba.txt`

<!-- procedure-contracts: 0x32dbba -->

## Observed static contract
- Branches: calls_direct:1, calls_indirect:1, jumps_conditional:0, jumps_direct:0, returns:1
- Direct callees observed: 0x72e4c (__security_check_cookie)
- Direct callers observed (2 total, sample): 0xfc82f (FUN_00edc76a), 0x1d1801 (FUN_00fb17ad)
- Mnemonic profile (top): push:6, mov:5, xor:2, call:2, lea:1, add:1, leave:1, ret:1
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 4
- Image immediates referenced (sample): 0x123c034, 0x1133850, 0xe52e4c

## Supported behavioral claims
This body a 19-instruction routine with 2 callers. It has 6 push, 5 mov, 2 xor, 2 call, 1 lea, 1 add, 1 leave, 1 ret; the census records 1 direct calls, 1 indirect calls, 1 returns. Resolved callees include 0x72e4c (__security_check_cookie). The scout census records 19 decoded instructions over 47 body bytes.

These claims are static instruction-level observations over the full decoded body, retained
disassembly and scout census. Absolute data references are reported as image-base-relative
addresses; no quoted message or decoded parameter-name text is claimed unless the text itself
is present in the retained evidence. No claim is made about runtime behavior. The shared
helpers named above are identified only by their call edges; their own semantics are not
claimed here.

Observed in-family call edges include 0x32cef0 reaches 0x32eb4a, 0x32f078, 0x32d6a8 reaches 0x32cba3, 0x32e217 reaches 0x32d6a8, 0x32e7d7 reaches 0x32d6a8, 0x32ec05 reaches 0x32d6a8, 0x32f078 reaches 0x32d6a8. 0x331181 is the largest body at 299 instructions; 0x32d6a8 has the most callers (1167). All groupings rest on observed call edges, operands and mnemonics from the retained disassembly and scout census; no runtime game behavior is claimed.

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
0110dbba push ebp
0110dbbb mov ebp esp
0110dbbd push ecx
0110dbbe push ecx
0110dbbf mov eax dword ptr [0x123c034]
0110dbc4 xor eax ebp
0110dbc6 mov dword ptr [ebp - 4] eax
0110dbc9 push 0
0110dbcb lea eax [ebp - 8]
0110dbce push 0
0110dbd0 push eax
0110dbd1 call dword ptr [0x1133850]
0110dbd7 mov ecx dword ptr [ebp - 4]
0110dbda add esp 0xc
0110dbdd mov eax dword ptr [ebp - 8]
0110dbe0 xor ecx ebp
0110dbe2 call 0xe52e4c
0110dbe7 leave
0110dbe8 ret
```

## Acceptance
The per-RVA result in [T-341 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t341.json) binds this
page, the capture, the exact body and an independent instruction-level review.
`python tools/check_t341.py --record` reproduces the byte, decode, call and page checks; a
structural PASS is not a semantic acceptance. All twelve pages share one boundary gate run at
the batch boundary.

## Limits
No page in this family counts a GPU candidate as accepted semantics; every claim above is
static instruction-level evidence, and no runtime observation supports any statement here.
