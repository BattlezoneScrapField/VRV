# FUN_00e7ce0d (0x9ce0d)

- Ticket: T-267
- RVA: `0x9ce0d` / VA: `0xe7ce0d` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 275 bytes, decoded 275 bytes, 103 instructions
- Body SHA256: `f4f22883e59736d4a41a6a8f71a8ca2889f4d0b9626fc62b23ca46e06501b86c`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-267-0x9ce0d.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x9ce0d.txt`

<!-- procedure-contracts: 0x9ce0d -->

## Observed static contract
- Branches: calls_direct:3, calls_indirect:3, jumps_conditional:12, jumps_direct:7, returns:1
- Direct callees observed: 0x9d0e6 (FUN_00e7d0e6), 0x9cc51 (FUN_00e7cc51), 0x9cd04 (FUN_00e7cd04)
- Direct callers observed (9 total, sample): 0x9cf30 (FUN_00e7cf20), 0x9cf40 (FUN_00e7cf3d), 0x9cf75 (FUN_00e7cf72), 0x9cfae (FUN_00e7cfa8), 0x9d432 (FUN_00e7d395), 0x9e6f0 (FUN_00e7e6db)
- Mnemonic profile (top): push:23, mov:15, cmp:7, jne:7, lea:7, jmp:7, call:6, test:6, xor:5, pop:5, je:4, add:3
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 2
- Image immediates referenced (sample): 0xe7ce5c, 0x1133958, 0xe7cf01, 0xe7ce6d, 0xe7ce8b, 0x1133958, 0xe7cee8, 0xe7cea9

## Supported behavioral claims
This body a 103-instruction routine with 9 callers. It has 23 push, 15 mov, 7 cmp, 7 jne, 7 lea, 7 jmp, 6 call, 6 test; the census records 3 direct calls, 3 indirect calls, 12 conditional jumps, 7 direct jumps, 1 returns. Resolved callees include 0x9d0e6 (FUN_00e7d0e6), 0x9cc51 (FUN_00e7cc51), 0x9cd04 (FUN_00e7cd04). The scout census records 103 decoded instructions over 275 body bytes.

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

## Disassembly excerpt (first 32 instructions of 103)
```asm
00e7ce0d push ebp
00e7ce0e mov ebp esp
00e7ce10 push ecx
00e7ce11 push ebx
00e7ce12 push esi
00e7ce13 push edi
00e7ce14 mov ebx ecx
00e7ce16 xor esi esi
00e7ce18 push 2
00e7ce1a pop eax
00e7ce1b cmp dword ptr [ebx + 4] eax
00e7ce1e jne 0xe7ce5c
00e7ce20 and dword ptr [ebx + 4] esi
00e7ce23 lea edi [ebx + 0x46c]
00e7ce29 mov esi dword ptr [0x1133958]
00e7ce2f lea eax [ebx + 0x56c]
00e7ce35 push -1
00e7ce37 push edi
00e7ce38 push 0x100
00e7ce3d push eax
00e7ce3e call esi
00e7ce40 push -1
00e7ce42 lea eax [ebx + 0x66c]
00e7ce48 push eax
00e7ce49 push 0x100
00e7ce4e push edi
00e7ce4f call esi
00e7ce51 mov eax dword ptr [ebx + 0x58]
00e7ce54 add esp 0x20
00e7ce57 jmp 0xe7cf01
00e7ce5c cmp dword ptr [ebx + 4] 1
00e7ce60 jne 0xe7ce6d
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
