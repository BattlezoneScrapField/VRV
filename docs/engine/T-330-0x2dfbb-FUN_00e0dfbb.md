# FUN_00e0dfbb (0x2dfbb)

- Ticket: T-330
- RVA: `0x2dfbb` / VA: `0xe0dfbb`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 84 bytes, decoded 84 bytes, 36 instructions
- Body SHA256: `ef8ee5dfd9ee6544182727001c088d44ff5a4f471a36b0dbfa91d6f15c53329e`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-330-0x2dfbb.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x2dfbb.txt`

<!-- procedure-contracts: 0x2dfbb -->

## Observed static contract
- Direct callees observed: 0x2d718 (FUN_00e0d718)
- Direct callers observed (1 total): 0x2defa (FUN_00e0debc)
- Branch census: `{"calls_direct": 1, "jumps_conditional": 4, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:13, inc:4, jne:4, push:3, cmp:3, pop:3, sub:2, call:1, test:1, jmp:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0xe0dffc, 0xe0dffc, 0xe0dffc, 0xe0d718, 0xe0e009, 0xe0e006

## Supported behavioral claims
This body a 36-instruction body over 84 retained bytes with 1 observed direct callers. Mnemonic profile: mov:13, inc:4, jne:4, push:3, cmp:3, pop:3, sub:2, call:1. Branch census: {"calls_direct": 1, "jumps_conditional": 4, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x2d718 (FUN_00e0d718). Direct callers (sample): 0x2defa (FUN_00e0debc). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x2dfbb; no runtime behavior is claimed.

Every claim above is reproducible from the retained census and disassembly; no
quoted string, parameter name, runtime effect or allocation semantic is asserted
without the bytes being present. Shared helpers named by call edges have their
own semantics unclaimed here.

## Unknowns
- Exact argument types, structure layouts and return-value conventions are not
  established from these bytes alone.
- Absolute data references remain addresses; jump or pointer tables are not
  decoded into claimed messages.
- No runtime observation backs any statement in this page.

## Disassembly excerpt (first 32 of 36 instructions)
```asm
00e0dfbb push ebp
00e0dfbc mov ebp esp
00e0dfbe push esi
00e0dfbf mov esi dword ptr [ebp + 8]
00e0dfc2 push edi
00e0dfc3 mov edi ecx
00e0dfc5 mov eax dword ptr [esi]
00e0dfc7 inc eax
00e0dfc8 mov dword ptr [esi] eax
00e0dfca cmp byte ptr [eax] 0x75
00e0dfcd jne 0xe0dffc
00e0dfcf inc eax
00e0dfd0 mov dword ptr [esi] eax
00e0dfd2 cmp byte ptr [eax] 0x6c
00e0dfd5 jne 0xe0dffc
00e0dfd7 inc eax
00e0dfd8 mov dword ptr [esi] eax
00e0dfda cmp byte ptr [eax] 0x6c
00e0dfdd jne 0xe0dffc
00e0dfdf mov ecx dword ptr [ebp + 0xc]
00e0dfe2 inc eax
00e0dfe3 mov dword ptr [esi] eax
00e0dfe5 call 0xe0d718
00e0dfea test al al
00e0dfec jne 0xe0e009
00e0dfee mov eax dword ptr [esi]
00e0dff0 sub eax dword ptr [esi + 8]
00e0dff3 mov dword ptr [edi + 0x18] 0x10
00e0dffa jmp 0xe0e006
00e0dffc sub eax dword ptr [esi + 8]
00e0dfff mov dword ptr [edi + 0x18] 3
00e0e006 mov dword ptr [edi + 0x1c] eax
```

## Acceptance
The per-RVA result in [acceptance-t330.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t330.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-330` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
