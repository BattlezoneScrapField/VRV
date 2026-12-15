# FUN_00f9cb6d (0x1bcb6d)

- Ticket: T-265
- RVA: `0x1bcb6d` / VA: `0xf9cb6d` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 241 bytes, decoded 241 bytes, 74 instructions
- Body SHA256: `1c418c0ae70d95325986abbff4e88ff5791945ad667d3365348140d9bca0262f`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-265-0x1bcb6d.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1bcb6d.txt`

<!-- procedure-contracts: 0x1bcb6d -->

## Observed static contract
- Branches: calls_direct:4, calls_indirect:1, jumps_conditional:10, jumps_direct:0, returns:1
- Direct callees observed: 0x32dd81 (FUN_0110dd81), 0x1bf1e2 (FUN_00f9f1e2), 0x72e4c (__security_check_cookie), 0x7351e (___report_rangecheckfailure)
- Direct callers observed (1 total, sample): 0x1bc9f4 (FUN_00f9c78b)
- Mnemonic profile (top): mov:19, cmp:9, push:8, pop:7, call:5, xor:4, jne:4, je:3, add:3, inc:2, lea:2, sub:1
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 13
- Image immediates referenced (sample): 0x123c034, 0xf9cbb6, 0xf9cbaa, 0xf9cbaa, 0xf9cb8e, 0xf9cc59, 0x110dd81, 0xf9cbe3

## Supported behavioral claims
This body a 74-instruction routine with 1 caller. It has 19 mov, 9 cmp, 8 push, 7 pop, 5 call, 4 xor, 4 jne, 3 je; the census records 4 direct calls, 1 indirect calls, 10 conditional jumps, 1 returns. Resolved callees include 0x32dd81 (FUN_0110dd81), 0x1bf1e2 (FUN_00f9f1e2), 0x72e4c (__security_check_cookie), 0x7351e (___report_rangecheckfailure). The scout census records 74 decoded instructions over 241 body bytes.

These claims are static instruction-level observations over the full decoded body, retained
disassembly and scout census. Absolute data references are reported as image-base-relative
addresses; no quoted message or decoded parameter-name text is claimed unless the text itself
is present in the retained evidence. No claim is made about runtime behavior. The shared
helpers named above are identified only by their call edges; their own semantics are not
claimed here.

Observed in-family call edges include 0x1bf74c reaches 0x1bfd8e, 0x1bfe00, 0x1bff32, 0x1c000b, 0x1c00d4, 0x1c01bb, 0x1c0252, 0x1c0426, 0x1c049b, 0x1bfd8e reaches 0x1c049b, 0x1c0252 reaches 0x1c049b. 0x1bf74c is the largest body at 463 instructions; 0x1c049b has the most callers (12). All groupings rest on observed call edges, operands and mnemonics from the retained disassembly and scout census; no runtime game behavior is claimed.

## Unknowns
- The internal structure layouts and exact argument types are not established from bytes
  alone; only observed operands and call targets are reported.
- No stack layout, calling-convention detail beyond observed operands, or return-value
  contract is inferred where the disassembly does not show it.
- Several absolute data references (jump tables, pointer tables) are not readable text;
  they remain as addresses only and carry no quoted message.
- No runtime observation, allocation-size semantic or GPU/runtime equivalence is claimed.

## Disassembly excerpt (first 32 instructions of 74)
```asm
00f9cb6d push ebp
00f9cb6e mov ebp esp
00f9cb70 sub esp 0x114
00f9cb76 mov eax dword ptr [0x123c034]
00f9cb7b xor eax ebp
00f9cb7d mov dword ptr [ebp - 4] eax
00f9cb80 push ebx
00f9cb81 mov ebx ecx
00f9cb83 push esi
00f9cb84 xor esi esi
00f9cb86 push edi
00f9cb87 mov al byte ptr [ebx + 1]
00f9cb8a cmp al 0x20
00f9cb8c je 0xf9cbb6
00f9cb8e test al al
00f9cb90 je 0xf9cbaa
00f9cb92 cmp esi 0xfe
00f9cb98 jge 0xf9cbaa
00f9cb9a mov byte ptr [ebp + esi - 0x108] al
00f9cba1 inc esi
00f9cba2 mov al byte ptr [ebx + esi + 1]
00f9cba6 cmp al 0x20
00f9cba8 jne 0xf9cb8e
00f9cbaa cmp esi 0x100
00f9cbb0 jae 0xf9cc59
00f9cbb6 lea eax [ebp - 0x108]
00f9cbbc mov byte ptr [ebp + esi - 0x108] 0
00f9cbc4 push 0
00f9cbc6 push eax
00f9cbc7 call 0x110dd81
00f9cbcc cmp byte ptr [ebx + esi + 1] 0x20
00f9cbd1 pop ecx
```

## Acceptance
The per-RVA result in [T-265 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t265.json) binds this
page, the capture, the exact body and an independent instruction-level review.
`python tools/check_t265.py --record` reproduces the byte, decode, call and page checks; a
structural PASS is not a semantic acceptance. All twelve pages share one boundary gate run at
the batch boundary.

## Limits
No page in this family counts a GPU candidate as accepted semantics; every claim above is
static instruction-level evidence, and no runtime observation supports any statement here.
