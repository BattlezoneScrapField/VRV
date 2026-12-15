# FUN_00ecede9 (0xeede9)

- Ticket: T-326
- RVA: `0xeede9` / VA: `0xecede9`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 83 bytes, decoded 83 bytes, 22 instructions
- Body SHA256: `0b11afdd6878098022a7c55729cf612584166df0c2ac1630f19f69afe464ea65`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-326-0xeede9.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xeede9.txt`

<!-- procedure-contracts: 0xeede9 -->

## Observed static contract
- Direct callees observed: 0xf36c4 (FUN_00ed36c4), 0xf3a43 (FUN_00ed3a43)
- Direct callers observed (5 total): 0xeebba (FUN_00eceb6d), 0xeec12 (FUN_00eceb6d), 0xeed68 (FUN_00eceb6d), 0xeed83 (unnamed), 0xeee57 (FUN_00ecee3c)
- Branch census: `{"calls_direct": 2, "jumps_conditional": 2, "returns": 1}`
- Mnemonic profile: mov:7, je:2, call:2, xor:2, test:2, and:2, push:1, cmp:1, cmovne:1, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xecee20, 0xed36c4, 0xecee20, 0xed3a43

## Supported behavioral claims
This body a 22-instruction body over 83 retained bytes with 5 observed direct callers. Mnemonic profile: mov:7, je:2, call:2, xor:2, test:2, and:2, push:1, cmp:1. Branch census: {"calls_direct": 2, "jumps_conditional": 2, "returns": 1}. Resolved callees (sample): 0xf36c4 (FUN_00ed36c4), 0xf3a43 (FUN_00ed3a43). Direct callers (sample): 0xeebba (FUN_00eceb6d), 0xeec12 (FUN_00eceb6d), 0xeed68 (FUN_00eceb6d), 0xeed83 (unnamed), 0xeee57 (FUN_00ecee3c). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xeede9; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 22 instructions)
```asm
00ecede9 push ecx
00ecedea cmp dword ptr [0x126ac5c] 0
00ecedf1 je 0xecee20
00ecedf3 mov ecx 0x126ac5c
00ecedf8 call 0xed36c4
00ecedfd mov ecx dword ptr [0x126ac5c]
00ecee03 xor edx edx
00ecee05 test al al
00ecee07 cmovne ecx edx
00ecee0a mov dword ptr [0x126ac5c] ecx
00ecee10 test ecx ecx
00ecee12 je 0xecee20
00ecee14 call 0xed3a43
00ecee19 and dword ptr [0x126ac5c] 0
00ecee20 mov eax dword ptr [0x14b444c]
00ecee25 and dword ptr [0x126ac58] 0
00ecee2c mov eax dword ptr [eax]
00ecee2e mov eax dword ptr [eax + 8]
00ecee31 mov byte ptr [eax + 0x108] 1
00ecee38 xor al al
00ecee3a pop ecx
00ecee3b ret
```

## Acceptance
The per-RVA result in [acceptance-t326.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t326.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-326` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
