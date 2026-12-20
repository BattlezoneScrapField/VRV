# SetInterpolablePosition (0xd2740)

- Ticket: T-602
- RVA: `0xd2740` / VA: `0xeb2740`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 123 bytes, decoded 123 bytes, 48 instructions
- Body SHA256: `c833b3a41cd63454c6355830897cc60286553f124b0edabe356a8a4a9850b015`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-602-0xd2740.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd2740.txt`

<!-- procedure-contracts: 0xd2740 -->

## Observed static contract
- Direct callees observed: 0xb37d (FUN_00deb37d), 0x3370b0 (FUN_011170b0), 0x2b7890 (FUN_01097890), 0x2b7900 (FUN_01097900), 0x3370b0 (FUN_011170b0), 0x2b79b0 (FUN_010979b0), 0x2b7a40 (FUN_01097a40)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 7, "jumps_conditional": 5, "returns": 1}`
- Mnemonic profile: mov:10, push:9, call:7, lea:6, je:5, test:3, pop:3, cmp:2, and:1, sub:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 9
- Image immediates referenced: 0xdeb37d, 0xeb27b5, 0xeb2787, 0x11170b0, 0x1097890, 0xeb2787, 0x1097900, 0xeb27b5

## Supported behavioral claims
A 48-instruction body over 123 retained bytes with 0 observed direct callers. Mnemonic profile: mov:10, push:9, call:7, lea:6, je:5, test:3, pop:3, cmp:2, and:1, sub:1, ret:1. Branch census: {"calls_direct": 7, "jumps_conditional": 5, "returns": 1}. Resolved callees (sample): 0xb37d (FUN_00deb37d), 0x3370b0 (FUN_011170b0), 0x2b7890 (FUN_01097890), 0x2b7900 (FUN_01097900), 0x3370b0 (FUN_011170b0), 0x2b79b0 (FUN_010979b0). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd2740; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 48 instructions)
```asm
00eb2740 push ebp
00eb2741 mov ebp esp
00eb2743 and esp 0xfffffff0
00eb2746 mov ecx dword ptr [ebp + 8]
00eb2749 sub esp 0x18
00eb274c push esi
00eb274d push edi
00eb274e call 0xdeb37d
00eb2753 mov esi eax
00eb2755 test esi esi
00eb2757 je 0xeb27b5
00eb2759 mov edi dword ptr [ebp + 0xc]
00eb275c test edi edi
00eb275e je 0xeb2787
00eb2760 push edi
00eb2761 lea ecx [esp + 0x14]
00eb2765 call 0x11170b0
00eb276a lea eax [esp + 0x10]
00eb276e mov ecx esi
00eb2770 push eax
00eb2771 call 0x1097890
00eb2776 cmp byte ptr [ebp + 0x14] 0
00eb277a je 0xeb2787
00eb277c lea eax [edi + 0x30]
00eb277f mov ecx esi
00eb2781 push eax
00eb2782 call 0x1097900
00eb2787 mov edi dword ptr [ebp + 0x10]
00eb278a test edi edi
00eb278c je 0xeb27b5
00eb278e push edi
00eb278f lea ecx [esp + 0x14]
```

## Acceptance
The per-RVA result in [acceptance-t602.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t602.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-602` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
