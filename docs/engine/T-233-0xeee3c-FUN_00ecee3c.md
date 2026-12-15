# FUN_00ecee3c (0xeee3c)

- Ticket: T-233
- RVA: `0xeee3c` / VA: `0xecee3c` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 117 bytes, decoded 117 bytes, 42 instructions
- Body SHA256: `3235c6793483dc90fead79fe0d86bc98e7d1555b2f1e89603ecf4fb984d2a632`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-233-0xeee3c.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xeee3c.txt`

<!-- procedure-contracts: 0xeee3c -->

## Observed static contract
- Branches: calls_direct:4, calls_indirect:0, jumps_conditional:5, jumps_direct:2, returns:1
- Direct callees observed: 0xeede9 (FUN_00ecede9), 0x1230d (FUN_00df230d), 0x32c88b (FUN_0110c88b), 0x72e4c (__security_check_cookie)
- Direct callers observed (0 total, sample): none observed
- Mnemonic profile (top): mov:12, push:7, cmp:4, call:4, je:3, xor:2, jne:2, jmp:2, test:1, and:1, lea:1, pop:1
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 3
- Image immediates referenced (sample): 0x123c034, 0xeceea5, 0xecee6f, 0xecede9, 0xeceea5, 0xeceea5, 0xecee8f, 0xecee7c

## Supported behavioral claims
This body a 42-instruction routine. It tests ecx, compares it to the global [0x126ac58], calls 0xeede9, compares eax to edx and [esi+0x104] to ecx, and reaches 0x1230d and 0x32c88b through 0xe52e4c. The scout census records 42 decoded instructions and the call edges.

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

## Disassembly excerpt (first 32 instructions of 42)
```asm
00ecee3c push ebp
00ecee3d mov ebp esp
00ecee3f push ecx
00ecee40 push ecx
00ecee41 mov eax dword ptr [0x123c034]
00ecee46 xor eax ebp
00ecee48 mov dword ptr [ebp - 4] eax
00ecee4b test ecx ecx
00ecee4d je 0xeceea5
00ecee4f cmp ecx dword ptr [0x126ac58]
00ecee55 jne 0xecee6f
00ecee57 call 0xecede9
00ecee5c mov eax dword ptr [0x14b444c]
00ecee61 mov eax dword ptr [eax]
00ecee63 mov eax dword ptr [eax + 8]
00ecee66 and dword ptr [eax + 0x10c] 0
00ecee6d jmp 0xeceea5
00ecee6f mov edx dword ptr [0x14b444c]
00ecee75 mov eax dword ptr [edx]
00ecee77 cmp eax edx
00ecee79 je 0xeceea5
00ecee7b push esi
00ecee7c mov esi dword ptr [eax + 8]
00ecee7f cmp dword ptr [esi + 0x104] ecx
00ecee85 je 0xecee8f
00ecee87 mov eax dword ptr [eax]
00ecee89 cmp eax edx
00ecee8b jne 0xecee7c
00ecee8d jmp 0xeceea4
00ecee8f push eax
00ecee90 lea eax [ebp - 8]
00ecee93 push eax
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
